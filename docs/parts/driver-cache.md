# Driver's shader cache on the side

[All parts](README.md)

| | |
|---|---|
| **Saves** | too little to measure here, measured on vodka-continued (10.5 s with everything on, 10.6 s without this part, 3 starts each) |
| **Good for** | VODKA and its relatives |
| **Switch** in `faster-startup.ini` | `driver_cache_on_the_side` |
| **Source** | [`driver-cache.h`](../../source/parts/driver-cache.h) |

**What you see:** Nothing yet: this happens before the first picture.

**Why:** The port has NVIDIA's driver open its shader cache first and waits for it.

**What this part does:** That wait is switched off (`LARP_DRIVER_CACHE_WARM=0`), and a thread of its own has the cache opened while the world is loading, by making one tiny shader the driver cannot know yet.

## In your own port

Start the same thing on a thread and do not wait for it.

## Watch out

The thread needs the graphics device the game has already.
