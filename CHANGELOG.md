# Changelog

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
