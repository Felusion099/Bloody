<div align="center">

<img src="./bloody-neon.png" width="100%" alt="Bloody">

**A native Windows browser that waits until you open a website to start Chromium.**

[![Windows x64 alpha](https://img.shields.io/badge/Windows_x64-View_alpha_releases-C51440?style=for-the-badge)](https://github.com/Felusion099/Bloody/releases)
[![Benchmarks](https://img.shields.io/badge/Native_home-89–100_MiB-362533?style=for-the-badge)](BENCHMARKS.md)

[Install](#install) · [Shortcuts](GUIDE.md) · [How it works](#how-it-works) · [Build](#build-from-source) · [Feedback](https://github.com/Felusion099/Bloody/issues)

</div>

![Bloody's native Windows home screen](./home.png)

<img src="./pulse.svg" width="100%" alt="Native home → Open a site → Chromium starts">

| Vertical tabs | Native controls | Background tabs |
| --- | --- | --- |
| Group, pin and reorder pages. Collapse the sidebar with **Ctrl+B**. | Change the wallpaper, accent and clock without opening a web page. | Choose which tabs can sleep and toggle Game mode with **Ctrl+G**. |

## Install

Requires Windows x64 and a processor with AVX2. The ZIP includes Chromium.

1. Download `Bloody-v0.1.0-alpha.1-windows-x64.zip` from [Releases](https://github.com/Felusion099/Bloody/releases). GitHub’s **Code → Download ZIP** contains source files only.
2. Right-click the download, choose **Extract All**, then open **Bloody-Alpha**.
3. Double-click **Bloody.exe**. Keep the DLLs and folders beside it. To put it on your desktop, create a shortcut.

Press **Ctrl+L**, type an address and press **Enter**. The first website takes longer while Chromium starts.

> [!WARNING]
> This unsigned alpha has no automatic security updater. Use it for testing and keep sensitive accounts in an up-to-date browser. Save your work before closing. Session restore remembers URLs but loses unfinished forms.

<details>
<summary>Verify the download</summary>

In PowerShell from the download folder, run `Get-FileHash .\Bloody-v0.1.0-alpha.1-windows-x64.zip -Algorithm SHA256`. Compare the result with

`f8aa5847ea1ee2c27824ceaf59b1ae5273691a71e398ae09aaed70359808a1c5`

</details>

## Make it yours

Change the wallpaper, accent, clock and search engine in Settings. Drag tabs to reorder them, right-click to group or pin them, and use **Ctrl+B** to collapse the sidebar.

![Native settings panel](settings.png)

<details>
<summary>See the focused search field</summary>

![Search field with the dark rectangle fixed](focused.png)

</details>

| Action | Shortcut |
| --- | --- |
| Open or close a tab | Ctrl+T / Ctrl+W |
| Bookmark a page | Ctrl+D |
| History or downloads | Ctrl+H / Ctrl+J |
| Toggle Game and Balanced modes | Ctrl+G |

## How it works

1. **The window opens.** C++ and Win32 handle input. Direct2D draws the shell and DirectWrite lays out text. A worker decodes the wallpaper.
2. **Blood calculates layout and tab behavior.** [Layout](layout.blood) and [lifecycle](lifecycle.blood) compile into blo.dll. They handle geometry, hit testing, animation timing and memory-pressure decisions.
3. **You open a site.** The [Chromium adapter](chromium.hpp) starts the bundled Chromium Embedded Framework on demand. Chromium renders websites, runs JavaScript and manages the HTTP cache.
4. **You switch tabs.** Right-click a quiet tab and select **Allow sleep**. Game mode requests a freeze after about 4 seconds in the background. Balanced waits up to 120 seconds before polling delays. Active and pinned tabs stay awake. Leave sleep off for calls, games and unsaved work.

Game mode changes background activity. It cannot guarantee higher FPS. Only trusted unpacked extensions are supported experimentally. Store installs and cloud sync are unavailable. Read the [usage and privacy guide](GUIDE.md).

## Alpha measurements

Intel Core i3-1115G4 · Intel UHD · clean test profile · summed Windows working sets

| Workload | RAM |
| --- | ---: |
| Native home | 89–100 MiB |
| One small local page | 388–396 MiB |
| Two live views | 468 MiB |

First local navigation took 3,406 ms including engine startup. The next took 47 ms in the same view. Shared memory may count twice. Real websites can exceed these readings. [Method, timing details and limitations](BENCHMARKS.md).

## Build from source

Run `.\stage.ps1` from the checkout in PowerShell to arrange files under `build`. Follow [BUILD.md](BUILD.md) with that directory as the application root. Generate the Blood header, import library and DLL in step 2. Only the packaged release includes those generated files. The standalone Gallery target lets you test the native controls without loading Chromium.

## Report a problem

[Open an issue](https://github.com/Felusion099/Bloody/issues/new) with the version, Windows build, steps to reproduce and expected result. For game performance include the GPU, resolution, graphics preset and a repeatable scene. Remove personal details from screenshots and links.


---

**Share Bloody** · [#BloodyBrowser](https://github.com/Felusion099/Bloody) · [#Windows](https://github.com/topics/windows) · [#Chromium](https://github.com/topics/chromium) · [#Direct2D](https://github.com/topics/direct2d)
