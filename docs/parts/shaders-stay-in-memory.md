# Shaders stay in memory

[All parts](README.md)

| | |
|---|---|
| **Saves** | too little to measure here, measured on vodka-continued (10.5 s with everything on, 10.2 s without this part, 3 starts each) |
| **Good for** | VODKA and its relatives |
| **Switch** in `faster-startup.ini` | `keep_shaders_in_memory` |
| **Source** | [`faster-startup-early.cpp`](../../source/faster-startup-early.cpp) |

**What you see:** The loading picture, longer than needed.

**Why:** Once the pipelines are made, the port reads almost 10,000 shader files once more to be sure that it may let them go and win back 340 MB.

**What this part does:** With 24 GB of memory or more that is switched off (`LARP_SHED_DXIL=0`).

## In your own port

Do it later, when the player is in the world, or not at all where there is plenty of memory.

## Watch out

It costs 340 MB for as long as the game runs.
