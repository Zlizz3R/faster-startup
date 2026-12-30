# Shader file from memory

[All parts](README.md)

| | |
|---|---|
| **Saves** | **5.1 s**, measured on vodka-continued (10.5 s with everything on, 15.5 s without this part, 3 starts each) |
| **Good for** | every port |
| **Switch** in `faster-startup.ini` | `shaders_from_memory` |
| **Source** | [`shaders-from-memory.h`](../../source/parts/shaders-from-memory.h) |

**What you see:** The loading picture, longer than needed.

**Why:** The game reads `shaders.rpf` in 105,000 pieces of about 5 KB, one after the other, and waits for the disk every time.

**What this part does:** The file is brought into memory in one go (about 390 MB), and those pieces come from there. After the start the memory is given back. Every other file, and this one later on, is read as always.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x6793970` | the game's way to `ReadFile` |
| `+0xF4368A` | where it goes that way |

## In your own port

If your port has a file layer of its own, do it there: map the file once and answer reads from the map until the player is in the world.

## Watch out

The handle must be known again for certain, because Windows gives the numbers of closed handles out again.
