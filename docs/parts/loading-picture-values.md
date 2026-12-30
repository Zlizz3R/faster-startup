# A rare crash while loading

[All parts](README.md)

| | |
|---|---|
| **Saves** | no time, but a crash |
| **Good for** | every port that starts quickly |
| **Switch** in `faster-startup.ini` | none, it is always on |
| **Source** | [`loading-picture-values.h`](../../source/parts/loading-picture-values.h) |

**What you see:** Very rarely the game stops a few seconds after “Play”.

**Why:** The loading picture is drawn by a thread of its own. Once in a while it wants to hand over some values before the game has made the memory for them, and the game stops itself. The quicker the start, the likelier.

**What this part does:** As long as there is no such memory, nothing is handed over.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x4E310F0` | hands the changed values to the graphics card |
| `+0x77AE264` | how much memory there is for them, 0 until it is made |

## In your own port

As here: return at once while that number is 0.

## Watch out

It saves no time. Without it, 2 of 33 starts stopped; with it, none of 143.
