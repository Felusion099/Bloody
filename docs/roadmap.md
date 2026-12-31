# Bloody roadmap

## Measure the shell and engine separately

The native BLO shell opens before CEF starts. Report the compressed download, installed footprint, startup time, idle working set and live workloads separately. The 100 MiB memory target is for the native home. Live pages need their own measurements. Record renderer, GPU and network process memory and test game frame times on the same hardware and settings.

Keep CEF as the offline compatibility build. Compare an optional package using the system [WebView2 Evergreen Runtime](https://learn.microsoft.com/en-us/microsoft-edge/webview2/concepts/distribution). Measure its download and its total resource use. Test trusted unpacked extensions and their APIs on both engines before making Chrome Web Store or Edge Add-ons compatibility claims. [WebView2 extension API](https://learn.microsoft.com/en-us/microsoft-edge/webview2/reference/winrt/microsoft_web_webview2_core/corewebview2profile?view=webview2-winrt-1.0.4402.50)

## Keep background work responsive

Blood owns layout and tab sleep decisions. Add Rust workers where measured workloads benefit, starting with bounded media and transcription queues. Use Windows memory pressure signals and protect visible pages, downloads, media and unsaved work. Compare tab controls with [Opera GX](https://www.opera.com/gx/features/gx-control) and use [Arc](https://arc.net/faq) as a reference for organizing tabs around work.

## Add tools on demand

- Add provider settings for NVIDIA NIM and OpenRouter. Store API keys in Windows Credential Manager and send page text only after an explicit user action.
- Start with summaries, editable diagrams and read-only page context. Show the destination and request approval before submitting forms or taking other consequential browser actions.
- Add opt-in clipboard history and recording controls with clear capture indicators. Load speech models only when selected. Evaluate [TinyASR](https://github.com/dkaraush/tinyasr) for local transcription.
- Evaluate separate sessions for OpenCode, Claude, Codex and other developer agents. Show the tools and permissions each connection requests. Keep optional local services such as [Freenet](https://freenet.org/) separate from everyday browsing.
- Extend the existing GitHub update checker with explicit channels, verified release artifacts and a recovery path before enabling automatic installs.
