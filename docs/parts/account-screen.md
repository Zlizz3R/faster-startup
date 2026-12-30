# Account screen

[All parts](README.md)

| | |
|---|---|
| **Saves** | the time you take to press the button, and about 2 s of waiting before it |
| **Good for** | every port |
| **Switch** in `faster-startup.ini` | `skip_account_screen`, `send_f24`, `skip_controller_message`, `first_stick_counts` |
| **Source** | [`account-screen.h`](../../source/parts/account-screen.h) |

**What you see:** The game shows your account and waits until you press a button.

**Why:** It waits for that button, and before it for some device to say a word. If nobody has touched anything, it even stops later with “Controller disconnected”.

**What this part does:** As soon as the player is signed in, the screen gets the signal the button would give, once per start. The wait for a device is answered at once. The message about the controller is left out until you have pressed something; after that it is a real one. And the first stick or trigger you move makes the controller yours, as a button would.

## Where

Addresses are for GTA VI 1.0.2.1.

| Place | What it is |
|---|---|
| `+0x27ED280` | the account screen, called every frame |
| `+0x27ED730` | the player who is signed in, or 0 |
| `+0x41E8C0` | has the player's device said a word? |
| `+0x2642FEA` | where “Controller disconnected” asks that |
| `+0x2234800` | is there a message that stops everything? |
| `+0x6AEBBE` | where the game looks for the player's controller |

## In your own port

A port knows its own input and can do this more simply: say that a device is there, and press the button for the player once.

## Watch out

Only once per start: whoever comes back to that screen later wants to choose another account.
