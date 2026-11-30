// The slugs of the course's lessons, for validating what the browser sends.
//
// The production server has no repository to read, so the table of contents
// is inlined at build time (Vite's `?raw` import) and parsed with the same
// code the content loader uses. A new chapter in src/SUMMARY.md reaches this
// list on the next build.

import summary from '../../../../src/SUMMARY.md?raw';
import { parseSummary } from './content/summary.js';

export const LESSON_SLUGS: ReadonlySet<string> = new Set(
	parseSummary(summary).flatMap((part) => part.chapters.map((chapter) => chapter.slug))
);

export function isLessonSlug(value: string): boolean {
	return LESSON_SLUGS.has(value);
}
