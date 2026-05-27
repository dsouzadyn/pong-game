# Modern Pong

A Pong game built with C++23, raylib, and an Entity-Component-System architecture.

## Features

- Local 2-player gameplay (W/S and Arrow Up/Down)
- ECS design with type-safe component pools using C++23 `std::expected`
- Sprite-based rendering with texture caching
- Game states: title screen, gameplay, pause, and game over
- First to 5 points wins

## Controls

| Action       | Player 1 | Player 2    |
| ------------ | --------- | ----------- |
| Move Up      | W         | Arrow Up    |
| Move Down    | S         | Arrow Down  |
| Start Game   | Enter     | Enter       |
| Pause/Resume | P         | P           |

## Dependencies

- CMake 3.24+
- C++23 compiler (Clang/GCC/MSVC)
- raylib 6.0 (fetched automatically via CMake FetchContent)

## Build

```bash
cmake -B build
cmake --build build
```

## Run

```bash
./build/ModernPong
```

## Project Structure

```
src/
  main.cpp         Entry point
  game.hpp/cpp     Game loop, state management, entity setup
  systems.hpp/cpp  ECS systems (Input, Movement, Collision, Render)
  registry.hpp      ECS registry and component pool
  components.hpp    Components, tags, and concepts
assets/             Sprite textures
```