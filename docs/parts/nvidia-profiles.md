# NVIDIA's profiles read once

[All parts](README.md)

| | |
|---|---|
| **Saves** | **2.3 s**, measured on vodka-continued (10.5 s with everything on, 12.8 s without this part, 3 starts each) |
| **Good for** | ports that load DLSS or Streamline |
| **Switch** in `faster-startup.ini` | `nvidia_profiles_once` |
| **Source** | [`nvidia-profiles.h`](../../source/parts/nvidia-profiles.h) |

**What you see:** Nothing yet, or a black window: this happens before the first picture.

**Why:** While DLSS, frame generation and Reflex are set up, NVIDIA's files read the driver's whole profile database 21 times, thousands of games each time, to look up a few settings.

**What this part does:** It is read once and shared. Every file still asks the driver itself and gets the driver's answers. After the start everybody opens it for himself again.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `nvapi_QueryInterface` | in `nvapi64.dll`; the three functions are create (`0x0694D52E`), load (`0x375DBD6B`) and destroy (`0xDAD9CFF8`) of a settings session |

## In your own port

Open one session early and hand it to all that ask, until the player is in the world. It has to be in place before Streamline is loaded.

## Watch out

Share only with files that read: `sl.*`, `_nvngx`, `nvngx_*` and `*.bin`. Whoever writes needs a session of his own.
