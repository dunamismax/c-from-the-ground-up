// What "Download your data" contains: everything stored about a learner,
// except secrets. /privacy promises the download is everything we store, so
// the columns come from the schema: a column added later is exported unless
// it is named as a secret here (account-export.spec.ts lists both).

import { eq, getTableColumns } from 'drizzle-orm';
import type { Database } from './db/index.js';
import { account, lessonProgress, session, user } from './db/schema.js';

/**
 * Left out of the download: the session token (the cookie's value), the
 * encrypted GitHub tokens, and the password column, which Better Auth has
 * but GitHub sign-in never fills.
 */
export const SECRET_COLUMNS = {
	user: [],
	account: ['accessToken', 'refreshToken', 'idToken', 'password'],
	session: ['token']
} as const;

function without<T extends Record<string, unknown>, K extends keyof T & string>(
	columns: T,
	secrets: readonly K[]
): Omit<T, K> {
	return Object.fromEntries(
		Object.entries(columns).filter(([name]) => !(secrets as readonly string[]).includes(name))
	) as Omit<T, K>;
}

export const EXPORT_COLUMNS = {
	user: getTableColumns(user),
	account: without(getTableColumns(account), SECRET_COLUMNS.account),
	session: without(getTableColumns(session), SECRET_COLUMNS.session)
};

export async function exportAccount(db: Database, userId: string, now = new Date()) {
	const [profile] = await db.select(EXPORT_COLUMNS.user).from(user).where(eq(user.id, userId));
	const accounts = await db
		.select(EXPORT_COLUMNS.account)
		.from(account)
		.where(eq(account.userId, userId));
	const sessions = await db
		.select(EXPORT_COLUMNS.session)
		.from(session)
		.where(eq(session.userId, userId));
	const progress = await db
		.select({
			lesson: lessonProgress.lessonSlug,
			completedAt: lessonProgress.completedAt,
			lastViewedAt: lessonProgress.lastViewedAt
		})
		.from(lessonProgress)
		.where(eq(lessonProgress.userId, userId))
		.orderBy(lessonProgress.lessonSlug);
	return { exportedAt: now.toISOString(), user: profile, accounts, sessions, progress };
}
