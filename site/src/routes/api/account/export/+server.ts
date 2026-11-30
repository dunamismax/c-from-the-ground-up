import { exportAccount } from '#lib/server/account-export.js';
import { noStoreJson, requireUser } from '#lib/server/api.js';
import { getDb } from '#lib/server/db/index.js';
import type { RequestHandler } from './$types';

// Everything stored about the signed-in learner, as a JSON download. Secrets
// (session tokens and the encrypted GitHub token) are left out; see
// #lib/server/account-export.ts.
export const prerender = false;

export const GET: RequestHandler = async ({ locals }) => {
	const { id } = requireUser(locals);
	return noStoreJson(await exportAccount(getDb(), id), {
		headers: { 'content-disposition': 'attachment; filename="cfromthegroundup-account.json"' }
	});
};
