<img src="assets/logo.png" width="128" alt="Drill Depth logo: a drill boring into the ground beside a depth scale">

# Drill Depth

Shows how deep the hole is while you drill in [Dirt Town](https://store.steampowered.com/app/5275590/Dirt_Town/): `drilling 0.84 m`, counting up to `drilling 1.50 m`. The game used to show this, until the December 10 2026 update.

> **Works in the game.** Confirmed on December 25 2026, on the game build below.

| | |
| --- | --- |
| Game build | `8bc760ee0dcf` (public, December 20 2026) and `d92831bb5c11` (staging5, December 26 2026) |
| Windows | 10 or 11, 64-bit |
| Needs | [Backhoe](https://github.com/Hoodedarche0/Backhoe), a free mod manager |
| Who installs it | Only the people who want to see it. It works in co-op, and nobody else needs it |

## Install

1. Install [Backhoe](https://github.com/Hoodedarche0/Backhoe/releases/latest) 0.10 or newer.
2. Download [`drill-depth.zip`](https://github.com/Hoodedarche0/drill-depth/releases/latest). Do not unzip it.
3. Close the game, open Backhoe, and drop the zip on the window.

By hand instead: unzip it into the game's `mods` folder, so you get `mods\drill-depth\drill-depth.dll`.

The depth shows at the bottom of the screen, just above the tool belt, where the game puts its other hints for the tool in your hand. The old black DRILL panel at the bottom left is not brought back.

**Remove it:** delete the `mods\drill-depth` folder.

## Good to know

- It only reads two numbers and fills in a text. It does not change drilling, saves or anything other players see.
- If another mod changes the depth limit, the number follows it.
- A game update turns it off until the mod is updated. The game then runs normally.

## Build

```
winget install LLVM.LLVM
python build.py
```

The result is `dist\drill-depth.zip`. To check it against your own copy of the game on Linux or WSL, run `tests/run.sh /path/to/dirttown.exe`. How it works is in [docs/HOW_IT_WORKS.md](docs/HOW_IT_WORKS.md). The `sdk` folder is a copy of the one in Backhoe.

## Licence

[MIT](LICENSE). Unofficial, and not connected to Skyturns. No game files or code from other mods are included, and none should be committed here.
