import { expect, test, type Page } from '@playwright/test';

// The lesson page when the learner moves from one lesson to the next. The
// page is not reloaded: SvelteKit reuses its components with the new
// lesson, so anything they set up for the old one must follow.

async function open(page: Page, path: string) {
	await page.goto(path);
	await page.locator('html[data-hydrated]').waitFor({ state: 'attached' });
}

async function nextLesson(page: Page, slug: string) {
	await page.getByRole('link', { name: /^Next: Lesson/ }).click();
	await expect(page).toHaveURL(`/lessons/${slug}`);
}

test.describe('on a wide screen', () => {
	test.use({ viewport: { width: 1440, height: 900 } });

	test('"On this page" follows the reader on the next lesson', async ({ page }) => {
		await open(page, '/lessons/01-hello-world');
		await nextLesson(page, '02-variables-and-data-types');
		const toc = page.getByRole('navigation', { name: 'On this page' });
		await expect(toc).toHaveCount(1);
		const link = toc.getByRole('link').nth(2);
		const id = (await link.getAttribute('href'))?.slice(1) ?? '';
		// Put that heading of lesson 2 in the band the observer watches.
		await page.evaluate((target) => {
			// Instant: the site scrolls smoothly, which a second scroll would cut short.
			const top = (document.getElementById(target)?.getBoundingClientRect().top ?? 0) + scrollY;
			window.scrollTo({ top: top - 150, behavior: 'instant' });
		}, id);
		await expect(link).toHaveAttribute('aria-current', 'location');
	});

	test('a lesson page has no duplicate ids', async ({ page }) => {
		for (const slug of ['01-hello-world', '26-simple-sockets', '31-makefiles']) {
			await open(page, `/lessons/${slug}`);
			const duplicates = await page.evaluate(() => {
				const ids = [...document.querySelectorAll('[id]')].map((element) => element.id);
				return ids.filter((id, i) => ids.indexOf(id) !== i);
			});
			expect(duplicates, slug).toEqual([]);
		}
	});
});

test.describe('on a phone', () => {
	test.use({ viewport: { width: 390, height: 844 } });

	test('the course outline closes when the learner picks a lesson', async ({ page }) => {
		await open(page, '/lessons/01-hello-world');
		const toggle = page.getByRole('button', { name: 'Course contents' });
		await toggle.click();
		await expect(toggle).toHaveAttribute('aria-expanded', 'true');
		await page
			.getByRole('navigation', { name: 'Course contents' })
			.getByRole('link', { name: /Variables and Data Types/ })
			.click();
		await expect(page).toHaveURL('/lessons/02-variables-and-data-types');
		await expect(toggle).toHaveAttribute('aria-expanded', 'false');
		await expect(page.getByRole('navigation', { name: 'Course contents' })).toBeHidden();
	});

	test('"On this page" starts closed on the next lesson, with one heading', async ({ page }) => {
		await open(page, '/lessons/01-hello-world');
		const details = page.locator('details', {
			has: page.locator('summary', { hasText: 'On this page' })
		});
		await details.locator('summary').click();
		await expect(details).toHaveAttribute('open', '');
		// The summary says "On this page"; the list inside does not repeat it.
		await expect(details.getByText('On this page', { exact: true })).toHaveCount(1);
		await nextLesson(page, '02-variables-and-data-types');
		await expect(details).not.toHaveAttribute('open');
	});

	test('a "Try it online" failure does not follow to the next lesson', async ({
		page,
		context
	}) => {
		await context.route('https://godbolt.org/api/shortener', (route) =>
			route.fulfill({ status: 503, body: 'busy' })
		);
		await open(page, '/lessons/01-hello-world');
		await page.getByRole('button', { name: 'Try it online' }).click();
		const failed = page.getByText('Compiler Explorer did not answer.');
		await expect(failed).toBeVisible();
		await nextLesson(page, '02-variables-and-data-types');
		await expect(page.getByRole('button', { name: 'Try it online' })).toBeVisible();
		await expect(failed).toHaveCount(0);
	});
});

test('no list sits inside a span on the lesson lists', async ({ page }) => {
	for (const path of ['/lessons', '/parts/4']) {
		await page.goto(path);
		await expect(page.locator('a[href^="/lessons/"] ul').first()).toBeAttached();
		expect(await page.locator('span ul').count(), path).toBe(0);
	}
});

test('a lesson prints without the site around it, code dark on white', async ({ page }) => {
	await page.emulateMedia({ colorScheme: 'dark' });
	await open(page, '/lessons/01-hello-world');
	await page.emulateMedia({ colorScheme: 'dark', media: 'print' });
	await expect(page.getByRole('heading', { level: 1 })).toHaveText('Hello, World!');
	await expect(page.locator('header').first()).toBeHidden();
	await expect(page.getByRole('navigation', { name: 'Course contents' })).toBeHidden();
	await expect(page.getByRole('contentinfo')).toBeHidden();
	expect(await page.locator('button').count()).toBeGreaterThan(0);
	expect(await page.locator('button').filter({ visible: true }).count()).toBe(0);
	const code = page.locator('pre.shiki').first();
	await expect(code).toBeVisible();
	const colors = await code.evaluate((element) => {
		const token = element.querySelector('span[style]') ?? element;
		return {
			background: getComputedStyle(element).backgroundColor,
			ink: getComputedStyle(token).color,
			page: getComputedStyle(document.documentElement).backgroundColor
		};
	});
	expect(colors).toEqual({
		background: 'rgb(255, 255, 255)',
		ink: 'rgb(0, 0, 0)',
		page: 'rgb(255, 255, 255)'
	});
});
