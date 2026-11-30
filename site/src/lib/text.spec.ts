import { describe, expect, it } from 'vitest';
import { capitalize, countWord, excerpt, joinList } from './text.js';

describe('excerpt', () => {
	it('keeps short text as it is, with whitespace collapsed', () => {
		expect(excerpt('  Hello,\n  world.  ', 50)).toBe('Hello, world.');
	});

	it('cuts long text on a word boundary and adds an ellipsis', () => {
		expect(excerpt('The quick brown fox jumps over the lazy dog', 20)).toBe('The quick brown fox…');
	});

	it('never returns more than max characters', () => {
		const text = 'word '.repeat(100);
		for (let max = 5; max < 60; max++) expect(excerpt(text, max).length).toBeLessThanOrEqual(max);
	});

	it('drops trailing punctuation before the ellipsis', () => {
		expect(excerpt('One, two, three, four, five', 17)).toBe('One, two, three…');
	});
});

describe('countWord', () => {
	it('spells out small counts and leaves larger ones as digits', () => {
		expect(countWord(6)).toBe('six');
		expect(capitalize(countWord(6))).toBe('Six');
		expect(countWord(10)).toBe('ten');
		expect(countWord(38)).toBe('38');
	});
});

describe('joinList', () => {
	it('joins with commas and a final "and"', () => {
		expect(joinList([])).toBe('');
		expect(joinList(['33'])).toBe('33');
		expect(joinList(['33', '35'])).toBe('33 and 35');
		expect(joinList(['26', '29', '30'])).toBe('26, 29 and 30');
	});
});
