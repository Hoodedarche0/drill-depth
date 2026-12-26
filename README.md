# Drill Depth

Shows how deep the hole is while you drill in [Dirt Town](https://store.steampowered.com/app/5275590/Dirt_Town/): `drilling 0.84 m`, counting up to `drilling 1.50 m`. The game used to show this, until the December 10 2026 update.

> **Early test build.** The mod passes automated checks against the real game file. It has not been confirmed in a running game yet.

| | |
| --- | --- |
| Game build | `8bc760ee0dcf` (public, December 20 2026, Steam 27535554) |
| Windows | 10 or 11, 64-bit |
| Needs | Mod Loader 0.7.0 or newer |
| Who installs it | Only the people who want to see it. It works in co-op, and nobody else needs it |

## Install

1. Install Mod Loader 0.7.0 or newer with `ModLoaderSetup.exe`.
2. Unzip `drill-depth.zip` into the game's `mods` folder. You should end up with `mods\drill-depth\drill-depth.dll`.
3. Start the game. `mods\mod-loader.log` should say `drill-depth 0.1.0: active`.

The depth shows where the game puts its other hints for the tool in your hand. The old black DRILL panel at the bottom left is not brought back.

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

The result is `dist\drill-depth.zip`. To check it against your own copy of the game on Linux or WSL, run `tests/run.sh /path/to/dirttown.exe`. How it works is in [docs/HOW_IT_WORKS.md](docs/HOW_IT_WORKS.md). The `sdk` folder is a copy of the one in Mod Loader.

## Licence

[MIT](LICENSE). Unofficial, and not connected to Skyturns. No game files or code from other mods are included, and none should be committed here.
