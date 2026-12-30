# Bloody Windows installer

Run the standalone setup on Windows x64 with AVX2. It installs the complete browser for the current account, with a Start menu shortcut and optional desktop shortcut. No network is needed for installation. Uninstall through Windows Settings → Apps.

## Getting updates

Use **Start → Bloody → Check for Bloody updates**. This contacts the public GitHub releases API for Felusion099/Bloody when opened. It checks the 30 most recent releases, including alphas, for a newer matching x64 installer. It asks before opening the release page. Download the matching setup, save your work, close Bloody and run setup in the same location. No silent installation, background service or remote access is involved. Portable ZIP users can install Setup separately.

## Publishing an upgrade

1. Prepare a clean, tested runtime under `outputs/Bloody-Alpha` as described in [BUILD.md](../BUILD.md). Check every file in the directory before packaging. Include runtime licenses and assets. Keep profiles out.
2. From the repository root, run `.\installer\build.ps1 -Tag v0.1.0-alpha.2 -Compiler "C:\path\to\ISCC.exe"` in Windows PowerShell. The example uses the next alpha. Tested with Inno Setup 7.1.1 x64 and the Windows .NET Framework compiler.
3. Test the generated installer on a clean machine and over the previous version. Sign public builds with a trusted code signing certificate when available.
4. Create a GitHub release with the exact tag and attach `Bloody-Setup-v0.1.0-alpha.2-windows-x64.exe` from outputs, keeping the generated filename. Mark alphas as prereleases and publish. Drafts are ignored. Supported tags are vMAJOR.MINOR.PATCH and vMAJOR.MINOR.PATCH-alpha.N.
5. Run the update checker on the previous installation to confirm detection.

The initial alpha is unsigned. The checker only links to GitHub and does not authenticate or execute downloaded binaries.
