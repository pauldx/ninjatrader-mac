# AGENTS.md

Guidance for developers and AI coding assistants working in this repository.

## What this is

Runs the Windows app NinjaTrader 8 (.NET Framework 4.8, WPF, SharpDX, WebView2) on Intel Macs with macOS 15+, using Wine plus seven patches. The repo holds only scripts, patches and test sources. Wine itself, the Windows folder and the app are created on each Mac and are never in git. User-facing instructions are in `README.md`.

## Rules

- `prefix-net48/` is the user's live install, with a saved login. Never run tests in it, copy it, or print from it. Use a separate prefix (below).
- `~/Documents/NinjaTrader 8` is shared by every prefix. `Config.xml` there holds tokens; `log/` and `trace/` can contain account data.
- The user types the NinjaTrader password. Never click Buy, Sell, Rev or Close, not even on a simulated account.
- After every change that affects the app, relaunch it with `scripts/relaunch.sh`. Never force-quit it; the user logs in and answers its questions.
- `.gitignore` is a whitelist: a new top-level file or folder is ignored until it is added there.
- Never put NinjaTrader or Microsoft files in git or in the release package.
- The project is LGPL-2.1-or-later (`LICENSE`), like Wine. Patches must keep the copyright lines of the files they change.
- Do not decompile or patch NinjaTrader, and do not present this project as made or approved by NinjaTrader.

## Commands

```bash
./setup.sh [NinjaTrader.Install.msi]   # whole setup; finished steps are skipped
scripts/build-wine.sh                  # fetch, patch, build Wine into wine/ (stops if wine/ exists)
scripts/package.sh                     # wine/ + libraries -> release/wine-macos-x86_64.tar.xz, then runs collect-sources.sh
scripts/wine <program.exe> [args]      # run any Windows program in this environment
open "dist/NinJaTrader_UnCorked_MacOS.app"  # start NinjaTrader; output goes to logs/run.log
```

`package.sh` and `collect-sources.sh` read Wine's source from `wine-src/`, or from the clone named in `WINE_GIT`.
`build-wine.sh` honours `WINE_REPO` (for example a local clone), `JOBS` and `MACOSX_DEPLOYMENT_TARGET`.
There is no linter; use `bash -n` on the scripts.

### Tests

Make a test prefix once (asks about Microsoft's .NET licence, stops before NinjaTrader):

```bash
WINEPREFIX=$PWD/prefix-probe ./setup.sh /nonexistent.msi
export WINEPREFIX=$PWD/prefix-probe     # must be an absolute path
```

Drawing (Direct2D through wined3d). For 32-bit use `i686-w64-mingw32-g++`:

```bash
cd wpftest
x86_64-w64-mingw32-g++ -static -O1 -o lines.exe lines.cpp -ld2d1 -lole32 -lwindowscodecs -luuid
x86_64-w64-mingw32-g++ -static -O1 -o px2.exe px2.cpp -ld2d1 -ldwrite -lole32 -lwindowscodecs -luuid
../scripts/wine lines.exe               # ends with "LINES PASS"
```

`bench.cpp` measures drawing speed: build like `px2.cpp` plus `-ld3d11`, run `bench.exe 60` (ms per frame). It opens a window on the screen.
`px.cpp` builds like `lines.cpp`. `px` and `px2` print "got/want" colours and do not fail by exit code: compare them.

Window helper (`scripts/move-together.cs`): compile it and `move.cs` in `wpftest/` with .NET's `csc.exe`, start `move-together.exe move`, then run
`move.exe arrange` (no mouse input, "ARRANGE PASS") and `move.exe` (takes over the mouse for about a minute, "MOVE PASS").

Fonts shared between threads (crash test for patch 7, about 8 s):

```bash
x86_64-w64-mingw32-g++ -w -static -O1 -o cmap.exe cmap.cpp -ldwrite -luuid
../scripts/wine cmap.exe "Z:$PWD/../wine/share/wine/fonts/tahoma.ttf"    # ends with "CMAP PASS"
```

WebSocket. `stress.c` needs no server; `client.cs` runs .NET's `ClientWebSocket` against `server.js`, plain and TLS:

```bash
cd wstest
x86_64-w64-mingw32-gcc -O1 -o stress64.exe stress.c && ../scripts/wine stress64.exe    # "stress ok"
openssl req -x509 -newkey rsa:2048 -nodes -keyout key.pem -out cert.pem -days 30 -subj /CN=localhost
../scripts/wine 'C:\windows\Microsoft.NET\Framework64\v4.0.30319\csc.exe' /nologo /platform:x64 /out:client64.exe client.cs
node server.js 90000 &                  # exits by itself after 90 s
../scripts/wine client64.exe            # ends with "ALL PASS"
```

For 32-bit use `/platform:x86` or `i686-w64-mingw32-gcc`. Test both: NinjaTrader is 64-bit, but both DLLs are shipped.
The other files in `wpftest/` are one-off probes from debugging, not a suite.

## How it fits together

- **`scripts/env.sh` is the base of everything.** It works out `ROOT` from its own location and sets `WINEPREFIX` (default `prefix-net48`) and `DYLD_FALLBACK_LIBRARY_PATH`. `setup.sh`, the other scripts and the launcher source it, so the folder can be moved. The launcher finds it four levels up from `Contents/MacOS`, so the app must stay in `dist/`. The path must not contain spaces.
- **`DYLD_*` is stripped by macOS** whenever a system program (`/bin/bash`, `/usr/bin/perl`) starts another one. So it is set in the script that starts Wine, not by its caller. Without it, Wine cannot find FreeType or GnuTLS (no fonts, no TLS).
- **Call `update_prefix` (in `env.sh`) before starting Wine.** After `wine.inf` changes, Wine updates the prefix at its next start, and with .NET loaded that shows a `rundll32.exe` "could not be started" dialog. The function updates without .NET first.
- **Two ways to get Wine.** `setup.sh` unpacks `release/wine-macos-x86_64.tar.xz`, downloading it first if it is missing (`PKG_URL`, `PKG_SHA256`; skipped with `BUILD_WINE=1`), else runs `build-wine.sh`. After a new package, update both values and upload the package together with its sources file: the licences require it. `package.sh` copies FreeType, GnuTLS, MoltenVK and their dependencies into `wine/lib/external`, rewrites them to `@loader_path`, and stops if anything still refers to Homebrew. It only accepts a Wine made by `build-wine.sh`, whose configure flags switch off the optional libraries.
- **Prefix setup order matters:** `wineboot` with `WINEDLLOVERRIDES="mscoree,mshtml="` (otherwise it stalls in a .NET prefix), .NET 4.8 through winetricks, Windows 10 mode (winetricks leaves another version set), then `DisableHWAcceleration=1` for WPF. On a Retina screen also `RetinaMode=y` with `LogPixels=192`, always together. Change them only while NinjaTrader is closed. Then stop Wine's leftover services (`WINEPREFIX=... wine/bin/wineserver -k`): they keep the old value, and windows come out half size.

### Wine patches

`wine-patches/` applies in order to the commit pinned as `WINE_COMMIT` in `build-wine.sh`.

1. `wined3d`: charts need Direct3D feature level 10, which macOS OpenGL lacks two extensions for. Also keeps the buffer behind the dummy buffer texture; deleting it makes `texelFetch` shaders return garbage on the tested AMD driver.
2. `d2d1`: line joins no longer extend past straight-through points, and sharp corners are limited.
3. `websocket`: implements `websocket.dll`, which was a stub. .NET's `ClientWebSocket` needs it for live prices. Its error values are .NET's own (`0x80000050`-`52`), hence the `WS_E_*` names.
4. `wined3d`: speed. macOS OpenGL lacks `ARB_buffer_storage`, so discard maps get fresh memory that is uploaded on unmap. `wined3d_device_context_set_state` sends only differences, because d2d1 swaps the whole state twice per shape. Redundant GL calls are skipped: each one costs about 1.5 us through Wine.
5. `dwrite`: keeps the last font size on the face. Callers must hold `fontface->cs`. This changes `dwrite.so`, not a DLL.
6. `winemac`: `-[NSOpenGLContext dealloc]` calls `clearDrawable`; queuing that on the main thread released the context twice. This changes `winemac.so`.
7. `dwrite`: a font's character map, tables and shaping cache are loaded on a private copy and published when complete. NinjaTrader's windows run on several threads and share fonts; before this it crashed in `dwrite+0x52ab`.

To change one, commit in a Wine clone and regenerate with `git format-patch`. Use `git apply`, not `git am`: the `From:` lines were removed on purpose, to keep email addresses out.

To rebuild a single DLL after a full build, with Homebrew's bison first on `PATH`:

```bash
make -C build dlls/websocket/x86_64-windows/websocket.dll dlls/websocket/i386-windows/websocket.dll
```

A DLL lives in two places: `wine/lib/wine/<arch>-windows/` and a copy in the prefix (`system32` is 64-bit, `syswow64` is 32-bit). Replace both, with NinjaTrader closed. `.so` files live only in `wine/lib/wine/x86_64-unix/`.

## Known limits

- Google sign-in shows a blank window; use email login.
- NinjaTrader's built-in "Simulation" connection fails. Use a "NinjaTrader" connection with account type Simulation, with Multi-provider on.
- Not tested: NinjaTrader's install step in `setup.sh`, the .NET download, other Macs, Apple silicon, live orders.
