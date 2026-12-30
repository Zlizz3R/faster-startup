# Changelog

## 1.2.5

- Fixed: very rarely the game froze right at the start, before there was anything to see, and had to be ended in the Task Manager. All versions so far can do that. It takes an unlucky moment while VISE puts in its hooks; I saw it once, in the second start with only six cores. Now it cannot happen that way any more: I made that moment on purpose, 1.2.4 froze every time and this version never. If a start of yours ever got stuck like that, please update.
- If a launcher leaves out the camera flight by itself, this mod still leaves out the two pauses behind it.
- A little more careful: three more places in the game are checked before they are used, like all the others.
- It is as fast as 1.2.4. New on the page: how it does on a slower PC.

## 1.2.4

- Tested with Tequila 1.0.0, the Classic engine and, new, the Native engine too. Native has a faster startup of its own, made after this mod, but it does not leave out the camera flight yet: with it you play after 30 seconds, with this mod after 15. The two get along, Tequila's stays out by itself when this mod is there.
- New switch in faster-startup.ini, off: step_aside=1 turns this mod off by itself wherever the launcher's own faster startup is on.
- A little more careful: it now checks the two places for the camera flight before it touches them, like all others, and leaves the pauses alone if another scene begins behind the loading picture. I got both ideas from the projects that built on this mod, Tequila by recompdev and Quick Entry by JiggsNephron. Thank you!
- It is not faster than 1.2.3. If you have that one and all is well, you do not need to update.

## 1.2.3

- New: Suspect Classic, VIctory Bogdy and vodka-continued. With them the mod is tested on all seven big launchers, the current versions of VODKA (0.9.2) and larp-more-better (0.9.1) included, and each of them starts more than three times faster.
- larp-more-better starts much faster again: about 14 seconds instead of 48 (tested with 0.9.1). While it starts, it asks Windows twice about each of the game's 24,000 pages of code, one by one, which takes 6 seconds. Now Windows is asked once for a whole stretch.
- Darner: the first stick or trigger you move after loading counts now, too, no button needed first. It works on all seven launchers.
- Safer, after a close look at the source: a very rare freeze while other mods put in their hooks (all versions so far had it), a handle lost with every look through the threads, and a start that never counted as over if shaders.rpf could not be kept in memory.
- Kinder to smaller PCs: VODKA and its relatives keep their shaders in memory (340 MB) only from 24 GB of memory on, and a start may take up to 90 seconds before the early part stops helping (it was 25).
- A worn stick or trigger that never quite returns to the middle no longer counts as the first movement.
- If the early part lies in the wrong folder, vise.log says so. This can happen with 6Mods: its "mods" folder must be the folder "mods" inside your launcher's folder, not the launcher's folder itself.
- Darner: counted from the click on "Play" it is about 10 seconds instead of 41, not 9 instead of 39 as I wrote for 1.2.2. Its inner program begins a little later, and my clock began with that.

## 1.2.2

- New: Darner (native PC version). You play after about 9 seconds instead of 39 (tested with v2026.12.28.01 and VISE 1.2.0). The first button you press starts your controller there.
- The film with the logos is left out where the launcher does not do that already. On Darner that alone saves 15 seconds.
- Tequila starts fast again: you play after about 16 seconds instead of 35 (tested with Tequila 0.8.2 and about 30 mods; 1.2.1 took about 24). It no longer needs winmm.dll for that. If you still have the winmm.dll of 1.2.0 beside tequila.exe, delete it.
- Tequila: the first stick or trigger you move after loading counts, so you can walk right away. Before, a controller did nothing until you had pressed a button. This is made for the other launchers too, but tested on Tequila only.
- The mod no longer asks for the name of the launcher, so it may work on others as well. VODKA and larp-more-better have not been tested with this version yet; if something is worse there, please go back to 1.2.1 and open an issue.

## 1.2.1

- One download for all launchers again: copy the folders "plugins", "mods" and "bin" into your launcher's folder. The files find out by themselves which launcher they are in.
- Tequila: "Controller disconnected" no longer comes up right after loading. It is left out until you press something; if your controller really disconnects later, the message comes as always.
- Tequila: winmm.dll is no longer part of the mod. Windows Defender reports it as a trojan (Posilod.CA!cl). I checked it and found nothing that does not belong there, so I think it is a false alarm, but I left it out to be safe. If you had 1.2.0, delete winmm.dll beside tequila.exe. Without it the start takes about 21 seconds instead of 12 (30 without the mod).
- VODKA and larp-more-better: nothing new, you do not need to update.

## 1.2.0

- Works on Tequila, the version ViceLauncher starts. You play after about 12 seconds instead of 30 (tested with Tequila 0.7.2).
- Tequila: the "Controller disconnected" message no longer stops the start. Until the world is loaded it is skipped, after that it works as always.
- The download now has one folder for each launcher. Copy what is inside the folder of yours.
- Nothing new for VODKA and larp-more-better: if you have 1.1.0 there, you do not need to update.

## 1.1.0

- One download for VODKA and larp-more-better: copy the folders into your launcher's folder, each file only works where it belongs.
- larp-more-better starts in about 12 seconds instead of 27 (tested with 0.8.1).
- On VODKA it is as fast as 1.0.1.

## 1.0.1

- Free and open source: Faster Startup is now under the MIT license.
- The mod itself works exactly as before. If you have 1.0.0, you do not need to update.

## 1.0.0

First public version. For GTA VI 1.0.2.1, tested with VODKA 0.9.1 and VISE 0.9.0.
