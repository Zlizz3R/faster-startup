**GTA VI starts more than three times faster, on all seven big launchers: you play after 10 to 14 seconds instead of 40 to 48.** With the launcher's own "skip intro" switched on it would be 26 to 34. One download for all of them.

**New in 1.2.3**
- New: Suspect Classic, VIctory Bogdy and vodka-continued. With them the mod is tested on all seven big launchers, the current versions of VODKA (0.9.2) and larp-more-better (0.9.1) included, and each of them starts more than three times faster.
- larp-more-better starts much faster again: about 14 seconds instead of 48 (tested with 0.9.1). While it starts, it asks Windows twice about each of the game's 24,000 pages of code, one by one, which takes 6 seconds. Now Windows is asked once for a whole stretch.
- Darner: the first stick or trigger you move after loading counts now, too, no button needed first. It works on all seven launchers.
- Safer, after a close look at the source: a very rare freeze while other mods put in their hooks (all versions so far had it), a handle lost with every look through the threads, and a start that never counted as over if shaders.rpf could not be kept in memory.
- Kinder to smaller PCs: VODKA and its relatives keep their shaders in memory (340 MB) only from 24 GB of memory on, and a start may take up to 90 seconds before the early part stops helping (it was 25).
- A worn stick or trigger that never quite returns to the middle no longer counts as the first movement.
- If the early part lies in the wrong folder, vise.log says so. This can happen with 6Mods: its "mods" folder must be the folder "mods" inside your launcher's folder, not the launcher's folder itself.
- Darner: counted from the click on "Play" it is about 10 seconds instead of 41, not 9 instead of 39 as I wrote for 1.2.2. Its inner program begins a little later, and my clock began with that.

**Install:** close the game, unpack `Faster-Startup-1.2.3.zip`, copy the folders `plugins`, `mods` and `bin` into the folder of your launcher, start the game as always.

For GTA VI 1.0.2.1 with VISE. Tested with Tequila 0.8.2, VODKA 0.9.2, vodka-continued 1.1.3, larp-more-better 0.9.1, Darner v2026.12.28.01, Suspect Classic 3.1.1 and VIctory Bogdy 3.4.1. More in the [README](https://github.com/Zlizz3R/faster-startup#readme)
