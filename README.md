## Author

Developed by **Carla Quintas** ([@carlamcq](https://github.com/carlamcq)) as a project to study C language for game development.

# Snake Game in C

A Snake game written in C, first as a terminal version and then with a graphical interface using [raylib](https://www.raylib.com/).

You play as a wizard rescuing elves in a dungeon. Each elf you rescue joins your trail. Rescue all of them to win, but don't touch the spikes or your own trail!

## Controls

| Key | Action |
|-----|--------|
| W / ↑ | Up |
| A / ← | Left |
| S / ↓ | Down |
| D / → | Right |
| Left click | Restart button (after the game ends) |
| ESC | Quit |


## How to build (Linux)

1. Install raylib ([instructions](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux)).
2. Compile and run:

```bash
gcc main.c -o snake -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./snake
```

## Features

- Move with WASD or the arrow keys
- Animated pixel art characters loaded from GIF files
- Checkerboard dungeon floor with a border of spikes
- Restart button after winning or losing
- Continuous movement with a timer independent of the frame rate
- Collision with walls and with the snake's own body
- Score counter
- Win condition when the wizard rescue all elves in a dungeon.


## Credits
- **Characters and tiles assets:** [16x16 DungeonTileset II](https://0x72.itch.io/dungeontileset-ii) by 0x72, CC0
- **Library:** [raylib](https://www.raylib.com/) by Ramon Santamaria

