# Film with the logos

[All parts](README.md)

| | |
|---|---|
| **Saves** | **14.6 s**, measured on vodka-continued (10.5 s with everything on, 25.1 s without this part, 3 starts each) |
| **Good for** | every port that still shows it |
| **Switch** in `faster-startup.ini` | `skip_intro_film` |
| **Source** | [`logo-film.h`](../../source/parts/logo-film.h) |

**What you see:** The film with the logos, about 15 seconds.

**Why:** The game has a command of its own for leaving it out, `-skipToIIS`.

**What this part does:** Where the launcher does not give that command, the mark it leaves in the game is set.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x74FC238` | the mark: 1 leaves the film out |
| `+0x221627C` | where the command sets it |

## In your own port

Simply start the game with `-skipToIIS`. Most launchers have a switch for it.

## Watch out

Nothing known.
