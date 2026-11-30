import { describe, expect, it } from 'vitest';
import { clientKey, RateLimiter } from './rate-limit.js';

describe('RateLimiter', () => {
	it('allows up to max requests per window, per key', () => {
		const limiter = new RateLimiter({ max: 2, windowMs: 1000 });
		expect(limiter.take('a', 0).allowed).toBe(true);
		expect(limiter.take('a', 10).allowed).toBe(true);
		expect(limiter.take('a', 20)).toEqual({ allowed: false, retryAfterSeconds: 1 });
		expect(limiter.take('b', 20).allowed).toBe(true);
	});

	it('starts a new window once the old one has passed', () => {
		const limiter = new RateLimiter({ max: 1, windowMs: 60_000 });
		expect(limiter.take('a', 0).allowed).toBe(true);
		expect(limiter.take('a', 30_000)).toEqual({ allowed: false, retryAfterSeconds: 30 });
		expect(limiter.take('a', 60_000).allowed).toBe(true);
	});

	it('keeps memory bounded', () => {
		const limiter = new RateLimiter({ max: 1, windowMs: 1000, maxKeys: 3 });
		for (const key of ['a', 'b', 'c', 'd', 'e']) limiter.take(key, 0);
		// 'a' was dropped to make room, so it starts afresh.
		expect(limiter.take('a', 0).allowed).toBe(true);
		// 'e' is still counted.
		expect(limiter.take('e', 0).allowed).toBe(false);
	});

	it('drops the oldest window when full, not one that was just renewed', () => {
		const limiter = new RateLimiter({ max: 1, windowMs: 1000, maxKeys: 3 });
		limiter.take('a', 0); // a's window ends at 1000
		limiter.take('b', 500); // b's at 1500
		limiter.take('a', 1000); // a renewed: its window ends at 2000
		limiter.take('c', 1000);
		// Full and nothing has expired: d's arrival drops b, the oldest window.
		limiter.take('d', 1100);
		expect(limiter.take('a', 1100).allowed).toBe(false);
		expect(limiter.take('b', 1100).allowed).toBe(true);
	});
});

describe('clientKey', () => {
	it('counts an IPv4 address on its own', () => {
		expect(clientKey('192.0.2.1')).toBe('192.0.2.1');
		expect(clientKey('192.0.2.2')).toBe('192.0.2.2');
	});

	it('counts IPv6 addresses by their /64 prefix', () => {
		const key = clientKey('2001:db8:1:2::1');
		expect(key).toBe('2001:db8:1:2::/64');
		expect(clientKey('2001:db8:1:2:ffff:eeee:dddd:cccc')).toBe(key);
		expect(clientKey('2001:DB8:0001:0002:0:0:0:abcd')).toBe(key);
		expect(clientKey('2001:db8:1:3::1')).not.toBe(key);
		expect(clientKey('::1')).toBe('0:0:0:0::/64');
		expect(clientKey('fe80::1%en0')).toBe('fe80:0:0:0::/64');
	});

	it('counts an IPv4-mapped IPv6 address as the IPv4 address', () => {
		expect(clientKey('::ffff:192.0.2.1')).toBe('192.0.2.1');
		expect(clientKey('::ffff:c000:201')).toBe('192.0.2.1');
	});

	it('leaves anything else alone', () => {
		expect(clientKey('unknown')).toBe('unknown');
		expect(clientKey('')).toBe('');
	});
});
