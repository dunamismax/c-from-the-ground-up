import { isIPv4, isIPv6 } from 'node:net';

/**
 * A fixed-window rate limiter kept in memory (the site is one Node process).
 * `take(key)` counts one request against `key` and says whether it is allowed.
 */
export class RateLimiter {
	readonly #max: number;
	readonly #windowMs: number;
	readonly #maxKeys: number;
	// A Map iterates in insertion order, so the first key has the oldest window.
	readonly #windows = new Map<string, { count: number; resetAt: number }>();

	constructor(options: { max: number; windowMs: number; maxKeys?: number }) {
		this.#max = options.max;
		this.#windowMs = options.windowMs;
		this.#maxKeys = options.maxKeys ?? 10_000;
	}

	take(key: string, now = Date.now()): { allowed: boolean; retryAfterSeconds: number } {
		let window = this.#windows.get(key);
		if (!window || window.resetAt <= now) {
			// Delete first, so a renewed window moves to the end of the Map
			// instead of keeping its old place at the front, where #prune would
			// drop it first.
			this.#windows.delete(key);
			if (this.#windows.size >= this.#maxKeys) this.#prune(now);
			window = { count: 0, resetAt: now + this.#windowMs };
			this.#windows.set(key, window);
		}
		window.count++;
		return {
			allowed: window.count <= this.#max,
			retryAfterSeconds: Math.max(1, Math.ceil((window.resetAt - now) / 1000))
		};
	}

	/** Drop expired windows; if that is not enough, the oldest ones. */
	#prune(now: number) {
		for (const [key, window] of this.#windows) {
			if (window.resetAt <= now) this.#windows.delete(key);
		}
		for (const key of this.#windows.keys()) {
			if (this.#windows.size < this.#maxKeys) break;
			this.#windows.delete(key);
		}
	}
}

/** The eight 16-bit groups of an IPv6 address, as numbers. */
function ipv6Groups(address: string): number[] {
	let text = address.toLowerCase().split('%')[0]; // drop a zone id (fe80::1%en0)
	// A dotted IPv4 tail (::ffff:192.0.2.1) is the last two groups.
	const dotted = /(\d+)\.(\d+)\.(\d+)\.(\d+)$/.exec(text);
	if (dotted) {
		const [a, b, c, d] = dotted.slice(1).map(Number);
		text = `${text.slice(0, dotted.index)}${((a << 8) | b).toString(16)}:${((c << 8) | d).toString(16)}`;
	}
	const [head, tail] = text.split('::');
	const left = head ? head.split(':') : [];
	const right = tail === undefined ? [] : tail ? tail.split(':') : [];
	const zeros = tail === undefined ? [] : Array<string>(8 - left.length - right.length).fill('0');
	return [...left, ...zeros, ...right].map((group) => Number.parseInt(group, 16));
}

/**
 * The key a client is counted under. An IPv4 address is one client. An IPv6
 * address is counted by its /64 prefix: a provider gives each customer at
 * least a /64, so one client could otherwise rotate through 2^64 addresses
 * (Better Auth's own limiter does the same). An IPv4 address written as IPv6
 * (::ffff:192.0.2.1, as a dual-stack socket reports it) counts as the IPv4
 * address. Anything else is used as it is.
 */
export function clientKey(address: string): string {
	if (isIPv4(address) || !isIPv6(address)) return address;
	const groups = ipv6Groups(address);
	if (groups.slice(0, 5).every((group) => group === 0) && groups[5] === 0xffff) {
		return [groups[6] >> 8, groups[6] & 0xff, groups[7] >> 8, groups[7] & 0xff].join('.');
	}
	return `${groups
		.slice(0, 4)
		.map((group) => group.toString(16))
		.join(':')}::/64`;
}
