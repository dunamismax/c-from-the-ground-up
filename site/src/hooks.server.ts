import type { Handle, ServerInit } from '@sveltejs/kit/hooks';
import { svelteKitHandler } from 'better-auth/svelte-kit';
import { building } from '$app/env';
import { getAuth, getSessionUser } from '#lib/server/auth.js';
import { clientKey, RateLimiter } from '#lib/server/rate-limit.js';

// Prerendered pages never reach this hook in production (adapter-node serves
// them as files). It handles the dynamic part of the site: /api/ (accounts and
// synced progress, milestone W6) and /healthz.

// Every request to /api/, per client (see clientKey), on top of Better Auth's
// own limits. Reads have a separate, larger allowance: a page load asks for
// the account state, and the data download runs several queries.
const writes = new RateLimiter({ max: 120, windowMs: 60_000 });
const reads = new RateLimiter({ max: 300, windowMs: 60_000 });

function tooManyRequests(retryAfterSeconds: number): Response {
	return new Response(JSON.stringify({ message: 'Too many requests' }), {
		status: 429,
		headers: {
			'content-type': 'application/json',
			'cache-control': 'no-store',
			'retry-after': String(retryAfterSeconds)
		}
	});
}

// Runs once, when the server starts (adapter-node awaits it before it
// listens). Creating the auth instance here means a partial accounts
// configuration stops the server with resolveAccounts()'s message, instead
// of a server whose every /api/ request fails.
export const init: ServerInit = () => {
	if (!building) getAuth();
};

function noStore(response: Response): Response {
	if (response.headers.has('cache-control')) return response;
	try {
		response.headers.set('cache-control', 'private, no-store');
		return response;
	} catch {
		// Immutable headers: copy the response.
		const copy = new Response(response.body, response);
		copy.headers.set('cache-control', 'private, no-store');
		return copy;
	}
}

export const handle: Handle = async ({ event, resolve }) => {
	event.locals.user = null;
	const { pathname } = event.url;
	if (building || !pathname.startsWith('/api/')) return resolve(event);

	const read = event.request.method === 'GET' || event.request.method === 'HEAD';
	const limit = (read ? reads : writes).take(clientKey(event.getClientAddress()));
	if (!limit.allowed) return tooManyRequests(limit.retryAfterSeconds);

	const auth = getAuth();
	if (auth && pathname.startsWith('/api/auth/')) {
		return noStore(await svelteKitHandler({ event, resolve, auth, building }));
	}
	event.locals.user = await getSessionUser(event.request.headers);
	return noStore(await resolve(event));
};
