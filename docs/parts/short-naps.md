# Shorter naps

[All parts](README.md)

| | |
|---|---|
| **Saves** | **0.8 s**, measured on vodka-continued (10.5 s with everything on, 11.2 s without this part, 3 starts each) |
| **Good for** | every port |
| **Switch** in `faster-startup.ini` | `short_naps` |
| **Source** | [`short-naps.h`](../../source/parts/short-naps.h) |

**What you see:** The loading picture, longer than needed.

**Why:** While it loads, the main thread checks about 1,400 times whether some small file is ready, and sleeps for a millisecond before each look. On Windows that is one and a half.

**What this part does:** At eight places that only wait for files, the nap is 25 microseconds long.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x6793B98` | the game's way to `Sleep` |
| `+0x92ECA0` | where it goes that way |
| `0x1E1011F 0x1E1018F 0x1E101D7 0x1E10287 0x1C82BA3 0x1C82C00 0x1DEF27D 0x5761A6B` | the places right behind the calls that may be shorter |

## In your own port

Look at the return address of `Sleep` and answer only these eight.

## Watch out

Leave `23CA9F9 23CEF51 23CF729 21B70A5 21B7220 21B7606` alone: they send drawing work each time round, and thousands of rounds use up its memory. The game stops then.
