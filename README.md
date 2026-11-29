# StarFall One

An endless space shooter written in C++ and compiled to WebAssembly, so it runs in the browser on a phone or a PC.

## ▶ Play

**https://aqua005.github.io/StarFall-One/**

On a phone, you can add it to your home screen to play full screen like an app:
- **iPhone:** open the link in Safari → Share → **Add to Home Screen**
- **Android:** open the link in Chrome → ⋮ → **Add to Home screen**

You can also download this repository and open `StarFall.html` in any browser.

## How to play

Your ship flies upward and **shoots by itself**. You steer it left and right, dodge enemy fire and survive as long as you can.

| | Keyboard | Phone |
|---|---|---|
| Move | `A` `D` or `←` `→` | Touch and slide: the ship follows your finger |
| Skill | `Q` | Round Skill button |
| Burst | `E` | Round Burst button |
| Pause | `Esc` | Pause button |

- **Skill:** each ship's special move. It recharges over time.
- **Burst:** charges as you destroy enemies, then unleashes the ship's strongest power.
- **Gates:** two power-ups float down. Fly through the one you want.
- **Bosses:** appear at the end of each sector and drop **ore**, and sometimes a **Star**.
- **Hangar:** spend ore to upgrade each ship's Hull, Weapons, Skill and Burst, and change its skin.
- **Wish:** spend Stars to win new ships and skins.

There are 8 ships, each with its own weapon, passive, Skill and Burst, and 15 enemy types and 5 bosses to face.

## Code

All game logic is in C++ under `game/`. The data structures are written by hand in `game/ds/`:

| File | Structure | Used for |
|---|---|---|
| `ds/linked_list.h` | Linked lists | Enemies and bullets on screen |
| `ds/queue.h` | Queue | The level plan (waves, gates, boss) |
| `ds/stack.h` | Stack | Menu navigation |
| `ds/sort_shuffle.h` | Fisher-Yates shuffle, insertion sort | Random power-ups and rewards, top-5 scores |

`game/shell.html` is the web page that draws the menus and sends button presses to the C++ code.

## Build

Needs [Emscripten](https://emscripten.org) installed in `~/emsdk`.

```bash
./build.sh
```

This compiles the C++ code into `StarFall.html`.
