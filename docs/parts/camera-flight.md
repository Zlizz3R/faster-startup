# Camera flight

[All parts](README.md)

| | |
|---|---|
| **Saves** | **6.9 s** alone, **10.2 s** together with [the two pauses](two-pauses.md), which can only go when the flight is gone (vodka-continued: 10.5 s with both, 13.8 s with the flight left out alone, 20.7 s with neither, 3 starts each) |
| **Good for** | every port |
| **Switch** in `faster-startup.ini` | `skip_camera_flight` |
| **Source** | [`camera-flight.h`](../../source/parts/camera-flight.h) |

**What you see:** The save has loaded, and the camera flies over the place for eight seconds before you may move.

**Why:** It is a cutscene, and the game lets you go at its end.

**What this part does:** The scene is told that it lasts a thousandth of a second. It is over at once, and the game goes on exactly as it does at every scene's end. No step is passed over. Scenes of missions and of the story, and what comes after you died, keep their length.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x3C19177` | the game asks which scenes there are for coming back into the world: from here on it is choosing |
| `+0x4BF3167` | it makes one of them; the name is the second argument: note it |
| `+0x4F862D0` | is the loading picture up? Only then |
| `+0x51B4150` | gives the scene that plays; its name is at `+0x5C`, its length in seconds at `+0x480` |

## In your own port

Two calls to look at and one number to write. Look once per script update. Do not write 0: the game answers the question how far a scene is with 0 if it has no length. The mod itself hooks the beginnings of the two script commands instead (`+0x3C19150`, `+0x4BF3120`), which is the same thing for a mod.

## Watch out

Compare the bytes before you change anything.

## Measured without the rest of the mod

Built into Darner's Native engine by itself, with neither this mod's other parts nor VISE, on the same fast PC:

| Game on | with the flight | without | starts each |
|---|---|---|---|
| a fast SSD | 25.6 s | **19.0 s** | 3 |
| a slow SSD, imitated | 41.5 s | **34.3 s** | 3 |
| a hard drive, imitated | 132 and 154 s | 143 and 143 s | 2 |

The game also reads less, because the flight makes it load the place twice. On the hard drive it brought nothing: the game was so late there that nobody saw the flight anyway.

Also tried, and only the flight after loading was ever shortened: a save inside a building, a save at night, a second save loaded from the menu, a new game, a mission started again after failing, and coming back after a death.
