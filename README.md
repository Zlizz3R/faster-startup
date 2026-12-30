<div align="center">

# Faster Startup

**GTA VI in 10 to 14 seconds instead of 40 to 48** (measured on a Ryzen 9 9950X3D with an RTX 5090).<br>
One small download for all seven big launchers. It cuts out everything between you and the game that nobody needs.

[![Download](https://img.shields.io/github/v/release/Zlizz3R/faster-startup?label=download&color=3ddc84&cacheSeconds=3600)](https://github.com/Zlizz3R/faster-startup/releases/latest)
![Game](https://img.shields.io/badge/GTA%20VI-1.0.2.1-ff7a59)
![Tequila](https://img.shields.io/badge/Tequila-0.7.2%20to%201.0.0-8a93a6)
![VODKA](https://img.shields.io/badge/VODKA-0.9.1%20to%200.9.2-8a93a6)
![vodka-continued](https://img.shields.io/badge/vodka--continued-1.1.3-8a93a6)
![larp-more-better](https://img.shields.io/badge/larp--more--better-0.8.1%20to%200.9.1-8a93a6)
![Darner](https://img.shields.io/badge/Darner-v2026.12.28.01-8a93a6)
![Suspect Classic](https://img.shields.io/badge/Suspect%20Classic-3.1.1-8a93a6)
![VIctory Bogdy](https://img.shields.io/badge/VIctory%20Bogdy-3.4.1-8a93a6)
![VISE](https://img.shields.io/badge/VISE-0.9.0%20to%201.2.0-8a93a6)
[![License: MIT](https://img.shields.io/badge/license-MIT-3ddc84)](LICENSE)

<img src="docs/comparison.webp" width="860" alt="Nine starts at once: with Faster Startup you play after 11 to 14 seconds on VODKA, vodka-continued, Tequila, Darner, VIctory Bogdy, Suspect Classic and larp-more-better; larp-more-better without the mod takes 37 seconds with the intro skipped and 50 without">

<sub>All seven launchers with the mod, and larp-more-better without it, once with the intro skipped. 2x speed, the clocks count real seconds and stop when the world is to be seen. Sharper: <a href="docs/comparison.mp4">the same video as MP4</a></sub>

[**Download**](https://github.com/Zlizz3R/faster-startup/releases/latest) · [Install](#install) · [Measured](#measured) · [For port developers](#for-port-developers) · [Help](#if-something-is-odd)

</div>

## What it does

- **⏭️ Skips what nobody waits for:** the film with the logos (15 s), the camera flight before you may move, and two pauses of two seconds.
- **👤 Passes the account screen by itself**, and the idle wait before it.
- **📖 Reads things once instead of over and over:** the game's shader file (105,000 tiny reads), NVIDIA's profile database (21 times) and, on larp-more-better, whether each of the game's 24,000 pages of code can be written to (twice, 6 seconds).
- **🎮 Your controller works right away:** the first stick or trigger you move counts, no button needed first. And no more “Controller disconnected” at the start; if yours really disconnects later, the message comes as always.
- **🛟 Prevents “Failed to load”** after a long wait on the account screen, and a rare crash a few seconds after “Play”.

**Missions, cutscenes, the story, your saves and respawning are not touched. No game file is changed.**

<div align="center">
<img src="docs/pictures/larp-more-better.jpg" width="860" alt="larp-more-better, 22 seconds after the click on Play: already playing with Faster Startup (14 s), still loading without the mod and the intro skipped (34 s) and without the mod (48 s)">
</div>

## Install

1. **Close the game.**
2. **[Download the latest release](https://github.com/Zlizz3R/faster-startup/releases/latest)** and unpack it.
3. **Copy the folders `plugins`, `mods` and `bin` into the folder of your launcher.** It is the same for all of them; the files find out by themselves where they are.
4. **Start the game as always.** That's it, there is nothing to set up.

| Your launcher | Its folder is the one with this file in it |
|---|---|
| **Tequila** (Classic or Native) | `tequila.exe`, with ViceLauncher in `ports\recompdev-tequila\app` |
| **VODKA** | `vodka.exe`: press <kbd>Win</kbd>+<kbd>R</kbd>, type `%LOCALAPPDATA%\VODKA` and press Enter |
| **vodka-continued** | `vodka-continued.exe` |
| **larp-more-better** | `larp-launcher.exe` |
| **Darner** | `darner.exe`, beside `game_scarlett_master.exe` (VISE belongs there too) |
| **Suspect Classic** | `suspect-classic.exe` |
| **VIctory Bogdy** (AMD edition) | `victory-amd.exe` |

With ViceLauncher they are all in the folder `ports` inside ViceLauncher's folder.

**You need** GTA VI 1.0.2.1 and VISE (tested with 0.9.0 to 1.2.0). On any other version of the game the main part switches itself off. A launcher that is not in the list may work as well: only a few small parts ask for a name, and under a made-up name it was just as fast.

**Does it work?** The account screen flashes by without a click, and in `vise.log` there are lines that begin with `[faster-startup]`.

<details>
<summary><b>Tequila with the Native engine</b></summary>
<br>

It works there as well: you play after 15 seconds. Native has a “Fast Startup” of its own since 0.8.2, made after version 1.2.0 of this mod, but it does not leave out the camera flight yet, so with it alone it takes 30 seconds (Tequila 1.0.0, intro skipped, 3 starts each). The two get along, Tequila's stays out by itself when this mod is there. If you would rather have this mod step aside, set `step_aside=1` in `faster-startup.ini`. All other times here were measured with Classic, the default engine.

</details>

<details>
<summary><b>With 6Mods (gta6-mods.fr)</b></summary>
<br>

You don't have to copy anything, but look at its *Game folders* once: the "mods" folder must be the folder `mods` *inside* your launcher's folder, not the launcher's folder itself. If it is wrong, the game still starts, but you save less time, and `vise.log` says so.

</details>

<details>
<summary><b>Coming from 1.2.0 on Tequila?</b></summary>
<br>

Delete `winmm.dll` beside `tequila.exe`. It is no longer part of the mod and no longer needed, because `mods\xinput1_1.dll` does its work now. I took it out because Windows Defender reports it as a trojan (Posilod.CA!cl). I checked it and found nothing that does not belong there, so I think it is a false alarm, but I left it out to be safe.

</details>

<details>
<summary><b>Remove it</b></summary>
<br>

Delete `faster-startup.asi` and `faster-startup.ini` in `plugins` and in `bin\plugins`, and `faster-startup-early.dll` and `xinput1_1.dll` in `mods`.

</details>

<details>
<summary><b>Why is a file called <code>xinput1_1.dll</code>?</b></summary>
<br>

Most launchers load a file with the name of a system file before all other mods, and only then is it early enough. It has nothing to do with controllers.

</details>

## Measured

<div align="center">
<img src="docs/pictures/times.jpg" width="860" alt="Seconds until you can walk on all seven launchers, without the mod, without it but with the intro skipped, and with Faster Startup. The numbers are in the table below">
</div>

**“Can't I just skip the intro?”** That helps, but even then Faster Startup saves more than half of the rest, on every launcher.

<details>
<summary><b>The numbers as a table</b></summary>
<br>

| you can play after | without | without, intro skipped | with Faster Startup | less than with the intro skipped |
|---|---|---|---|---|
| VIctory Bogdy 3.4.1 | 40.1 s | 25.5 s | **10.3 s** | 60 % |
| vodka-continued 1.1.3 | 46.2 s | 31.6 s | **10.4 s** | 67 % |
| VODKA 0.9.2 | 47.1 s | 31.4 s | **10.5 s** | 66 % |
| Darner v2026.12.28.01 | 40.6 s | 26.7 s | **10.5 s** | 61 % |
| Tequila 0.8.2 | 41.7 s | 27.0 s | **11.1 s** | 59 % |
| Suspect Classic 3.1.1 | 43.2 s | 28.0 s | **12.6 s** | 55 % |
| larp-more-better 0.9.1 | 48.3 s | 34.1 s | **13.9 s** | 59 % |

</details>

<details>
<summary><b>How it was measured</b></summary>
<br>

Same PC (Ryzen 9 9950X3D, RTX 5090), same save, 3 starts each, in a 1920×1080 window with no other mods and the launchers' own settings. “Intro skipped” is without the mod, but with the film with the logos left out, as the launchers' own “skip intro” does it. The clock starts with “Play” and stops when you can move. The account screen was passed automatically in all cases, so without the mod your clicking time comes on top. In the video the clocks stop when the world is to be seen as well, up to two seconds later. Measured with 1.2.3; 1.2.4 is as fast.

VIctory Bogdy 3.4.1 is its edition for AMD cards, measured on the same RTX 5090. Its edition for NVIDIA is not tested. Suspect was measured with its Classic engine, vodka-continued 1.1.3 with the renderer it now calls Legacy.

</details>

<details>
<summary><b>Where the seconds go (on VODKA)</b></summary>
<br>

| Part | saves about |
|---|---|
| Camera flight before you may move | 8 s |
| `shaders.rpf` from memory instead of 105,000 small reads | 4 s |
| Two fixed pauses behind the loading picture | 4 s |
| NVIDIA's profile database read once instead of 21 times | 4 s |
| Account screen and the wait before it | 3 s, plus the time you take to click |
| VISE gets the list of the game's threads directly from Windows | 2 s |
| Shaders stay in memory, shorter naps while waiting for small files, remembered memory checks for ExtendedShops | 2 s together |
| NVIDIA's shader cache is opened while the world is loading | 0.7 s |
| Four cores stay free for the game while the graphics are prepared (from 12 cores on) | 0.5 s |
| Faster search through the list of default settings | 0.3 s |

From an earlier measurement with VODKA 0.9.1, where the start went from 42 to 13.5 seconds. So they add up to a little more than in the table above.

</details>

With many other mods it takes longer: on Tequila with about 30 mods, and with the film with the logos switched off already, it went from 35 s to **16 s**. Your numbers depend on your processor, your disk and your other mods.

## Settings

You don't have to change anything. Almost every part has its own switch in `plugins\faster-startup.ini`, on larp-more-better `bin\plugins\faster-startup.ini` (1 = on, 0 = off), for example `skip_camera_flight=0` if you like the flight.

## If something is odd

- **Nothing is faster:** look into `vise.log` for `[faster-startup]` (it is beside `tequila.exe` or `vodka.exe`, on larp-more-better in `bin`). If there is nothing, the files are in the wrong folder or VISE is missing. After a game update the mod waits for a new version.
- **“Failed to load” at the first start after a driver or launcher update:** the launcher then prepares its shaders anew, on VODKA for almost a minute, on larp-more-better much longer, and the game does not wait that long. It is the same without the mod, and your save is fine: choose *Load Game*. From the next start on it is fast again.
- **The mod presses F24** twice at the start, a key no keyboard has, so that the game knows a device is there. If one of your programs uses F24, set `send_f24=0`.
- **Memory:** for the first seconds the mod uses about 390 MB more, and gives it back about 20 seconds after you are in.
- **Anything else:** [open an issue](https://github.com/Zlizz3R/faster-startup/issues) and attach `vise.log` (it can contain your Windows user name).

## For port developers

You are welcome to build this into your port, all of it or single parts, on by default if you like. Just keep the MIT license note. All addresses are for GTA VI 1.0.2.1. VISE is only used to put in the hooks, so a version of your own does not need it.

| Part | Where in [`source`](source) | Good for |
|---|---|---|
| Camera flight, the two pauses, account screen, film with the logos | `faster-startup.cpp` | every port, it is in the game itself |
| `shaders.rpf` from memory, shorter naps, quicker search | `faster-startup.cpp` | every port; the first one also fits into your own file code |
| NVIDIA's profiles read once | `faster-startup-early.cpp`, 1 | ports that load DLSS or Streamline |
| Memory questions about the game's code | `faster-startup-early.cpp`, 3 | larp-more-better: ask once for a whole stretch |
| Shaders kept in memory, driver cache on the side | `faster-startup-early.cpp`, 4 and 5 | only sets two switches VODKA and its relatives already have |
| Thread list, ExtendedShops | `faster-startup-early.cpp`, 2 and 3 | only VISE and that mod, leave it out |

`xinput1_1.dll` and the changes to Windows' and NVIDIA's function tables are only needed because this is a mod. Questions? [Open an issue](https://github.com/Zlizz3R/faster-startup/issues).

## Source

Everything is in [`source`](source), with a script to build it yourself. The build is reproducible: with the same compiler you get exactly the `faster-startup.asi` from the release. `mods\xinput1_1.dll` and `mods\faster-startup-early.dll` are the same file, the `faster-startup-early.dll` the script builds; the first one loaded does the work. The script also builds the `winmm.dll` that was in 1.2.0.

Free and open source under the [MIT license](LICENSE): use it, change it, build it into anything you like. The code was written with AI (Claude).

**Built on this mod:** [Tequila](https://github.com/recompdev/tequila) (Native engine), [ButterCream](https://github.com/edwardteach247/ButterCream) and [Quick Entry](https://github.com/JiggsNephron/quick-entry) use parts of it. Thank you for the credit!

Built with the SDK of VISE by letilav0 ([MIT](THIRD-PARTY.md)).
Not affiliated with Rockstar Games, any of the launchers, VISE or NVIDIA.
