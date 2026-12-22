# AETHER

external cheat for rust · build 4.2.0 · x64

external cheat: separate process, reads game memory through a driver, draws its own overlay over the game. sources included, can't promise it compiles.

## features

- esp — players, crates, airdrops, resources, distance
- aimbot — fov 4.5, smooth 5, random bone, head magnet
- no recoil — zero recoil
- no sway — removes aim sway
- spider — walk on walls
- instant craft — instant crafting
- fast loot — faster looting
- auto discharge — on shot

## launch

1. drop `bin/x64` into the rust folder
2. launch rust, wait until you spawn in
3. run `AetherCore.dll` with an injector, or use proxy `version.dll` + `winmm.dll`
4. ins — menu, f1 — esp, f2 — aim

## structure

```
src/main.c            entry, init
src/features/esp.c    entity drawing
src/features/aim.c    aiming, recoil
src/features/world.c  craft, loot, spider
src/mem/mem.c         memory reading, driver
src/ui/overlay.c      overlay window
src/ui/menu.c         menu
src/offsets.h         offsets
bin/x64               build, proxy dlls
cfg/default.cfg       config
```

## offsets (build 1287.2)

| what | address |
| --- | --- |
| entity list | 0x2D8C450 |
| local player | 0x2C7F1E0 |
| camera | 0x2D9A4B8 |
| world time | 0x2CB2040 |
| crates | 0x2D8D448 |

offsets shift after a wipe, updates in the tg channel.

## hotkeys

| key | action |
| --- | --- |
| ins | menu |
| f1 | esp |
| f2 | aimbot |
| f3 | spider |
| f4 | reload config |
| end | close |

## faq

**process not found** — fully launch rust and restart aether as admin.

**esp works, aim doesn't** — press f2 and check fov in the menu, default is 4.5.

**lags** — disable crate and loot esp in the menu, there are many of them.

**nothing works after a patch** — offsets are outdated, wait for an update or edit them manually.

## changelog

**4.2.0** — spider, fast loot fix, recoil fixed
**4.1.2** — crate crashes, menu rework
**4.1.0** — external rewritten, new driver

## disclaimer

test code, partially stubs. for show. bans possible, use at your own risk.
