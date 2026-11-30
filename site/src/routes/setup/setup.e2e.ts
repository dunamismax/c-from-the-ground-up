import { expect, test } from '@playwright/test';

test('every command on the setup page has a copy button that copies it', async ({
	page,
	context
}) => {
	await context.grantPermissions(['clipboard-read', 'clipboard-write']);
	await page.goto('/setup');
	await page.locator('html[data-hydrated]').waitFor({ state: 'attached' });
	const blocks = page.locator('pre');
	const count = await blocks.count();
	expect(count).toBeGreaterThanOrEqual(8);
	await expect(page.getByRole('button', { name: 'Copy' })).toHaveCount(count);

	const macos = page
		.locator('div', { has: page.locator('pre', { hasText: 'xcode-select' }) })
		.last();
	await macos.getByRole('button', { name: 'Copy' }).click();
	await expect(macos.getByRole('button', { name: 'Copied' })).toBeVisible();
	expect(await page.evaluate(() => navigator.clipboard.readText())).toBe(
		'xcode-select --install\n'
	);
});
