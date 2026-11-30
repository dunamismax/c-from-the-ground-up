import { describe, expect, it } from 'vitest';
import { htmlSections, htmlText } from './html-sections.js';

describe('htmlText', () => {
	it('drops tags, decodes entities and collapses whitespace', () => {
		expect(htmlText('<p>Run <code>cc -o hello</code>\n &amp; then <b>./hello</b>&#33;</p>')).toBe(
			'Run cc -o hello & then ./hello !'
		);
		expect(htmlText('<script>let x = 1;</script>Text&nbsp;here &#x2014; ok')).toBe(
			'Text here — ok'
		);
	});
});

describe('htmlSections', () => {
	it('splits the article at its h2 headings', () => {
		const html = `<header><h2 id="nav">Menu</h2></header>
			<article><h1>Setup</h1><p>Intro.</p>
			<h2 id="macos">macOS</h2><p>Install the <code>xcode-select</code> tools.</p>
			<h2 class="x" id="linux"><a href="#linux">Linux</a></h2><pre>sudo apt install gcc</pre>
			</article><footer><h2 id="footer">Footer</h2></footer>`;
		expect(htmlSections(html)).toEqual([
			{ id: 'macos', heading: 'macOS', text: 'Install the xcode-select tools.' },
			{ id: 'linux', heading: 'Linux', text: 'sudo apt install gcc' }
		]);
	});
});
