// The site search: a MiniSearch index over lesson prose, one document per
// section (the text between two headings), plus one per source file holding
// its comments, which in this course are the lesson itself; one per glossary
// term; and one per section of the setup guide. It is built at build time
// into /search-index.json and loaded by the browser only when search opens.

import type { Options, SearchOptions } from 'minisearch';

export interface SearchDocument {
	/** Where the result goes: `<path>#<anchor>`, or `<path>` for the top of a page. */
	id: string;
	/** The page: `/lessons/<slug>`, `/glossary` or `/setup`. */
	path: string;
	/** Which page, as results show it: "Lesson 10: Pointers", "Glossary". */
	context: string;
	/** Indexed only on a page's first document, so one page is one title match. */
	title: string;
	/** Shown when the result has no heading of its own (a lesson's introduction). */
	pageTitle: string;
	/** The section heading, the file name for a source file's comments, or the term. */
	heading: string;
	text: string;
	/** A short excerpt of `text` to show in results. */
	excerpt: string;
}

export type SearchResultFields = Omit<SearchDocument, 'text' | 'title'>;

export const SEARCH_INDEX_PATH = '/search-index.json';

/** The same options must be used to build the index and to load it. */
export const INDEX_OPTIONS: Options<SearchDocument> = {
	fields: ['title', 'heading', 'text'],
	storeFields: ['path', 'context', 'pageTitle', 'heading', 'excerpt']
};

export const QUERY_OPTIONS: SearchOptions = {
	boost: { title: 4, heading: 2 },
	prefix: true,
	fuzzy: 0.15,
	combineWith: 'AND'
};
