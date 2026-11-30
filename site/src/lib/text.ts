/** Shorten `text` to at most `max` characters, on a word boundary, with an ellipsis. */
export function excerpt(text: string, max: number): string {
	const clean = text.replace(/\s+/g, ' ').trim();
	if (clean.length <= max) return clean;
	// Leave room for the ellipsis; a space just past the cut still counts as a
	// word boundary.
	const space = clean.slice(0, max).lastIndexOf(' ');
	const cut = space > max / 2 ? clean.slice(0, space) : clean.slice(0, max - 1);
	return `${cut.replace(/[\s,.;:!?-]+$/, '')}…`;
}

const COUNT_WORDS = [
	'zero',
	'one',
	'two',
	'three',
	'four',
	'five',
	'six',
	'seven',
	'eight',
	'nine',
	'ten'
];

/** A count as a word for prose ("six"), or as digits above ten. */
export function countWord(count: number): string {
	return COUNT_WORDS[count] ?? String(count);
}

/** A list for prose: ['26', '29', '30'] -> "26, 29 and 30". */
export function joinList(items: string[]): string {
	if (items.length <= 1) return items.join('');
	return `${items.slice(0, -1).join(', ')} and ${items.at(-1)}`;
}

/** `text` with its first letter in upper case. */
export function capitalize(text: string): string {
	return text.charAt(0).toUpperCase() + text.slice(1);
}
