<div align="center">

<img src="./docs/bloody-masthead.svg" width="100%" alt="Bloody">

### A Windows browser built on BLO

Vertical tabs, a customizable home screen and a native interface written with C++ and Blood.

[![Download Bloody](https://img.shields.io/badge/DOWNLOAD-BLOODY_RELEASES-cf2349?style=for-the-badge)](https://github.com/Felusion099/Bloody/releases)
<a href="#meet-blo"><img src="./docs/framework.svg" width="32%" alt="Explore BLO"></a>
<a href="#alpha-measurements"><img src="./docs/bench.svg" width="32%" alt="Benchmarks"></a>

[Install](#install) &nbsp; · &nbsp; [Shortcuts](GUIDE.md) &nbsp; · &nbsp; [How it works](#how-it-works) &nbsp; · &nbsp; [Build](#build-from-source) &nbsp; · &nbsp; [Report a bug](https://github.com/Felusion099/Bloody/issues/new)

</div>

## Welcome to Bloody

[![Welcome to Bloody with Start browsing and Personalize first on a crimson mountain backdrop](docs/intro.png)](docs/intro.png)

*The original welcome screen from the design preview. Current builds open directly on the home screen.*

| **Home** · Vertical tabs | **Search** · Quick shortcuts | **Settings** · Make it yours |
| :---: | :---: | :---: |
| [![Home](home.png)](home.png) | [![Search](focused.png)](focused.png) | [![Settings](settings.png)](settings.png) |

[![BLO controls → BLO Engine → Bloody home screen](docs/blo-ui.svg)](#meet-blo)

## Install

**Windows x64 · AVX2 required · Chromium included**

Open [GitHub Releases](https://github.com/Felusion099/Bloody/releases) and look under **Assets**. If the alpha is still in draft, [build from source](#build-from-source). GitHub’s **Code → Download ZIP** contains source files only.

| Choose | Get started |
| --- | --- |
| **Windows Setup** · 142.5 MiB | Run the setup EXE. Launch Bloody from Start. Use **Check for Bloody updates** to find newer versions. |
| **Portable ZIP** · 167.1 MiB | Choose **Extract All**, open **Bloody-Alpha** and run **Bloody.exe**. Keep the folder intact. |

[Installer and update guide](installer/README.md) · [Controls and privacy](GUIDE.md)

> [!WARNING]
> This unsigned alpha has no automatic security updates. Use it for testing. Save your work before closing because session restore remembers URLs but loses unfinished forms.

<details>
<summary>Verify the alpha.1 downloads with SHA-256</summary>

Run `Get-FileHash .\filename -Algorithm SHA256` in PowerShell, replacing `filename` with the downloaded file. Compare against the original builds below.

```text
Bloody-Setup-v0.1.0-alpha.1-windows-x64.exe
1973f8307d4662810e75a891ccb0acbd5ecbb7e538c95750ad35d8a38abb71aa

Bloody-v0.1.0-alpha.1-windows-x64.zip
f8aa5847ea1ee2c27824ceaf59b1ae5273691a71e398ae09aaed70359808a1c5
```

</details>

## Inside the browser

[![Bloody home with vertical tabs, shortcuts and the mountain wallpaper](home.png)](home.png)

Press **Ctrl+L** to search or enter a URL. **Ctrl+B** folds the sidebar away. Drag tabs to reorder them, or right-click to pin and group them.

<details>
<summary>Customize your workspace and see keyboard shortcuts</summary>

Choose a wallpaper, accent, clock and search engine in Settings.

![Native customization panel](settings.png)

| Action | Shortcut |
| --- | --- |
| Open or close a tab | Ctrl+T / Ctrl+W |
| Bookmark a page | Ctrl+D |
| History or downloads | Ctrl+H / Ctrl+J |
| Toggle Game and Balanced modes | Ctrl+G |

</details>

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
