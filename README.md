<div align="center">

<img src="./bloody-neon.png" width="100%" alt="Bloody">

**Bloody is a Windows browser built on BLO, our new native GUI framework.**

From the first tab to the last pixel of the sidebar, **BLO** draws the browser interface. Open a website and Chromium draws the page.

[![Windows x64 alpha](https://img.shields.io/badge/Windows_x64-Alpha_source-C51440?style=for-the-badge)](#build-from-source)
[![Benchmarks](https://img.shields.io/badge/Native_home-89–100_MiB-362533?style=for-the-badge)](BENCHMARKS.md)

[Explore BLO](#meet-blo) · [Install](#install) · [Shortcuts](GUIDE.md) · [How it works](#how-it-works) · [Build](#build-from-source) · [Feedback](https://github.com/Felusion099/Bloody/issues)

</div>

![Bloody's native Windows home screen](./home.png)

[![BLO controls → BLO Engine → Bloody home screen](docs/blo-ui.svg)](#meet-blo)

[Open full-size screenshots](./home.png) · [Customize](./settings.png) · [Search](./focused.png)

## Meet BLO

![BLO framework and an illustration of the standalone component gallery](docs/gallery.svg)

We built **BLO** to draw and operate Bloody’s sidebar, address field, home screen and settings. You can try the same controls in a second program that runs without a web engine.

| Component | What it does | Source |
| --- | --- | --- |
| **BLO** | Routes Windows events, manages focus and text input, and provides buttons, menus, toggles and sliders. | [blo.hpp](blo.hpp) |
| **BLO Engine** | Draws shapes and wallpaper with Direct2D, lays out text with DirectWrite and repaints damaged regions. | [engine.hpp](engine.hpp) |
| **Blood** | Compiles layout, hit testing and tab sleep rules into `blo.dll`. | [Layout](layout.blood) · [Lifecycle](lifecycle.blood) |
| **Bloody** | Connects the native interface to tabs, bookmarks, history and settings. | [App](bloody.hpp) · [Views](design.inl) |
| **Chromium Embedded Framework** | Loads websites, runs JavaScript and manages the HTTP cache inside the page area. | [Adapter](chromium.hpp) |

### Try BLO on its own

After steps 1 and 2 in the [build guide](BUILD.md), run `build.cmd gallery` from the staged source directory. Launch **Gallery.exe** beside **blo.dll**. Edit the button label, toggle the background, drag the intensity slider and select a new accent from the native menu.

The [Gallery example](gallery.cpp) derives from `blo::Window`. Its `draw()` method paints controls. The `click()` and `submit()` methods update state and call `redraw()`.

### Inside the browser


| Vertical tabs | Native controls | Background tabs |
| --- | --- | --- |
| Group, pin and reorder pages. Collapse the sidebar with **Ctrl+B**. | Change the wallpaper, accent and clock without opening a web page. | Choose which tabs can sleep and toggle Game mode with **Ctrl+G**. |

## Install

Check [Releases](https://github.com/Felusion099/Bloody/releases) for the alpha assets. If no packages are listed yet, [build from source](#build-from-source).

Requires Windows x64 and a processor with AVX2. The ZIP includes Chromium.

**Windows Setup** · Run `Bloody-Setup-v0.1.0-alpha.1-windows-x64.exe`. Open **Start → Bloody → Check for Bloody updates** to look for newer installers. Updates require your approval. [Installer and update guide](installer/README.md)

**Portable ZIP**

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

![BLO opens a window, Blood lays out controls and BLO Engine draws home. Entering a URL starts Chromium.](docs/flow.svg)

1. **The window opens.** C++ and Win32 handle input. Direct2D draws the shell and DirectWrite lays out text. A worker decodes the wallpaper.
2. **Blood calculates layout and tab behavior.** [Layout](layout.blood) and [lifecycle](lifecycle.blood) compile into blo.dll. They handle geometry, hit testing, animation timing and memory-pressure decisions.
3. **You open a site.** The [Chromium adapter](chromium.hpp) starts the bundled Chromium Embedded Framework on demand. Chromium renders websites, runs JavaScript and manages the HTTP cache.

### Which tabs can sleep?

![Active and pinned tabs stay awake. Game waits four seconds. Balanced waits four to 120 seconds.](docs/sleep.svg)

**You switch tabs.** Right-click a quiet tab and select **Allow sleep**. Game mode requests a freeze after about 4 seconds in the background. Balanced waits up to 120 seconds before polling delays. Active and pinned tabs stay awake. Leave sleep off for calls, games and unsaved work.

Game mode changes background activity. It cannot guarantee higher FPS. Only trusted unpacked extensions are supported experimentally. Store installs and cloud sync are unavailable. Read the [usage and privacy guide](GUIDE.md).

## Alpha measurements

![Summed working sets for the native home, a local page and two live views](docs/memory.svg)

Intel Core i3-1115G4 · Intel UHD · clean test profile · summed Windows working sets

| Workload | RAM |
| --- | ---: |
| Native home | 89–100 MiB |
| One small local page | 388–396 MiB |
| Two live views | 468 MiB |

First local navigation took 3,406 ms including engine startup. The next took 47 ms in the same view. Shared memory may count twice. Real websites can exceed these readings. [Method, timing details and limitations](BENCHMARKS.md).

## Build from source

Run `.\stage.ps1` from the checkout in PowerShell to arrange files under `build`. Follow [BUILD.md](BUILD.md) with that directory as the application root. Generate the Blood header, import library and DLL in step 2. Only the packaged release includes those generated files. The standalone Gallery target lets you test the native controls without loading Chromium.

## Credits

Thanks to **Anomaly**, the team behind [OpenCode](https://github.com/anomalyco/opencode) and the [Blood programming language](https://github.com/anomalyco/blood). Bloody uses Blood alongside C++20. The [Blood license](Blood-LICENSE.txt) covers the upstream Blood project.

Bloody and BLO are independent projects. Website rendering comes from the [Chromium Embedded Framework](https://github.com/chromiumembedded/cef) and [Chromium](https://www.chromium.org/).

## Report a problem

[Open an issue](https://github.com/Felusion099/Bloody/issues/new) with the version, Windows build, steps to reproduce and expected result. For game performance include the GPU, resolution, graphics preset and a repeatable scene. Remove personal details from screenshots and links.


---

**Share Bloody** · [#BLO](#meet-blo) · [#BloodLang](https://github.com/anomalyco/blood) · [#BloodyBrowser](https://github.com/Felusion099/Bloody) · [#Windows](https://github.com/topics/windows) · [#Chromium](https://github.com/topics/chromium) · [#Direct2D](https://github.com/topics/direct2d)
