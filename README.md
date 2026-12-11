# 1945 — Arcade Shooter (C & raylib)

A school project paying tribute to classic vertical scrolling arcade shoot 'em ups in the style of 1945, developed entirely in C using the Raylib graphics library. The project combines fast-paced gameplay, based on object pooling and automated unit testing with Clove-Unit.

## User Guide

### Game Objective

Pilot your fighter through enemy airspace, shoot down waves of aircraft, dodge incoming fire and survive boss fights to reach the highest score possible before running out of lives.

### Controls

| Action | Key |
|---|---|
| Move | `W` `A` `S` `D` or Arrow keys |
| Fire | `Z` |
| Bomb | `B` |
| Pause| `P` |
| Quit Game | `ESC` |

### Core Mechanics

- **Lives and Health:** taking hits or colliding with an enemy reduces your health. When it runs out you lose a life and get a short invulnerability window (the plane flickers).
- **Scoring:** every destroyed enemy awards points, shown in the bottom HUD.
- **Incremental Difficulty:** as time passes, enemies get tougher and faster.
- **Boss Fights:** a boss appears every 2 difficulty levels. It cycles through different attack patterns, all designed to be dodgeable.
- **Power-ups:** destroyed enemies can drop an extra life, extra bullets or a bomb refill.
- **Scrolling Map:** an endless vertical sea with randomly placed islands.

## Developer Guidelines

### Architecture and Project Structure

`src/` mirrors the structure of `include/`: each header in `include/<module>/` has its implementation in `src/<module>/`.

```
1945/
├── include/
│   ├── collections/
│   ├── engine/       # Collisions, sounds, spriteRenderer, Utility, VFX
│   ├── entities/     # Player, Enemies, base_boss, EntityStats
│   ├── UI/           # Menus, buttons and in-game HUD
│   ├── Weapons/      # Bullet and Bomb pools
│   ├── Game.h        # Game state, init, restart and cleanup
│   ├── globals.h
│   ├── Map.h         # Scrolling background
│   └── Perks.h       # Power-ups
├── src/              # Same structure as include/
├── tests/            # Unit tests (Clove-Unit)
├── resources/        # Textures and audio
├── lib/              # raylib library and DLL
├── bin/              # Contains both the executable and resources 
└── CMakeLists.txt
```

### Conventions and Design Choices

- **Object Pooling:** bullets, bombs, enemies and perks are pre-allocated at startup, so no allocation happens during the game loop.
- **Naming:** functions use `snake_case` (`update_enemy`), variables and struct members use `camelCase` (`shotTimer`) and structs declaration use `PascalCase` (`PerkPool`).
- **Memory:** every `initialize_*` has a matching `free_*`. Each allocation has a single owner and is freed once; `free_*` functions zero the struct afterwards.
- **Pools:** pass pools by pointer, never by value, so counters stay in sync.
- **Timing:** `deltaTime` is passed as a parameter. `Timer` works as a countdown from `timerDuration` using `timerCheck`.
- **Update / Draw:** `update_*` changes state, `draw_*` only renders.

### Git Workflow

- `main` holds stable code only.
- `development` is the integration branch: work on feature branches and merge them into `development`.
- Run the test suite before merging into `main`.

## Build and Run (CMake)

### Prerequisites

- C compiler supported by CMake (C17)
- CMake 3.18 or higher
- raylib 6.2, already included in `include/` and `lib/`

> The raylib import library in `lib/` must match your compiler (MinGW or MSVC).

### Building the Game

From the project root:

```bash
# 1. Generate build files
cmake -B build

# 2. Build the game
cmake --build .\build\

# 3. Launch the game
./build/Debug/1945.exe
```

With multi-config generators such as Visual Studio the executable is in `build/Debug/`. `raylib.dll` and `resources/` are copied next to it automatically.

### Building and Running Unit Tests

The `run_tests` target compiles every engine module except `src/main.c`, together with the files in `tests/`:

```bash
# 1. Generate build files
cmake -B build-tests

# 2. Build the test suite
cmake --build build-tests --target run_tests

# 3. Run the tests
./build-tests/Debug/run_tests.exe
```

As above, with multi-config generators the executable is in `build/Debug/`.

## Testing

Unit tests use [Clove-Unit](https://github.com/fdefelici/clove-unit), a single-header C testing library included in the repository as `tests/clove-unit.h`.

- Test files live in `tests/` and are named `test_<module>.c` (for example `test_bullet.c`, `test_enemies.c`).
- Every game module has its own test file, from pools and collisions to UI screens.
- To add tests, create a new `tests/test_<module>.c`. CMake picks up `tests/*.c` at configure time, so re-run `cmake -B build` after adding a file.

## Special Thanks

- **raylib:** thanks to Ramon Santamaria and the raylib community for the simple and powerful framework this game runs on.
- **Clove-Unit:** thanks to fdefelici for the single-header C unit testing library used for the test suite.
