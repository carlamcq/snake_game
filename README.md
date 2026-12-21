# Snake Game in C

A Snake game written in C, first as a terminal version and then with a graphical interface using [raylib](https://www.raylib.com/).

You play as a wizard collecting ghosts in a flooded sewer. Each ghost you catch joins your trail. Catch all of them to win, but don't touch the water or your own trail!

## Controls

| Key | Action |
|-----|--------|
| W | Up |
| A | Left |
| S | Down |
| D | Right |
| ESC | Quit |

## How to build (Linux)

1. Install raylib ([instructions](https://github.com/raysan5/raylib/wiki/Working-on-GNU-Linux)).
2. Compile and run:

```bash
gcc main.c -o snake -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./snake
```

## Features

- Continuous movement with a timer independent of the frame rate
- Collision with walls and with the snake's own body
- Score counter
- Win condition when all food is collected
- Custom pixel art sprites

## Credits

- **Wizard sprite:** Philipp Lenssen, [outer-court.com](http://outer-court.com)
- **Sewer tiles:** Art by MrBeast. Commissioned by OpenGameArt.org ([opengameart.org](http://opengameart.org))
- **Ghost sprite:** [ansimuz.com](https://ansimuz.com)
- **Library:** [raylib](https://www.raylib.com/) by Ramon Santamaria
