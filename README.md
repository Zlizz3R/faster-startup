<div align="center">

# Faster Startup

**GTA VI in 10 to 14 seconds instead of 40 to 48** (measured on a Ryzen 9 9950X3D with an RTX 5090; [slower PCs](#on-a-slower-pc)).<br>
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

Same PC (Ryzen 9 9950X3D, RTX 5090), same save, 3 starts each, in a 1920×1080 window with no other mods and the launchers' own settings. “Intro skipped” is without the mod, but with the film with the logos left out, as the launchers' own “skip intro” does it. The clock starts with “Play” and stops when you can move. The account screen was passed automatically in all cases, so without the mod your clicking time comes on top. In the video the clocks stop when the world is to be seen as well, up to two seconds later. Measured with 1.2.3; 1.2.5 is as fast.

VIctory Bogdy 3.4.1 is its edition for AMD cards, measured on the same RTX 5090. Its edition for NVIDIA is not tested. Suspect was measured with its Classic engine, vodka-continued 1.1.3 with the renderer it now calls Legacy.

</details>

<details>
<summary><b>Where the seconds go</b></summary>
<br>

Part by part, with what each one saves: [in the table for port developers](#for-port-developers), and in plain words on [the pages of the parts](docs/parts/README.md).

**How it was measured** (30 December 2026, Ryzen 9 9950X3D, RTX 5090, fast SSD): one start with everything on and one with each single part switched off, in turn, three rounds, on vodka-continued 1.1.3 unless it says otherwise. The seconds say how much longer the start takes without that part.

They do not simply add up: some parts work at the same time as others, and what is too little to measure on this PC can be more on a slower one.

</details>

### On a slower PC

<div align="center">
<img src="docs/pictures/slower-pc.jpg" width="860" alt="Seconds until you can walk on Darner, without the mod but with the intro skipped, and with Faster Startup: my PC as it is, with six cores, with a slow SSD, and with both. The numbers are in the table below">
</div>

My PC is a fast one, so I slowed it down (30 December 2026, on Darner):

- **Only six cores:** hardly any difference.
- **A slow SSD:** everything takes longer, but the mod still saves about 16 seconds. The street is there when the loading picture goes; some of the ground can be blurry for the first second or two.
- **A hard drive:** about two minutes, and the mod brings little or nothing. The game runs into its own time limits there: it lets you go before the place around you has loaded, so parts of the street can still be missing, with the mod and without it, and once it even said “Failed to load”. Put the game on an SSD if you can; that helps more than any mod.
- **Many other mods** cost time as well: on Tequila with about 30 of them, and with the film with the logos switched off already, it went from 35 s to **16 s**.

<details>
<summary><b>How I slowed it down, and what that can't show</b></summary>
<br>

| | without, intro skipped | with Faster Startup | starts each |
|---|---|---|---|
| My PC as it is (from the table above) | 26.7 s | **10.5 s** | 3 |
| six of the 16 cores | 25.2 s | **10.0 s** | 3 and 4 |
| slow SSD | 42.1 s | **26.3 s** | 3 |
| six cores and slow SSD | 41.7 s | **25.5 s** | 2 |
| hard drive | 119 to 156 s | 105 to 146 s | 3 and 5, one more failed to load |

- **The disks are imitated.** A test plugin lets every read of the game's files wait as long as such a disk would need, one after the other: 0.15 ms and 300 MB/s for the slow SSD, 6 ms and 150 MB/s for the hard drive. What was read once comes from memory. Windows, the graphics driver's files and Darner's cache stay on the fast SSD, as with a game on a second drive.
- **Six cores** means that the game may only use six of the 16. They are still fast ones, and the graphics card is still an RTX 5090. A real older PC will be slower than this.
- Measured on Darner's Native engine, built from its source on that day, otherwise as described above. The mod was 1.2.4, for most starts with six cores and from the hard drive already with parts of 1.2.5, which is as fast.

If you have an older PC, [tell me your times](https://github.com/Zlizz3R/faster-startup/issues). I would love to replace this with real ones.

</details>

## Settings

You don't have to change anything. Almost every part has its own switch in `plugins\faster-startup.ini`, on larp-more-better `bin\plugins\faster-startup.ini` (1 = on, 0 = off), for example `skip_camera_flight=0` if you like the flight.

## If something is odd

- **Nothing is faster:** look into `vise.log` for `[faster-startup]` (it is beside `tequila.exe` or `vodka.exe`, on larp-more-better in `bin`). If there is nothing, the files are in the wrong folder or VISE is missing. After a game update the mod waits for a new version.
- **The game never showed its window, and you had to end it in the Task Manager?** Very rarely 1.2.4 and older froze right at the start. Your save is fine, and 1.2.5 has the fix: please update.
- **“Failed to load” at the first start after a driver or launcher update:** the launcher then prepares its shaders anew, on VODKA for almost a minute, on larp-more-better much longer, and the game does not wait that long. It is the same without the mod, and your save is fine: choose *Load Game*. From the next start on it is fast again.
- **The mod presses F24** twice at the start, a key no keyboard has, so that the game knows a device is there. If one of your programs uses F24, set `send_f24=0`.
- **Memory:** for the first seconds the mod uses about 390 MB more, and gives it back about 20 seconds after you are in.
- **Anything else:** [open an issue](https://github.com/Zlizz3R/faster-startup/issues) and attach `vise.log` (it can contain your Windows user name).

## For port developers

You are welcome to build this into your port, all of it or single parts, on by default if you like. Just keep the MIT license note.

**It is not one big thing but fourteen small ones.** Each has a page of its own in plain words and its own place in the [source](source), nearly all have a file and a switch of their own, so you can take just one, test it alone and take it back alone. The seconds say how much longer the start takes without that part ([how it was measured](docs/parts/README.md)):

| Part | Saves | Good for |
|---|---|---|
| [Film with the logos](docs/parts/logo-film.md) | **14.6 s** | every port that still shows it |
| [Camera flight](docs/parts/camera-flight.md) | **6.9 s**, with the two pauses **10.2 s** | every port |
| [Shader file from memory](docs/parts/shaders-from-memory.md) | **5.1 s** | every port |
| [Two pauses](docs/parts/two-pauses.md) | **3.3 s** | every port, together with the camera flight |
| [Account screen](docs/parts/account-screen.md) | the time you take to press the button, and about **2 s** before it | every port |
| [NVIDIA's profiles read once](docs/parts/nvidia-profiles.md) | **2.3 s** | ports that load DLSS or Streamline |
| [Memory questions remembered](docs/parts/memory-questions.md) | **5.3 s** on larp-more-better | larp-more-better, and players with ExtendedShops |
| [List of threads](docs/parts/thread-list.md) | **4.0 s** | VISE only: ports can leave it out |
| [Shorter naps](docs/parts/short-naps.md) | **0.8 s** | every port |
| [Cores for the game](docs/parts/cores-for-the-game.md) | too little to measure here | ports that make pipelines on every core |
| [Driver's shader cache on the side](docs/parts/driver-cache.md) | too little to measure here | VODKA and its relatives |
| [Quicker search](docs/parts/quick-search.md) | too little to measure here | every port |
| [Shaders stay in memory](docs/parts/shaders-stay-in-memory.md) | too little to measure here | VODKA and its relatives |
| [A rare crash while loading](docs/parts/loading-picture-values.md) | no time, but a crash | every port that starts quickly |

**Start with the camera flight:** it helps every port, and it is two calls and one number. Then the two pauses, then the shader file.

`xinput1_1.dll` and the changes to Windows' and NVIDIA's function tables are only needed because this is a mod, and VISE is only used to put in the hooks. A version of your own needs neither. Questions? [Open an issue](https://github.com/Zlizz3R/faster-startup/issues).

## Source

Everything is in [`source`](source), with a script to build it yourself. The build is reproducible: with the same compiler you get exactly the `faster-startup.asi` from the release. `mods\xinput1_1.dll` and `mods\faster-startup-early.dll` are the same file, the `faster-startup-early.dll` the script builds; the first one loaded does the work. The script also builds the `winmm.dll` that was in 1.2.0.

Free and open source under the [MIT license](LICENSE): use it, change it, build it into anything you like. The code was written with AI (Claude).

**Built on this mod:** [Tequila](https://github.com/recompdev/tequila) (Native engine), [ButterCream](https://github.com/edwardteach247/ButterCream) and [Quick Entry](https://github.com/JiggsNephron/quick-entry) use parts of it. Thank you for the credit!

Built with the SDK of VISE by letilav0 ([MIT](THIRD-PARTY.md)).
Not affiliated with Rockstar Games, any of the launchers, VISE or NVIDIA.
