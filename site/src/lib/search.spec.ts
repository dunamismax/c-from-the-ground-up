import MiniSearch from 'minisearch';
import { describe, expect, it } from 'vitest';
import { INDEX_OPTIONS, QUERY_OPTIONS, type SearchDocument } from './search.js';

const docs: SearchDocument[] = [
	{
		id: '/lessons/10-pointers',
		path: '/lessons/10-pointers',
		context: 'Lesson 10: Pointers',
		title: 'Pointers',
		pageTitle: 'Pointers',
		heading: '',
		text: 'A pointer holds a memory address.',
		excerpt: 'A pointer holds a memory address.'
	},
	{
		id: '/lessons/13-dynamic-memory-allocation#malloc',
		path: '/lessons/13-dynamic-memory-allocation',
		context: 'Lesson 13: Dynamic Memory Allocation',
		title: '',
		pageTitle: 'Dynamic Memory Allocation',
		heading: 'malloc',
		text: 'malloc reserves memory on the heap; free gives it back.',
		excerpt: 'malloc reserves memory on the heap; free gives it back.'
	}
];

describe('search', () => {
	it('finds sections by prefix after a JSON round trip', () => {
		const built = new MiniSearch(INDEX_OPTIONS);
		built.addAll(docs);
		const loaded = MiniSearch.loadJSON<SearchDocument>(JSON.stringify(built), INDEX_OPTIONS);
		const results = loaded.search('mallo', QUERY_OPTIONS);
		expect(results[0]).toMatchObject({
			id: '/lessons/13-dynamic-memory-allocation#malloc',
			heading: 'malloc',
			context: 'Lesson 13: Dynamic Memory Allocation'
		});
		expect(loaded.search('memory address', QUERY_OPTIONS).map((r) => String(r.id))).toEqual([
			'/lessons/10-pointers'
		]);
	});
});
