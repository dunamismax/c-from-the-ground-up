<script lang="ts">
	import { COMPILER_NAME, lessonLink } from '#lib/compiler-explorer.js';

	// Opens the lesson in Compiler Explorer with its flags and example
	// arguments, ready to compile and run.
	let { fileHref, options, args }: { fileHref: string; options: string; args: string } = $props();

	let state = $state<'idle' | 'opening' | 'failed'>('idle');

	// A failure message belongs to the lesson it happened on.
	$effect.pre(() => {
		void fileHref;
		state = 'idle';
	});

	async function open() {
		// Open the tab now, while the click still counts as a user action, so
		// pop-up blockers allow it; point it at Compiler Explorer once the link
		// is ready.
		const tab = window.open('', '_blank');
		if (tab) tab.opener = null;
		state = 'opening';
		try {
			const url = await lessonLink(fileHref, { options, args });
			// A blocked pop-up (no tab) opens it here instead; a tab the
			// learner closed while waiting means they changed their mind.
			if (!tab) window.location.href = url;
			else if (!tab.closed) tab.location.href = url;
			state = 'idle';
		} catch {
			tab?.close();
			state = 'failed';
		}
	}
</script>

<div class="flex flex-wrap items-center gap-x-4 gap-y-2">
	<button
		type="button"
		class="inline-flex items-center gap-2 rounded-lg bg-accent px-4 py-2 text-sm font-semibold text-on-accent hover:bg-accent-hover disabled:opacity-70"
		disabled={state === 'opening'}
		onclick={open}
	>
		<svg class="size-4" viewBox="0 0 24 24" fill="currentColor" aria-hidden="true">
			<path d="M8 5v14l11-7z" />
		</svg>
		{state === 'opening' ? 'Opening Compiler Explorer…' : 'Try it online'}
	</button>
	<p class="text-sm text-muted" aria-live="polite">
		{#if state === 'failed'}
			Compiler Explorer did not answer. Try again, or compile it on your machine below.
		{:else}
			Runs the lesson in <a
				class="font-medium text-accent hover:underline"
				href="https://godbolt.org/"
			>
				Compiler Explorer
			</a>
			({COMPILER_NAME}), nothing to install.
		{/if}
	</p>
</div>
