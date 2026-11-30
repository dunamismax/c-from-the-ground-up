import { readdirSync } from 'node:fs';
import { isHttpError } from '@sveltejs/kit';
import { describe, expect, it } from 'vitest';
import { readBody } from './api.js';
import { LESSON_SLUGS } from './lesson-slugs.js';
import { OpsBody, SnapshotBody } from './progress-schema.js';

/** The status readBody() answers a JSON body with: 200 if it passes. */
async function status(schema: typeof OpsBody | typeof SnapshotBody, body: unknown) {
	const request = new Request('http://localhost/api/progress', {
		method: 'POST',
		headers: { 'content-type': 'application/json' },
		body: JSON.stringify(body)
	});
	try {
		await readBody(request, schema);
		return 200;
	} catch (error) {
		if (isHttpError(error)) return error.status;
		throw error;
	}
}

const AT = '2026-11-01T00:00:00.000Z';

describe('LESSON_SLUGS', () => {
	it('is every chapter of the course', () => {
		const chapters = readdirSync(new URL('../../../../src/chapters', import.meta.url))
			.filter((name) => name.endsWith('.md'))
			.map((name) => name.slice(0, -'.md'.length))
			.sort();
		expect([...LESSON_SLUGS].sort()).toEqual(chapters);
	});
});

describe('the progress request bodies', () => {
	it('accept the course lessons', async () => {
		for (const type of ['complete', 'incomplete', 'view']) {
			expect(await status(OpsBody, { ops: [{ type, slug: '01-hello-world' }] })).toBe(200);
		}
		expect(
			await status(SnapshotBody, {
				version: 1,
				completed: { '01-hello-world': AT, '38-testing': AT },
				lastViewed: { slug: '38-testing', at: AT }
			})
		).toBe(200);
	});

	it('refuse a lesson that does not exist (POST)', async () => {
		for (const type of ['complete', 'incomplete', 'view']) {
			expect(await status(OpsBody, { ops: [{ type, slug: '99-nope' }] })).toBe(400);
		}
		expect(
			await status(OpsBody, {
				ops: [
					{ type: 'complete', slug: '01-hello-world' },
					{ type: 'complete', slug: '99-nope' }
				]
			})
		).toBe(400);
	});

	it('refuse a lesson that does not exist (PUT)', async () => {
		expect(
			await status(SnapshotBody, { version: 1, completed: { '99-nope': AT }, lastViewed: null })
		).toBe(400);
		expect(
			await status(SnapshotBody, {
				version: 1,
				completed: {},
				lastViewed: { slug: '99-nope', at: AT }
			})
		).toBe(400);
	});
});
