# Cores for the game

[All parts](README.md)

| | |
|---|---|
| **Saves** | too little to measure here, measured on vodka-continued (10.5 s with everything on, 10.7 s without this part, 3 starts each) |
| **Good for** | ports that make pipelines on every core |
| **Switch** in `faster-startup.ini` | `cores_for_the_game` |
| **Source** | [`cores-for-the-game.h`](../../source/parts/cores-for-the-game.h) |

**What you see:** The loading picture, a little longer than needed.

**Why:** While 24 threads make pipelines on every core there is, the game itself has to share.

**What this part does:** Four cores are kept free of them until the start is over. Only with 12 cores or more.

## In your own port

Give your pipeline threads all cores but four while the game loads.

## Watch out

On a processor with few cores it would make the pipelines slower, so leave it out there.
