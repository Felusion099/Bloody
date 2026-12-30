# Build and architecture

After step 5 run `python source/embed_icon.py` from the application directory with Python 3 on Windows. Use the unsigned bootstrap before any signing step.


## Boundaries

- **BLO Engine** lives in engine.hpp. A Canvas interface supports draw operations. Engine owns the hardware-first Direct2D HWND render target, retained back buffer, solid brush, reusable DirectWrite formats, texture and vector path. Native WM_PAINT damage rectangles clip painting. A worker thread decodes wallpaper through WIC. Target loss recreates resources. Direct2D handles GPU batching and resident memory. This is a Windows backend, with a software fallback on unsupported systems.
- **BLO** lives in blo.hpp. Window owns the Win32 loop adapter, event dispatch, focus, edit control, menus, hit regions, cursor, tooltips, button/toggle/slider/scrollbar widgets and high-DPI coordinates. Native text entry and window framing preserve platform behavior. Gallery.cpp uses this layer without Chromium.
- **Blood** lives in blood/*.blood. Its compiled C ABI provides DIP layout constraints, hit testing, tweening, scrolling, memory-pressure rules and scheduling. Native Windows integration and the browser controller are C++20. There is no Rust dependency. The Blood compiler, CEF SDK headers and build tools are development dependencies only.
- **Bloody** lives in browser.cpp, bloody.hpp, design.inl and commands.inl. The application owns navigation, native views and user preferences. profile.hpp protects the local session via Windows DPAPI. metrics.hpp reports the host GPU budget usage and an approximate working set across the current process tree.
- **Chromium adapter** lives in chromium.hpp. It uses the CEF C ABI directly, the sandbox bootstrap, native child windows and the CEF message pump after lazy initialization. The browser never uses an embedded web page to draw BLO. This does not include an HTML engine built from scratch.

## Rebuild

1. Use an x64 Visual Studio developer prompt with the Windows SDK, Visual C++ tools, Clang and Blood 0.0.23. The included build.cmd can locate VS 18 Community on this machine. Use a configured developer prompt elsewhere.
2. Copy the blood directory to scratch space. Run blood test, blood check and blood lint there. Then run `blood build blo --release --emit cdylib --emit-header blo.h -o blo.dll`. Copy blo.dll to the application directory and blo.h and blo.lib to source. Those generated files are included.
3. For the standalone demo, run `build.cmd gallery` from source. The result is Gallery.exe. Its only non-system binary dependency is blo.dll.
4. Download the matching [CEF Windows 64 minimal distribution](https://cef-builds.spotifycdn.com/index.html#windows64) and set CEF_SDK to the extracted directory containing include and Release. Build tested with cef_binary_150.0.26+g3457369+chromium-150.0.7871.323_windows64_minimal.tar.xz. The downloaded archive matched its published SHA-1 metadata. Do not mix SDK or bootstrap versions.
5. Run `build.cmd app` to produce Bloody.dll. The release bootstrap.exe is named Bloody.exe. Copy the matching Release runtime DLLs, JSON and snapshot, Resources package files, icudtl.dat, en-US locale files, CREDITS.html and LICENSE.txt beside the app as in this package. For updates, rebuild the adapter against the new SDK and replace its matched runtime set. The gallery and BLO engine do not depend on browser API versions.

## Reference material

The installed Blood compiler's `blood guide ui` was used to study view construction and state-driven invalidation. BLO has its own Win32 implementation. [CEF sandbox setup](https://github.com/chromiumembedded/cef/blob/master/docs/sandbox_setup.md) documents the bootstrap arrangement. [CEF issue 3859](https://github.com/chromiumembedded/cef/issues/3859) discusses Chrome UI limitations in Alloy. [Direct2D](https://learn.microsoft.com/en-us/windows/win32/direct2d/direct2d-overview) supplies native hardware drawing. Chromium's distribution notices and the Blood license accompany the build.
