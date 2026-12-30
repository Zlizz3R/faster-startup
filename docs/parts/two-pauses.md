# Two pauses

[All parts](README.md)

| | |
|---|---|
| **Saves** | **3.3 s**, measured on vodka-continued (10.5 s with everything on, 13.8 s without this part, 3 starts each) |
| **Good for** | every port, together with the camera flight |
| **Switch** in `faster-startup.ini` | `skip_waits` |
| **Source** | [`two-pauses.h`](../../source/parts/two-pauses.h) |

**What you see:** Everything has loaded, and the loading picture stays for another four seconds.

**Why:** Once the surroundings are there, the game waits two seconds for the flight and then two more for you. Both only look at a clock.

**What this part does:** As soon as the surroundings are there, that clock is put forward by a little more than two seconds, twice. The loading itself is never cut short.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x9DD7D40` | the surroundings being loaded: bit 0 at `+0xD` says busy |
| `+0xA943768` | the clock the scripts wait by, in milliseconds; the second number after it is the frame before, move both |

## In your own port

Wait until the loading was busy and has been done for four frames, then add 2100 to both numbers. At most twice per loading.

## Watch out

On a slow disk the game gives up waiting for the surroundings by itself after a while, also without this part. What is not there then comes later.
