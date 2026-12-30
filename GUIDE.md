# Bloody v0.1.0-alpha.1

This alpha adds the Bloody drop to the launcher and window icons and fixes the dark strip inside the home search box.


Extract the entire package and run **Bloody.exe**. Keep Bloody.dll, blo.dll, assets and the Chromium runtime alongside it. Gallery.exe demonstrates BLO with no browser engine. Windows x64 only. Use a current Windows installation with an AVX2-capable CPU. Local unsigned development build. It has no built-in security updater. Use an up-to-date mainstream browser for sensitive work.

The first window shows a native homepage. Type a site or search in the center or press Ctrl+L. Chromium starts on demand, so the first live page takes longer. Keep only one regular instance open. This build leaves the earlier Bloody profiles untouched.

## Everyday controls

- Ctrl+T opens a tab. Ctrl+W closes one. Ctrl+L edits the address. Ctrl+R reloads. Ctrl+D toggles a bookmark. Ctrl+B collapses the sidebar.
- Click the plus beside the shortcuts to add a site. Right-click favorites to rename, reorder, group, pin or remove them. The first four appear on the homepage. The Bookmarks list and favorites share one collection.
- Drag tabs within the same pinned section or use their right-click menu. A group label sorts related tabs together. Middle-click closes a tab. Entering the exact URL of an open tab switches to it. Duplicate from the tab menu to keep a second copy.
- Ctrl+H opens local history. Ctrl+J shows this session's downloads. Use Settings to change the wallpaper, brightness, accent, sidebar, animation, clock, pointer and search engine. Scroll to reach the remaining options.
- The lightning icon opens Performance. Ctrl+G switches between Game and Balanced. This changes sleep timing for explicitly eligible background tabs only. Right-click a quiet page and choose Allow sleep. Do not enable it on calls, audio, work in progress or games. Pinned and active tabs stay awake. A moon means Chromium was asked to freeze the page. The engine can decline. Game waits 4 seconds, Balanced waits 120 seconds or less under memory pressure, plus polling time. This has no effect on game graphics settings or FPS limits.
- The puzzle icon opens Extensions. Choose the manifest.json of a trusted unpacked local folder. You can toggle its registration or remove it. Restart after changes. Never register an untrusted folder. Its contents may change and may access page data. The store links are for browsing only.
- Exit saves the tab list. Pages reopen on selection with fresh URL requests. Forms, scroll positions and page state are not serialized. Save your work before closing. App shutdown can discard unsaved changes.

## Storage and privacy

The local profile lives under %LOCALAPPDATA%\Bloody\BLO. Windows DPAPI protects the browser's own session file for the current user. Chromium manages the separate website profile. Clearing the Bloody history list does not erase cookies, Chromium cache or downloaded files. Use Performance to request HTTP cache clearing. Geolocation prompts require confirmation. Camera, microphone and other permission prompts are denied in this preview.

Settings can open an isolated private window with an in-memory browsing context. It skips BLO session and history persistence and third-party extension registrations. Engine support files, crash records, logs and explicit downloads can remain on disk. Private windows do not anonymize network traffic. No cloud account or synchronization service is connected.

## Scope of this preview

This is an incremental implementation. The Windows BLO and BLO Engine code is independent of CEF. Native BLO draws the homepage, controls, tabs, settings, downloads list, history and extension registration interface. The production web engine is Chromium Embedded Framework (CEF) 150.0.26. There is no WebView2 fallback.

The design and native API coverage are partial. Menus, text input, title bar and file dialogs use Windows controls. The renderer uses Direct2D and DirectWrite with a WIC image decoder. It does not implement a Vulkan, D3D12, Metal or OpenGL backend. GPU availability on other machines, video encoding and decoding, high-refresh displays and screen readers have not been certified. Full UI Automation, gesture navigation, cursor trails, custom window decorations, adjustable blur, full theme packs, interactive permission management, custom DNS and cloud sync are pending.

Extension store installation, action popups, Brave/Chrome account compatibility, Chrome UI-dependent APIs, extension sync, extension permissions review and advanced policy controls are incomplete. The tested sample used only a content script and chrome.storage.local. The registration list reports user choices and cannot certify that a folder loaded successfully. There is no equivalent of the older AI side pane or Blood Reader in this separate build.

See BUILD.md for the implementation and BENCHMARKS.md for measurements.
