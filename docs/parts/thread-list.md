# List of threads

[All parts](README.md)

| | |
|---|---|
| **Saves** | **4.0 s**, measured on vodka-continued (10.5 s with everything on, 14.5 s without this part, 3 starts each) |
| **Good for** | VISE only: ports can leave it out |
| **Switch** in `faster-startup.ini` | `fast_thread_list` |
| **Source** | [`thread-list.h`](../../source/parts/thread-list.h) |

**What you see:** Nothing yet: this happens before the first picture.

**Why:** To put in a hook, VISE looks through the threads of every program on the PC, about 80 times, only to find the ones of the game.

**What this part does:** Windows can list those directly (`NtGetNextThread`).

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `CreateToolhelp32Snapshot`, `Thread32First`, `Thread32Next` | in `kernel32.dll` |

## In your own port

Not needed without VISE.

## Watch out

VISE has stopped all other threads at that moment, so nothing here may ask for memory. Up to 1.2.4 it could, and very rarely the game froze.
