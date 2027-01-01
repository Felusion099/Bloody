<div align="center">

<img src="./docs/bloody-masthead.svg" width="100%" alt="Bloody">

### Your browser, built to make room for your work

Native Windows controls, an adaptable workspace, local voice and a developer toolbox.

<a href="https://github.com/Felusion099/Bloody/releases"><img src="./docs/releases.svg" width="32%" alt="Download Bloody"></a>
<a href="#inside-blo"><img src="./docs/framework.svg" width="32%" alt="Explore BLO"></a>
<a href="#performance"><img src="./docs/bench.svg" width="32%" alt="Benchmarks"></a>

[Install](#install) · [BLO architecture](#inside-blo) · [Developer tools](#built-for-building) · [Performance](#performance) · [Report a bug](https://github.com/Felusion099/Bloody/issues)

</div>

## Welcome to Bloody

[![Bloody intro video preview](docs/gallery/intro.jpg)](https://github.com/Felusion099/Bloody/blob/main/docs/gallery/intro.mp4)

[Watch the intro preview](https://github.com/Felusion099/Bloody/blob/main/docs/gallery/intro.mp4)

## Windows gallery

| New tab | Preferences |
| --- | --- |
| ![Bloody new tab](docs/gallery/home.jpg) | ![Layout previews and startup settings](docs/gallery/preferences.jpg) |
| **Live wallpaper** | **Docked terminal** |
| ![Local video wallpaper](docs/gallery/wallpaper.jpg) | ![Terminal docked in Bloody](docs/gallery/terminal.jpg) |

<details>
<summary>See the welcome screen and theme palette</summary>

![Bloody welcome screen](docs/gallery/welcome.jpg)

![All eight Bloody theme accents](docs/gallery/themes.jpg)

Choose Blood, Iris, Ember, Tide, Glacier, Amber, Rose, or Sage in **Preferences → Appearance**. **Wallpaper** has its own section for pictures, local videos, and ambient motion.

</details>

## Install

Open **[Bloody Releases](https://github.com/Felusion099/Bloody/releases)** and download the package for your device.

| Platform | Package |
| --- | --- |
| Windows x64 | Setup EXE or standalone EXE. Requires AVX2 and the shared WebView2 runtime. |
| Android | APK for Android 8.0 or newer. The current mobile build is a development preview. |

Windows builds are unsigned. The Android preview uses a development signing key. The standalone Windows EXE unpacks its bundled files on first launch.

[![BLO controls, BLO Engine and the Bloody home screen](docs/blo-ui.svg)](#inside-blo)

## Inside BLO

![BLO native controls and standalone Gallery illustration](docs/gallery.svg)

BLO is the native interface layer behind Bloody. Its controls and paint loop keep the browser's home screen independent of the web renderer.

| Layer | Responsibility |
| --- | --- |
| **BLO** · C++ / Win32 | Windows, sidebar, search, controls and keyboard input |
| **BLO Engine** · Direct2D / DirectWrite | Hardware-backed drawing and text |
| **Blood** | Layout, hit testing, animation timing and tab sleep policy |
| **Rust** | Windows memory-pressure checks, wallpaper sizing, domain filtering and offline speech worker |
| **WebView2** | Page rendering, JavaScript and network cache in the newer Windows build |

The repository currently contains the earlier CEF-based BLO source. The newer WebView2-based package is distributed through Releases when published.

![A browser startup flow for the earlier CEF-based BLO build](docs/flow.svg)

The diagram above illustrates the earlier CEF build. In the current Windows preview, WebView2 starts when you first open a site.

## Built for building

- **Terminal** — Open Bloody's local command panel or launch your preferred terminal application.
- **DevTools** — Inspect the current page with F12. Search GitHub repositories or open Trending from the browser.
- **Companion** — Chat with NVIDIA NIM, OpenRouter, OpenAI, Anthropic, Gemini or a compatible endpoint using your own key. Share a tab title and URL through an editable draft.
- **MCP discovery** — Connect a Streamable HTTP server and list its tools. Tool execution and direct agent integration are still being developed.
- **Offline voice** — Dictate or transcribe with TinyASR. The included language pack supports English, Russian and Ukrainian.
- **Capture** — Save screenshots and short voice recordings. Window recording and video trimming use a separately supplied FFmpeg executable.

## Performance

![Tab sleep in Bloody](docs/sleep.svg)

The native home screen loads before WebView2. Game and Efficiency modes can sleep eligible background tabs. Unloading is opt-in and reloads the page when selected.

| Local test | Summed working set |
| --- | ---: |
| Home | 83 MiB |
| Two small local pages | 437–439 MiB |
| After unloading one page | 391 MiB |

These are snapshots on an Intel Core i3-1115G4 with Intel UHD graphics. Shared pages may be counted more than once. Live sites and calls can use more memory. See [benchmark notes](BENCHMARKS.md) for the earlier build and methodology.

## Build from source

Run `.\stage.ps1` from the checkout in PowerShell to arrange files under `build`. Follow [BUILD.md](BUILD.md) with that directory as the application root. Generate the Blood header, import library and DLL in step 2. Only the packaged release includes those generated files. The standalone Gallery target lets you test the native controls without loading Chromium.



## Feedback

Tell us what happened, what you expected, and the Bloody version you're running. For performance reports, include your CPU, GPU, resolution and a repeatable page or scene. [Open an issue](https://github.com/Felusion099/Bloody/issues/new).

---

**Bloody** · Built with BLO
