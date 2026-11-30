// Split a page this site rendered into its `<h2 id>` sections, as plain text,
// for the search index. Only for our own prerendered pages, whose markup we
// write: it is not a general HTML parser.

export interface HtmlSection {
	id: string;
	heading: string;
	text: string;
}

const ENTITIES: Record<string, string> = {
	amp: '&',
	lt: '<',
	gt: '>',
	quot: '"',
	apos: "'",
	nbsp: ' '
};

/** Markup to text: tags dropped, entities decoded, whitespace collapsed. */
export function htmlText(html: string): string {
	return html
		.replace(/<(script|style)[\s\S]*?<\/\1>/gi, ' ')
		.replace(/<[^>]+>/g, ' ')
		.replace(/&(#x[0-9a-f]+|#\d+|[a-z]+);/gi, (entity, name: string) => {
			if (name.startsWith('#x') || name.startsWith('#X')) {
				return String.fromCodePoint(Number.parseInt(name.slice(2), 16));
			}
			if (name.startsWith('#')) return String.fromCodePoint(Number(name.slice(1)));
			return ENTITIES[name.toLowerCase()] ?? entity;
		})
		.replace(/\s+/g, ' ')
		.trim();
}

/**
 * The sections of `html` that start with an `<h2>` carrying an id, up to the
 * next such heading or the end of the first `<article>` (or the document).
 */
export function htmlSections(html: string): HtmlSection[] {
	const start = html.search(/<article[\s>]/);
	const end = start === -1 ? -1 : html.indexOf('</article>', start);
	const body = start === -1 ? html : html.slice(start, end === -1 ? undefined : end);
	const heading = /<h2\b[^>]*\bid="([^"]+)"[^>]*>([\s\S]*?)<\/h2>/g;
	const found = [...body.matchAll(heading)];
	return found.map((match, i) => {
		const next = found[i + 1]?.index ?? body.length;
		return {
			id: match[1],
			heading: htmlText(match[2]),
			text: htmlText(body.slice(match.index + match[0].length, next))
		};
	});
}
