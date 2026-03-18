# DuckDuckGame

A Flappy Bird clone and, more importantly, a 2D game engine built from scratch in C++ with SDL2.

## Overview

Built as a school project over two months. After an initial version in C, the project was fully rewritten in C++ to properly support object-oriented design.

The engine follows a Unity-inspired **Entity Component System** architecture, with a strict separation between engine code (`Engine/`) and game code (`Game/`).

## Architecture

- **ECS**: entities composed of components (`TransformComponent`, `PhysicsComponent`, `ImageVisualComponent`, `TextVisualComponent`, `ButtonVisualComponent`)
- **SceneManager**: handles transitions between scenes (menu, normal mode, hardcore mode)
- **Physics**: velocity, colliders, framerate-independent via delta time
- **ScoreManager**: persistent score storage on disk

## Versions

### C++ (current)

Standard Flappy Bird rules. Two difficulty modes: normal and hardcore (speed increases over time). Animated scene transitions, persistent high score.

### Legacy C

Custom physics: pipes bounce the player instead of killing them. Speed increases on each jump. Parallax scrolling. Level ends at a finish flag.

## Build

Requires **SDL2 >= 2.0.22**, SDL2_image, and SDL2_ttf (C++ version).
The legacy C version (`Legacy/`) only requires SDL2 >= 2.0.22 and SDL2_image.

**Debian/Ubuntu:**
```sh
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

**Arch:**
```sh
sudo pacman -S sdl2 sdl2_image sdl2_ttf
```

```sh
cd DuckDuckGame/
make
./exe
```
