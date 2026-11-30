import MiniSearch from 'minisearch';
import { cComments, makefileComments } from '#lib/server/content/comments.js';
import { getCourse } from '#lib/server/content/index.js';
import { loadMarkdownPage } from '#lib/server/content/page.js';
import { htmlSections } from '#lib/server/html-sections.js';
import { INDEX_OPTIONS, type SearchDocument } from '#lib/search.js';
import { excerpt } from '#lib/text.js';
import type { RequestHandler } from './$types';

// The search index, built once at build time and served as a static file.
export const prerender = true;

export const GET: RequestHandler = async ({ fetch }) => {
	const course = await getCourse();
	const documents: SearchDocument[] = [];
	for (const lesson of course.lessons) {
		const path = `/lessons/${lesson.slug}`;
		const base = {
			path,
			context: `Lesson ${lesson.number}: ${lesson.title}`,
			pageTitle: lesson.title
		};
		for (const section of lesson.searchSections) {
			// The introduction carries the lesson title; empty sections such as
			// "Full Source" would only repeat it.
			if (section.id && !section.text) continue;
			documents.push({
				...base,
				id: section.id ? `${path}#${section.id}` : path,
				title: section.id ? '' : lesson.title,
				heading: section.heading,
				text: section.text,
				excerpt: excerpt(section.text, 140)
			});
		}
		for (const source of lesson.sources) {
			const text =
				source.language === 'makefile'
					? makefileComments(source.contents)
					: cComments(source.contents);
			documents.push({
				...base,
				id: `${path}#${source.id}`,
				title: '',
				heading: source.name,
				text,
				excerpt: excerpt(text, 140)
			});
		}
	}

	// The glossary, one document per term, pointing at the term itself.
	const glossary = await loadMarkdownPage('glossary.md');
	for (const term of glossary.terms) {
		documents.push({
			id: `/glossary#${term.id}`,
			path: '/glossary',
			context: 'Glossary',
			title: '',
			pageTitle: 'Glossary',
			heading: term.term,
			text: term.text,
			excerpt: excerpt(term.text, 140)
		});
	}

	// The setup guide is a page of its own (routes/setup), so index what it
	// renders, one document per section.
	const setup = await fetch('/setup');
	if (!setup.ok) throw new Error(`/setup answered ${setup.status} while building the search index`);
	const sections = htmlSections(await setup.text());
	if (sections.length === 0) throw new Error('/setup has no <h2 id> sections to index');
	sections.forEach((section, i) => {
		documents.push({
			id: `/setup#${section.id}`,
			path: '/setup',
			context: 'Setup guide',
			title: i === 0 ? 'Setup guide' : '',
			pageTitle: 'Setup guide',
			heading: section.heading,
			text: section.text,
			excerpt: excerpt(section.text, 140)
		});
	});

	const index = new MiniSearch<SearchDocument>(INDEX_OPTIONS);
	index.addAll(documents);
	return new Response(JSON.stringify(index), {
		headers: { 'content-type': 'application/json' }
	});
};
