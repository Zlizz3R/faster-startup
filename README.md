<div align="center">

# Faster Startup

**GTA VI starts three times as fast on VODKA and twice as fast on larp-more-better: you play after 12 to 13 seconds.**<br>
A small mod that cuts out everything between you and the game that nobody needs.

[![Download](https://img.shields.io/github/v/release/Zlizz3R/faster-startup?label=download&color=3ddc84&cacheSeconds=3600)](https://github.com/Zlizz3R/faster-startup/releases/latest)
![Game](https://img.shields.io/badge/GTA%20VI-1.0.2.1-ff7a59)
![VODKA](https://img.shields.io/badge/VODKA-0.9.1-8a93a6)
![larp-more-better](https://img.shields.io/badge/larp--more--better-0.8.1-8a93a6)
![VISE](https://img.shields.io/badge/VISE-0.9.0-8a93a6)
[![License: MIT](https://img.shields.io/badge/license-MIT-3ddc84)](LICENSE)

<img src="docs/comparison.webp" width="860" alt="The same start twice, side by side: without the mod you play after 38.3 seconds, with Faster Startup after 12.5">

<sub>VODKA, shown at 2x speed, the timers count real seconds. Sharper: <a href="docs/comparison.mp4">the same video as MP4</a></sub>

</div>

## What it does

- **Passes the account screen by itself**, and the idle wait before it.
- **Skips the camera flight** before you may move. The loading picture fades straight to your character.
- **Skips two pauses** of two seconds behind the loading picture.
- **Reads things once instead of over and over**: the game's shader file (105,000 tiny reads), NVIDIA's profile database (21 times) and, on VODKA, 10,000 shader files (twice).
- **Prevents “Failed to load”** after a long wait on the account screen, and a rare crash a few seconds after “Play”.

Missions, cutscenes, the story, your saves and respawning are not touched. No game file is changed.

## Install

1. **Close the game.**
2. **[Download the latest release](https://github.com/Zlizz3R/faster-startup/releases/latest)** (`Faster-Startup-1.1.0.zip`) and unpack it. It is the same file for both launchers.
3. **Open the folder of your launcher.**
   - **VODKA:** press <kbd>Win</kbd>+<kbd>R</kbd>, type `%LOCALAPPDATA%\VODKA` and press Enter. It is the folder with `vodka.exe` in it.
   - **larp-more-better:** the folder with `larp-launcher.exe` in it.
4. **Copy the three folders `bin`, `mods` and `plugins`** from the download into it. Each file only works on the launcher it is made for. Windows adds the files to the folders you already have.
5. **Start the game as always.** That's it, there is nothing to set up.

You need **GTA VI 1.0.2.1**, **VISE 0.9.0** and one of the two launchers: **VODKA** (tested with 0.9.1) or **larp-more-better** (tested with 0.8.1). On any other version of the game its main part switches itself off.

**Does it work?** The account screen flashes by without a click. In `vise.log` (in the VODKA folder, on larp-more-better in `bin`) there are lines that begin with `[faster-startup]`.

**Remove it:** delete `faster-startup.asi` and `faster-startup.ini` in `plugins` and in `bin\plugins`, and `faster-startup-early.dll` and `xinput1_1.dll` in `mods`.

**Why is a file called `xinput1_1.dll`?** larp-more-better loads files with the name of a system file before all other mods, and only then is it early enough. It has nothing to do with controllers.

## Measured

Same PC (Ryzen 9 9950X3D, RTX 5090), same save, same mods. The clock starts with “Play” and stops when you can move. Without the mod, the account screen was clicked away after half a second.

| you can play after | without | with Faster Startup | |
|---|---|---|---|
| 5120×1440, about 20 mods (3 and 5 starts) | 42.0 s | **13.5 s** | 68 % less |
| 1920×1080 window, the video above | 38.3 s | **12.5 s** | 67 % less |

These two are VODKA. On **larp-more-better 0.8.1** it went from 26.8 s to **11.9 s** (56 % less): 3 starts each on the same PC, in a 1280×720 window with no other mods and with `LARP_PREWARM_TIER=fast`. The account screen was passed automatically in both cases, so your clicking time comes on top of the 26.8.

Your numbers depend on your processor, your disk and your other mods.

<details>
<summary><b>Where the seconds go (on VODKA)</b></summary>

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

</details>

## Settings

You don't have to change anything. Every part has its own switch in `plugins\faster-startup.ini`, on larp-more-better `bin\plugins\faster-startup.ini` (1 = on, 0 = off), for example `skip_camera_flight=0` if you like the flight.

## If something is odd

- **Nothing is faster:** look into `vise.log` for `[faster-startup]` (it is in the VODKA folder, on larp-more-better in `bin`). If there is nothing, the files are in the wrong folder or VISE is missing. After a game update the mod waits for a new version.
- **“Failed to load” at the first start after a driver or launcher update:** the launcher then prepares its shaders anew, on VODKA for almost a minute, on larp-more-better much longer, and the game does not wait that long. It is the same without the mod, and your save is fine: choose *Load Game*. From the next start on it is fast again.
- **“Controller disconnected” while loading:** touch any key. The mod presses F24 for this, a key no keyboard has. If one of your programs uses F24, set `send_f24=0`.
- **Memory:** for the first seconds the mod uses about 390 MB more, and gives it back about 20 seconds after you are in.
- **Anything else:** [open an issue](https://github.com/Zlizz3R/faster-startup/issues) and attach `vise.log` (it can contain your Windows user name).

## Source

Everything is in [`source`](source), with a script to build it yourself. The build is reproducible: with the same compiler you get exactly the files from the release.

Free and open source under the [MIT license](LICENSE): use it, change it, build it into anything you like.
Built with the SDK of VISE by letilav0 ([MIT](THIRD-PARTY.md)).
Not affiliated with Rockstar Games, VODKA, larp-more-better, VISE or NVIDIA.
