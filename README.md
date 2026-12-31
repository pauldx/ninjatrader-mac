# NinjaTrader 8 on a Mac

<p align="center"><img src="docs/images/logo.svg" alt="UnCorked logo: a ninja, price candles and a popping cork" width="760"></p>

**NinjaTrader 8, uncorked on macOS!** Smooth charts and live prices with one setup script.
No Windows, Parallels Desktop, Windows VPS or Boot Camp needed.

Unofficial Wine patches and setup scripts, tested on an Intel Mac.

> **Unofficial, and at your own risk.**
> - This project is not made, approved or supported by NinjaTrader or by the Wine project, and is not affiliated with either.
>   NinjaTrader is a trademark of its owner; the name is used here only to say which program this is for.
> - It contains no NinjaTrader files, does not change the program, and does not get around any login or licence check.
>   You need your own copy and account, and you must follow NinjaTrader's terms.
> - There is no warranty. Software can stop or show wrong data at any moment, and trading can lose you money.
>   Test with a simulated account, and have another way to close your positions.

## See it running

NinjaTrader 8 on an Intel iMac with live NQ prices and a **simulated** account. Account names, order IDs and order times are covered.

![NinjaTrader on macOS: orders on top, two live charts below](docs/images/overview.png)

**Trade from the chart.** Filled orders, the open position and its profit show up on the chart:

![Chart with filled simulated orders and an open position highlighted](docs/images/chart-order.png)

**Every fill is listed** in the Executions tab:

![Executions tab with the day's simulated trades highlighted](docs/images/executions.png)

**Your open position** in the Positions tab:

![Positions tab with one open simulated position highlighted](docs/images/positions.png)

## What you need

- An Intel Mac with macOS 15 or later. Apple silicon is untested: see [Apple silicon](#apple-silicon-help-wanted).
- 12 GB of free disk space, or 20 GB if you build Wine yourself.
- A NinjaTrader account with an email and password. Google sign-in does not work here.
- An internet connection. Setup downloads Microsoft .NET Framework 4.8 (about 170 MB).

## Tested on

| | |
|---|---|
| macOS | 15.6.1 (Sequoia) |
| Mac | One Intel iMac, Core i9-10910 |
| Graphics card | AMD Radeon Pro 5300 |

The graphics patches were only tested on this AMD card. Charts may look or perform differently on other graphics,
including Intel graphics and Apple silicon.

## Install

Type the commands in the Terminal app.

### Step 1. Get this folder

The path must not contain spaces.

```bash
xcode-select --install      # Apple's command line tools; skip if already installed
git clone https://github.com/pauldx/ninjatrader-mac.git ~/ninjatrader-mac
cd ~/ninjatrader-mac
```

### Step 2. Download NinjaTrader

Log in at https://ninjatrader.com and download `NinjaTrader.Install.msi`. Leave it in your `Downloads` folder.

### Step 3. Get Wine

Nothing to do: setup downloads a ready-made Wine package (about 100 MB) from this repository's releases and checks it.

To build Wine from source instead (Intel Macs only, about 20 to 60 minutes), install [Homebrew](https://brew.sh), then:

```bash
brew install mingw-w64 bison pkgconf freetype gnutls molten-vk winetricks cabextract
export BUILD_WINE=1
```

### Step 4. Run setup

```bash
./setup.sh ~/Downloads/NinjaTrader.Install.msi
```

What happens:

1. It checks your Mac, then downloads and unpacks Wine. If there is no package, it asks to build Wine: type `y`.
2. It asks you to accept Microsoft's licence for .NET Framework 4.8: type `y`. This part takes about 10 to 20 minutes.
3. NinjaTrader's own installer opens. Click through it and **keep the suggested folder**.
4. It prints `Ready`.

If it stops, read the `ERROR` line, fix that, and run the same command again. Finished steps are skipped.

### Step 5. Start and log in

```bash
open "dist/NinJaTrader_UnCorked_MacOS.app"
```

Log in with email and password. For quick access, drag the app from `dist` to the Dock, but do not move it out of this folder.

### Step 6. Turn on live prices

For real prices on a simulated account:

1. In Tools > Settings, turn on **Multi-provider**.
2. In Connections > Configure, add a **NinjaTrader** connection with account type **Simulation**.
3. Click Connections > **NinjaTrader**. The dot turns green.

Do not use the built-in **Simulation** connection. It shows `Simulation: (Logon failed)`.

## Use it

- **Check the Account field before any order.** `Sim101` is the local practice account. Live accounts have not been tested with this setup.
- **Move:** drag any title bar and all NinjaTrader windows move together. Hold Shift to move only one.
- **Line up:** run `scripts/arrange.sh`. The Control Center goes on top, the charts side by side below it, without overlap.
- **Zoom a chart with the mouse wheel:** click the chart, press `Ctrl`+`T`, and set **Scroll wheel function** to **Adjust horizontal scale**.
- **Restart:** run `scripts/relaunch.sh`. It closes NinjaTrader the normal way and opens it again.

## Give it to someone else

```bash
scripts/package.sh
```

This writes the ready-made Wine package and `wine-macos-x86_64-sources.tar`, the source code of everything in it, to `release/`.

The package contains Wine and libraries under the LGPL and other licences. If you pass it on, you must also offer
the matching source code: always put the sources file next to it. The licence texts are inside, under `wine/licenses/`.

**Never send `prefix-net48/`, `logs/` or a copy of the whole folder.** They hold your NinjaTrader login and
account data, plus NinjaTrader and Microsoft files that may not be passed on.

## Apple silicon: help wanted

Nobody has tested this on an M-series Mac yet. What we know:

- **The same package might run through Rosetta**, Apple's translator for Intel programs. This is unproven.
  The main risk is charts, because the graphics patches were only tested on an AMD card.
- **Rosetta is ending.** [Apple says](https://developer.apple.com/news/?id=w5ngl9k2) macOS 27 is the last release that
  supports it for ordinary Intel apps.
- **There is no native version here.** This build is Intel-only. Wine 11.23
  [reportedly added](https://www.iclarified.com/103935/wine-1123-adds-native-apple-silicon-support-on-macos) native
  Apple silicon support, but it needs macOS 27. NinjaTrader would still need an Intel emulator such as
  [FEX](https://www.codeweavers.com/blog/mjohnson/2026/7/31/crossover-preview-the-right-to-bear-arm64-on-mac).
  That is a separate, experimental project.

You are welcome to try it, on your own or with an AI coding assistant:

1. Clone this repository on an M-series Mac and open the folder in your assistant. `AGENTS.md` explains the code and the tests.
2. Try Rosetta first: run `softwareupdate --install-rosetta`, then follow [Install](#install). Use a simulated account.
3. For a native build, ask the assistant to port it. `scripts/build-wine.sh` stops on Apple silicon on purpose, and the
   patches would have to be moved to a newer Wine.
4. Check login, charts, text, live prices and closing windows. Do not let an assistant place orders or see your password.
5. Share the result: open an issue or pull request with your Mac model, macOS version and what worked or failed.
   If you publish a build, offer its source code next to it, and leave out all NinjaTrader and Microsoft files.

## What is changed in Wine

Base: Wine commit `4b6832c7412` (12.0-rc3). The patches are in `wine-patches/`.

| Patch | Problem | Fix |
|---|---|---|
| `0001-wined3d` | Charts showed a red X, then wrong colours. | Allow Direct3D feature level 10 without two OpenGL extensions macOS lacks. Keep a placeholder buffer that macOS needs. |
| `0002-d2d1` | Stray thin lines on line and area charts. | No extension where a line goes straight on; limit the length of sharp corners. |
| `0003-websocket` | "Type initializer for WebSocketProtocolComponent" error, no live prices. | `websocket.dll` was an empty shell; this implements it. |
| `0004-wined3d` | Charts and the mouse lagged. | Less waiting and fewer OpenGL calls per shape. |
| `0005-dwrite` | Text drew slowly. | Reuse the font size object. |
| `0006-winemac` | Possible crash when a window with a chart closes. | An OpenGL context was released twice. |
| `0007-dwrite` | NinjaTrader crashed ("Program Error", `dwrite+0x52ab`). | A font is shared between windows only after it has fully loaded. |

Setup also switches Windows to version 10, turns off WPF hardware acceleration, and on Retina screens draws at full resolution.

## Built with

| Language | Used for |
|---|---|
| C | The Wine patches: Direct3D, Direct2D, fonts and WebSocket. Also some tests |
| Objective-C | The Wine patch for the macOS window driver |
| Shell (Bash) | Setup, build, packaging and the launcher |
| C# | The helper that moves the windows together, and .NET tests |
| C++ | Drawing, font and speed tests |
| GLSL | Shader tests |
| JavaScript (Node.js) | The WebSocket test server |

It builds on Wine, FreeType, GnuTLS, MoltenVK, winetricks and .NET Framework 4.8.

## Folders

| Path | Contents |
|---|---|
| `LICENSE` | GNU LGPL 2.1 |
| `setup.sh` | Sets everything up |
| `dist/` | `NinJaTrader_UnCorked_MacOS.app`, the app you open |
| `docs/images/` | Screenshots for this page |
| `scripts/` | `build-wine.sh`, `package.sh`, `relaunch.sh`, `move-together.sh` (moves the windows as one), `arrange.sh` (lines them up), `wine` (runs any Windows program in the same environment) |
| `wine-patches/` | Changes to Wine |
| `wpftest/`, `wstest/` | Source of the drawing and WebSocket tests |
| `wine/`, `prefix-net48/`, `logs/`, `cache/`, `release/`, `build/`, `wine-src/` | Created on your Mac, never in git |

## If something goes wrong

- Look in `logs/`: `run.log` for the app, `configure.log`, `make.log`, `dotnet48.log` and `msi.log` for setup.
- NinjaTrader's own logs are in `~/Documents/NinjaTrader 8/log`.
- NinjaTrader does not start: check that the app is still inside `dist/` in this folder.
- `The folder path contains a space`: move the folder, for example to `~/ninjatrader-mac`.
- `The Wine package is damaged`: delete the `release/` folder and run setup again.
- `WebView2 is missing`: the login window needs it; setup prints the download link and the command.
- `'ProcessorNameString' not found` in NinjaTrader's log is harmless as far as we know.

## Licence

Copyright (C) 2026 pauldx, and the Wine authors for the parts of Wine in `wine-patches/`.

This project is free software under the GNU Lesser General Public License, version 2.1 or (at your option) any later
version, the same licence as Wine. It comes without any warranty. See [LICENSE](LICENSE).

NinjaTrader and Microsoft .NET Framework are not included and have their own licences.
