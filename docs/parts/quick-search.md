# Quicker search

[All parts](README.md)

| | |
|---|---|
| **Saves** | too little to measure here, measured on vodka-continued (10.5 s with everything on, 10.5 s without this part, 3 starts each) |
| **Good for** | every port |
| **Switch** in `faster-startup.ini` | `quick_search` |
| **Source** | [`quick-search.h`](../../source/parts/quick-search.h) |

**What you see:** The loading picture, a little longer than needed.

**Why:** For its list of about 20,000 default settings the game looks through the whole list from the end for each new entry.

**What this part does:** Eight entries are compared in one go (AVX2). The answer is the same.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x55B8B50` | goes through a list from its end until a function says stop |
| `+0x2EBF810` | the function “is it the one of this name?”: only for that one |

## In your own port

As here. With `verify=1` the mod compares every answer with the game's own.

## Watch out

Needs a processor with AVX2, which the game needs anyway.
