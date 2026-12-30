<div align="center">

# Faster Startup

**GTA VI starts more than three times faster, on all seven big launchers: you play after 10 to 14 seconds instead of 40 to 48.**<br>
A small mod that cuts out everything between you and the game that nobody needs.

[![Download](https://img.shields.io/github/v/release/Zlizz3R/faster-startup?label=download&color=3ddc84&cacheSeconds=3600)](https://github.com/Zlizz3R/faster-startup/releases/latest)
![Game](https://img.shields.io/badge/GTA%20VI-1.0.2.1-ff7a59)
![Tequila](https://img.shields.io/badge/Tequila-0.7.2%20to%200.8.2-8a93a6)
![VODKA](https://img.shields.io/badge/VODKA-0.9.1%20to%200.9.2-8a93a6)
![vodka-continued](https://img.shields.io/badge/vodka--continued-1.1.3-8a93a6)
![larp-more-better](https://img.shields.io/badge/larp--more--better-0.8.1%20to%200.9.1-8a93a6)
![Darner](https://img.shields.io/badge/Darner-v2026.12.28.01-8a93a6)
![Suspect Classic](https://img.shields.io/badge/Suspect%20Classic-3.1.1-8a93a6)
![VIctory Bogdy](https://img.shields.io/badge/VIctory%20Bogdy-3.4.1-8a93a6)
![VISE](https://img.shields.io/badge/VISE-0.9.0%20to%201.2.0-8a93a6)
[![License: MIT](https://img.shields.io/badge/license-MIT-3ddc84)](LICENSE)

<img src="docs/comparison.webp" width="860" alt="The same start twice, side by side: without the mod you play after 38.3 seconds, with Faster Startup after 12.5">

<sub>VODKA, shown at 2x speed, the timers count real seconds. Sharper: <a href="docs/comparison.mp4">the same video as MP4</a></sub>

</div>

## What it does

- **Passes the account screen by itself**, and the idle wait before it.
- **Skips the film with the logos**, unless your launcher does that already. It is 15 seconds long.
- **Skips the camera flight** before you may move. The loading picture fades straight to your character.
- **Skips two pauses** of two seconds behind the loading picture.
- **Reads things once instead of over and over**: the game's shader file (105,000 tiny reads), NVIDIA's profile database (21 times), on VODKA 10,000 shader files (twice) and, on larp-more-better, whether each of the game's 24,000 pages of code can be written to (twice, 6 seconds).
- **No more “Controller disconnected” at the start.** It is left out until you press something; if your controller really disconnects later, the message comes as always.
- **Your controller works right away**: the first stick or trigger you move after loading counts. Without this the game waits for a button first, because nobody has pressed one on the account screen.
- **Prevents “Failed to load”** after a long wait on the account screen, and a rare crash a few seconds after “Play”.

Missions, cutscenes, the story, your saves and respawning are not touched. No game file is changed.

## Install

1. **Close the game.**
2. **[Download the latest release](https://github.com/Zlizz3R/faster-startup/releases/latest)** (`Faster-Startup-1.2.3.zip`) and unpack it.
3. **Copy the folders `plugins`, `mods` and `bin` into the folder of your launcher.** Windows adds the files to the folders you already have. The files find out by themselves which launcher they are in; the ones that are not for yours do nothing.
   - **Tequila:** the folder with `tequila.exe` in it. With ViceLauncher that is `ports\recompdev-tequila\app` inside ViceLauncher's folder.
   - **Darner:** the folder with `darner.exe` in it, beside `game_scarlett_master.exe`. VISE belongs there too.
   - **VODKA:** press <kbd>Win</kbd>+<kbd>R</kbd>, type `%LOCALAPPDATA%\VODKA` and press Enter. It is the folder with `vodka.exe` in it.
   - **vodka-continued:** the folder with `vodka-continued.exe` in it.
   - **larp-more-better:** the folder with `larp-launcher.exe` in it.
   - **Suspect Classic:** the folder with `suspect-classic.exe` in it.
   - **VIctory Bogdy:** the folder with `victory-amd.exe` in it.

   With ViceLauncher they are all in the folder `ports` inside ViceLauncher's folder.
4. **Start the game as always.** That's it, there is nothing to set up.

**With 6Mods** (gta6-mods.fr) you don't have to copy anything, but look at its *Game folders* once: the "mods" folder must be the folder `mods` *inside* your launcher's folder, not the launcher's folder itself. If it is wrong, the game still starts, but you save less time, and `vise.log` says so.

**Coming from 1.2.0 on Tequila?** Delete `winmm.dll` beside `tequila.exe`. It is no longer part of the mod and no longer needed, because `mods\xinput1_1.dll` does its work now. I took it out because Windows Defender reports it as a trojan (Posilod.CA!cl). I checked it and found nothing that does not belong there, so I think it is a false alarm, but I left it out to be safe.

You need **GTA VI 1.0.2.1**, **VISE** (tested with 0.9.0 to 1.2.0) and one of the seven launchers. On any other version of the game its main part switches itself off. On another launcher it may work as well: only a few small parts ask for a name, and under a made-up name it was just as fast.

**Does it work?** The account screen flashes by without a click. In `vise.log` (beside `tequila.exe` or `vodka.exe`, on larp-more-better in `bin`) there are lines that begin with `[faster-startup]`.

**Remove it:** delete `faster-startup.asi` and `faster-startup.ini` in `plugins` and in `bin\plugins`, and `faster-startup-early.dll` and `xinput1_1.dll` in `mods`.

**Why is a file called `xinput1_1.dll`?** Most launchers load a file with the name of a system file before all other mods, and only then is it early enough. It has nothing to do with controllers.

## Measured

Same PC (Ryzen 9 9950X3D, RTX 5090), same save, 3 starts each, in a 1920×1080 window with no other mods and the launchers' own settings. “Intro skipped” is without the mod, but with the film with the logos left out, as the launchers' own “skip intro” does it. The clock starts with “Play” and stops when you can move. The account screen was passed automatically in both cases, so without the mod your clicking time comes on top.

| you can play after | without | without, intro skipped | with Faster Startup | less than with the intro skipped |
|---|---|---|---|---|
| VIctory Bogdy 3.4.1 | 40.1 s | 25.5 s | **10.3 s** | 60 % |
| vodka-continued 1.1.3 | 46.2 s | 31.6 s | **10.4 s** | 67 % |
| VODKA 0.9.2 | 47.1 s | 31.4 s | **10.5 s** | 67 % |
| Darner v2026.12.28.01 | 40.6 s | 26.7 s | **10.5 s** | 61 % |
| Tequila 0.8.2 | 41.7 s | 27.0 s | **11.1 s** | 59 % |
| Suspect Classic 3.1.1 | 43.2 s | 28.0 s | **12.6 s** | 55 % |
| larp-more-better 0.9.1 | 48.3 s | 34.0 s | **13.9 s** | 59 % |

With many other mods it takes longer: on Tequila with about 30 mods, and with the film with the logos switched off already, it went from 35 s to **16 s** (54 % less).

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

You don't have to change anything. Almost every part has its own switch in `plugins\faster-startup.ini`, on larp-more-better `bin\plugins\faster-startup.ini` (1 = on, 0 = off), for example `skip_camera_flight=0` if you like the flight.

## If something is odd

- **Nothing is faster:** look into `vise.log` for `[faster-startup]` (it is beside `tequila.exe` or `vodka.exe`, on larp-more-better in `bin`). If there is nothing, the files are in the wrong folder or VISE is missing. After a game update the mod waits for a new version.
- **“Failed to load” at the first start after a driver or launcher update:** the launcher then prepares its shaders anew, on VODKA for almost a minute, on larp-more-better much longer, and the game does not wait that long. It is the same without the mod, and your save is fine: choose *Load Game*. From the next start on it is fast again.
- **The mod presses F24** twice at the start, a key no keyboard has, so that the game knows a device is there. If one of your programs uses F24, set `send_f24=0`.
- **Memory:** for the first seconds the mod uses about 390 MB more, and gives it back about 20 seconds after you are in.
- **Anything else:** [open an issue](https://github.com/Zlizz3R/faster-startup/issues) and attach `vise.log` (it can contain your Windows user name).

## Source

Everything is in [`source`](source), with a script to build it yourself. The build is reproducible: with the same compiler you get exactly the `faster-startup.asi` from the release. `mods\xinput1_1.dll` and `mods\faster-startup-early.dll` are the same file, the `faster-startup-early.dll` the script builds; the first one loaded does the work. The script also builds the `winmm.dll` that was in 1.2.0.

Free and open source under the [MIT license](LICENSE): use it, change it, build it into anything you like.
Built with the SDK of VISE by letilav0 ([MIT](THIRD-PARTY.md)).
Not affiliated with Rockstar Games, any of the launchers, VISE or NVIDIA.
