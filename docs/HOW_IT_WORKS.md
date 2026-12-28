# How Drill Depth works

Addresses are offsets from the start of `dirttown.exe`, build `8bc760ee0dcf`. "Site" is the game's object for the world you are in.

| What | Where |
| --- | --- |
| Function that makes the drill's caption | `0xd36710`, returns a `std::string` |
| The one call to it | `0x128b5e8` |
| Tool in hand, 4 is the drill | site `+0xa88`, 32-bit |
| Drill phase: 0 carried, 1 lifting, 2 stood, 3 drilling, 4 lowering, 5 stowing | site `+0x1b50`, 8-bit |
| Progress, 0 to 1 | site `+0xb60`, float |
| Deepest hole, 1.5 m | site `+0x116e0`, float |

The game's function returns an empty caption in phases 1 to 3. The mod takes over the call, runs the game's function, and if the caption is empty in phase 2 or 3 it writes progress times deepest hole. The game multiplies the same two numbers to place the drill steel (`0xda291b`).

"drilling 1.50 m" is 15 characters, the most a `std::string` holds without allocating memory, so the mod never needs the game's allocator.

## After a game update

The game's own debug text is the way back in: find `drill phase %s t %.3f`. The code just above it loads the phase and the progress. The text `drill in hand` leads to the caption function.

## Build `d92831bb5c11` (staging5, December 26 2026)

The caption call is at `0x11610c5`. The drill's own state moved out of the site into a record, at site+`0xae0`: phase at +`0x20`, progress at +`0x2c4`. The tool is at site+`0x820`, and the greatest depth at site+`0xe0e8`.
