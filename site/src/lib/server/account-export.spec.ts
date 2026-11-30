import { getTableColumns, type Table } from 'drizzle-orm';
import { describe, expect, it } from 'vitest';
import { EXPORT_COLUMNS } from './account-export.js';
import { account, session, user } from './db/schema.js';

// /privacy says the download is everything we store. Each table's columns
// must be exported or be one of these secrets: a new column fails this test
// until it is exported (the default) or added here, with a reason, and to
// SECRET_COLUMNS.
const SECRETS: Record<keyof typeof EXPORT_COLUMNS, string[]> = {
	user: [],
	account: ['accessToken', 'refreshToken', 'idToken', 'password'],
	session: ['token']
};

const TABLES: Record<keyof typeof EXPORT_COLUMNS, Table> = { user, account, session };

describe('the account export', () => {
	for (const [name, table] of Object.entries(TABLES) as [keyof typeof TABLES, Table][]) {
		it(`has every column of ${name} except its secrets`, () => {
			const expected = Object.keys(getTableColumns(table))
				.filter((column) => !SECRETS[name].includes(column))
				.sort();
			expect(Object.keys(EXPORT_COLUMNS[name]).sort()).toEqual(expected);
		});
	}

	it('includes the columns the review found missing', () => {
		expect(Object.keys(EXPORT_COLUMNS.user)).toEqual(
			expect.arrayContaining(['emailVerified', 'image'])
		);
	});
});
