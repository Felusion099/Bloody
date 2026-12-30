# Bloody performance notes

## v0.1.0-alpha.1

One isolated instrumented run on an Intel Core i3-1115G4 with Intel UHD graphics. Memory is summed Windows working set across the test process tree. Shared pages can count twice. The local fixture was small.

| Workload | Result |
| --- | ---: |
| Native home, first three samples | 89, 90, 100 MiB |
| One local page | 388–396 MiB |
| Two live views | 468 MiB |
| First local navigation including engine start | 3,406 ms |
| Next local navigation in the same view | 47 ms |
| 40 switches between a native tab and a live view | 639,866 µs total, 16.0 ms mean |

Switch timing ends at UpdateWindow. It excludes display presentation and cannot establish game FPS. No RAM limit is enforced. Both window icon sizes were present. The test exited with code 0.

## Earlier preview


These are short Windows x64 development runs on the same i3-1115G4 / Intel UHD machine. They are useful for inspecting startup and local-page overhead. A local HTML page and one cacheable script are much lighter than a modern app or game. All measured browser builds used isolated profiles.

## Results

| Scenario | Observation |
| --- | --- |
| Native gallery, standalone | 40 MiB working set at about 1.8 seconds |
| Native home, final instrumented build | 86–89 MiB across the first three external readings |
| First localhost page | 389–391 MiB including Chromium children |
| Two live web views plus a native blank tab | 456–457 MiB |
| Direct2D | Hardware render target successfully created |
| Intel UHD host GPU memory | 45 MiB local segment usage sampled via DXGI, excluding CEF children |
| First instrumented window paint | 109 ms from Desktop construction through UpdateWindow; asynchronous wallpaper excluded |
| Restart with previous session | 78 ms from construction through UpdateWindow in the preceding build |
| First navigation including engine start | 1,875 ms to loading-complete in the final test, 2,781 ms in the preceding fresh run |
| Second navigation in the same tab | 31 ms to loading-complete in the final test |
| Third page in a second live view | 78 ms in the final run |
| 40 switches between a native blank tab and a live view | 653,752 μs total, about 16.3 ms per switch, through UpdateWindow |
| Extension sample | MV3 content script wrote titles Extension 1, 2 and 3. A warm restart continued with 4, 5 and 6. |
| HTTP cache | One request for /lib.js across three distinct same-origin test pages in the final run |
| Shutdown | Final app test exited with code 0 after closing two live views |

The script sampled Windows working sets roughly once per second and summed processes whose executable was the test copy. Some pages are shared, so this can double-count memory. Parent CPU time increased by 140.6 ms between the first and third samples, which include a screenshot and an instrumented performance panel visit. This is not an idle CPU benchmark. UpdateWindow does not prove that a frame reached the display. The timing starts after Windows has launched the bootstrap and loaded the module. No OS file caches were flushed.

## Comparison

Bloody 3 previously measured 166 MiB on its native home and 451 MiB on a simple local page. The new shell's memory reduction was largest on the homepage. The new CEF runtime requires substantially more disk space. The prior build used the system WebView2 runtime.

Chrome 159, opening the same local fixture in a new temporary Chrome profile, had 572–692 MiB of summed working sets over six later samples, with 11–14 processes. This comparison used Chrome's own startup behavior, one local page and a different Chromium version. Chrome processes were selected by the unique test user-data directory. This is a startup snapshot, not a claim about steady-state memory or relative speed across sites.

## Coverage

Four Blood tests passed, along with blood check and lint. The isolated test harness exercised text submission, title and navigation callbacks, cached script reuse, creation and switching of tabs, single and multi-page shutdown, native settings, encrypted session restoration and extension loading. A fresh profile was used for the final GPU readout. CEF also reported Windows registry extension entries with missing paths. The test extension was loaded separately from its folder.

Remaining measurements include sustained browsing and leak testing, input-to-photon delay, video encode/decode, scrolling frame percentiles, GPU utilization, full GPU memory accounting across children, controlled extension overhead, multiple refresh rates, network-page latency and Rave34 gameplay. No 60 FPS result or fixed total RAM ceiling is claimed.
