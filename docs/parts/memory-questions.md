# Memory questions remembered

[All parts](README.md)

| | |
|---|---|
| **Saves** | **5.3 s**, measured on larp-more-better (13.9 s with everything on, 19.2 s without this part, 3 starts each) |
| **Good for** | larp-more-better, and players with ExtendedShops |
| **Switch** in `faster-startup.ini` | `remember_memory_checks` |
| **Source** | [`memory-questions.h`](../../source/parts/memory-questions.h) |

**What you see:** Nothing yet: this happens before the first picture.

**Why:** larp-more-better asks Windows twice for each of the 24,000 pages of the game's code whether it can be written to, and Windows counts to the end of the stretch every time. ExtendedShops asks hundreds of thousands of times whether an address is good.

**What this part does:** Windows is asked once for a whole stretch, and the pages that follow in it get that answer, for a hundredth of a second at most and only until a protection is changed.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `VirtualQuery` | as `larp_runtime.dll` calls it, and `VirtualProtect` to notice every change |

## In your own port

`VirtualQuery` says how long the stretch is: go on behind its end instead of at the next page.

## Watch out

Nothing known.
