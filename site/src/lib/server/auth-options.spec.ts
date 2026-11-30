import { describe, expect, it } from 'vitest';
import { authOptions, resolveAccounts } from './auth-options.js';
import type { Database } from './db/index.js';

describe('resolveAccounts', () => {
	const all = {
		BETTER_AUTH_SECRET: 'x'.repeat(32),
		BETTER_AUTH_URL: 'https://cfromthegroundup.com',
		GITHUB_CLIENT_ID: 'id',
		GITHUB_CLIENT_SECRET: 'secret'
	};

	it('turns accounts off when nothing is configured', () => {
		expect(resolveAccounts({})).toBeNull();
	});

	it('turns accounts on when everything is configured', () => {
		expect(resolveAccounts(all)).toEqual({
			secret: all.BETTER_AUTH_SECRET,
			url: all.BETTER_AUTH_URL,
			githubClientId: 'id',
			githubClientSecret: 'secret'
		});
	});

	it('refuses a partial configuration', () => {
		expect(() => resolveAccounts({ ...all, GITHUB_CLIENT_SECRET: undefined })).toThrow(
			/all of BETTER_AUTH_SECRET/
		);
	});
});

describe('authOptions', () => {
	it('does not keep the GitHub avatar', () => {
		const options = authOptions(
			{
				secret: 'x'.repeat(32),
				url: 'https://cfromthegroundup.com',
				githubClientId: 'id',
				githubClientSecret: 'secret'
			},
			{} as Database
		);
		// The GitHub provider builds the user as { ..., image: avatar_url,
		// ...mapProfileToUser(profile) }.
		const mapped = options.socialProviders.github.mapProfileToUser();
		expect(Object.hasOwn(mapped, 'image')).toBe(true);
		const fromGithub: { image?: string } = { image: 'https://avatars.githubusercontent.com/u/1' };
		const built = { ...fromGithub, ...mapped };
		expect(built.image).toBeUndefined();
	});
});
