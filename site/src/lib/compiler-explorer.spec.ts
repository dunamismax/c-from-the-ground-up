import { describe, expect, it, vi } from 'vitest';
import { clientState, COMPILER_ID, lessonLink, shortLink } from './compiler-explorer.js';

const lesson = {
	source: 'int main(void) { return 0; }\n',
	options: '-std=c17 -Wall',
	args: '5 + 3'
};

describe('Compiler Explorer', () => {
	it('builds a C session with a compiler and an executor', () => {
		const session = clientState(lesson).sessions[0];
		expect(session).toMatchObject({ language: 'c', source: lesson.source });
		expect(session.compilers).toEqual([{ id: COMPILER_ID, options: '-std=c17 -Wall' }]);
		expect(session.executors[0]).toMatchObject({
			compiler: { id: COMPILER_ID, options: '-std=c17 -Wall' },
			arguments: '5 + 3'
		});
	});

	it('posts the state to the shortener and returns the link', async () => {
		const fetcher = vi.fn<typeof fetch>(() =>
			Promise.resolve(Response.json({ url: 'https://godbolt.org/z/abc123' }))
		);
		await expect(shortLink(lesson, fetcher)).resolves.toBe('https://godbolt.org/z/abc123');
		const [url, init] = fetcher.mock.calls[0];
		expect(url).toBe('https://godbolt.org/api/shortener');
		expect(JSON.parse(init?.body as string)).toEqual(clientState(lesson));
	});

	it('rejects a failed or unexpected answer', async () => {
		await expect(
			shortLink(lesson, () => Promise.resolve(new Response('busy', { status: 503 })))
		).rejects.toThrow(/503/);
		await expect(
			shortLink(lesson, () => Promise.resolve(Response.json({ url: 'https://evil.example/' })))
		).rejects.toThrow(/did not return a link/);
	});

	it('gives up on a request that never answers', async () => {
		// A server that never answers: only the abort signal ends the wait.
		const silent: typeof fetch = (_url, init) =>
			new Promise((_resolve, reject) => {
				init?.signal?.addEventListener('abort', () => reject(new Error('aborted')));
			});
		const options = { options: lesson.options, args: lesson.args };
		await expect(lessonLink('/lessons/x/files/x.c', options, silent, 50)).rejects.toThrow();
		// The file arrives, then the shortener hangs.
		const fileThenSilence: typeof fetch = (url, init) =>
			url === '/lessons/x/files/x.c'
				? Promise.resolve(new Response(lesson.source))
				: silent(url, init);
		await expect(
			lessonLink('/lessons/x/files/x.c', options, fileThenSilence, 50)
		).rejects.toThrow();
		await expect(shortLink(lesson, silent, AbortSignal.timeout(50))).rejects.toThrow();
	});

	it('opens the lesson file it was given', async () => {
		const fetcher = vi.fn<typeof fetch>((url) =>
			Promise.resolve(
				url === '/lessons/x/files/x.c'
					? new Response(lesson.source)
					: Response.json({ url: 'https://godbolt.org/z/abc123' })
			)
		);
		await expect(
			lessonLink('/lessons/x/files/x.c', { options: lesson.options, args: lesson.args }, fetcher)
		).resolves.toBe('https://godbolt.org/z/abc123');
		const posted = JSON.parse(fetcher.mock.calls[1][1]?.body as string) as ReturnType<
			typeof clientState
		>;
		expect(posted.sessions[0].source).toBe(lesson.source);
	});
});
