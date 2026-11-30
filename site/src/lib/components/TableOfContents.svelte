<script lang="ts">
	import type { TocEntry } from '#lib/content/types.js';

	// "On this page": the lesson's headings, with the one being read marked.
	// `heading` is false where something else already says "On this page"
	// (the phone layout's <summary>); the list is then labelled directly.
	let { entries, heading = true }: { entries: TocEntry[]; heading?: boolean } = $props();
	const headingId = $props.id();
	let active = $state('');

	// Moving to another lesson reuses this component with new entries, so
	// watch the headings again whenever they change.
	$effect(() => {
		active = '';
		const headings = entries
			.map((entry) => document.getElementById(entry.id))
			.filter((element): element is HTMLElement => element !== null);
		const observer = new IntersectionObserver(
			(observed) => {
				for (const item of observed) {
					if (item.isIntersecting) active = item.target.id;
				}
			},
			{ rootMargin: '-80px 0px -70% 0px' }
		);
		headings.forEach((element) => observer.observe(element));
		return () => observer.disconnect();
	});
</script>

<nav
	aria-labelledby={heading ? headingId : undefined}
	aria-label={heading ? undefined : 'On this page'}
	class="text-sm"
>
	{#if heading}
		<p id={headingId} class="mb-3 font-semibold text-ink">On this page</p>
	{/if}
	<ul class="space-y-1.5 border-l border-line">
		{#each entries as entry (entry.id)}
			<li>
				<a
					href="#{entry.id}"
					class="-ml-px block border-l-2 py-0.5 text-muted hover:text-ink {entry.depth === 3
						? 'pl-6'
						: 'pl-3'} {active === entry.id
						? 'border-accent font-medium text-ink'
						: 'border-transparent'}"
					aria-current={active === entry.id ? 'location' : undefined}
				>
					{entry.text}
				</a>
			</li>
		{/each}
	</ul>
</nav>
