import { spawn } from 'node:child_process';
import { expect, test } from '@playwright/test';
import { E2E_ACCOUNTS_ENV, e2eDatabase } from '../../e2e/accounts.js';

// How the built server (`node build`, as production runs it) starts with the
// accounts configuration. The test server (playwright.config.ts) has already
// built it.

interface Started {
	/** The exit code, or null if it was still running and had to be stopped. */
	code: number | null;
	output: string;
}

/** Start `node build` with `env`; stop it once it listens, or after 15 s. */
function startServer(env: Record<string, string>): Promise<Started> {
	return new Promise((resolve, reject) => {
		const child = spawn(process.execPath, ['build'], {
			env: {
				PATH: process.env.PATH ?? '',
				HOST: '127.0.0.1',
				PORT: '0',
				ORIGIN: 'http://127.0.0.1',
				DATABASE_URL: e2eDatabase().url,
				...env
			},
			stdio: ['ignore', 'pipe', 'pipe']
		});
		let output = '';
		let stopped = false;
		const stop = () => {
			stopped = true;
			child.kill('SIGTERM');
		};
		const timer = setTimeout(stop, 15_000);
		const collect = (chunk: Buffer) => {
			output += chunk.toString();
			if (/Listening on/.test(output)) stop();
		};
		child.stdout.on('data', collect);
		child.stderr.on('data', collect);
		child.on('error', reject);
		child.on('close', (code) => {
			clearTimeout(timer);
			resolve({ code: stopped ? null : code, output });
		});
	});
}

test('the server starts with all four accounts variables', async () => {
	const started = await startServer(E2E_ACCOUNTS_ENV);
	expect(started.output).toContain('Listening on');
	expect(started.code).toBeNull();
});

test('the server refuses to start with three of the four accounts variables', async () => {
	for (const missing of Object.keys(E2E_ACCOUNTS_ENV)) {
		const partial: Record<string, string> = { ...E2E_ACCOUNTS_ENV };
		delete partial[missing];
		const started = await startServer(partial);
		expect(started.output, `without ${missing}`).not.toContain('Listening on');
		expect(started.output, `without ${missing}`).toContain(
			'Accounts need all of BETTER_AUTH_SECRET, BETTER_AUTH_URL, GITHUB_CLIENT_ID and GITHUB_CLIENT_SECRET'
		);
		expect(started.code, `without ${missing}`).not.toBe(0);
		expect(started.code, `without ${missing}`).not.toBeNull();
	}
});
