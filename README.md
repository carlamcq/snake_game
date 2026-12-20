# Snake Game

A Snake game written in C that runs directly in the terminal. The snake moves around a 20x20 character board, eats randomly placed food, and grows with every piece eaten. The game ends when the snake hits a wall or its own body.

```
####################
#                  #
#    +             #
#                  #
#    @    +        #
#                  #
#         +   +    #
####################
Pontos: 0
```

> Note: the on-screen messages (such as `Pontos:` and `Game Over!`) are in Portuguese.

## How to play

The game is turn-based: each key you type moves the snake one cell and redraws the board.

| Key | Action |
|-----|--------|
| `w` | move up |
| `s` | move down |
| `a` | move left |
| `d` | move right |
| any other key | quit the game |

Type a key and press **Enter**. You can type several keys before pressing Enter (for example `ddds`): each one counts as one move.

### Board legend

| Symbol | Meaning |
|--------|---------|
| `@` | snake head |
| `*` | snake body |
| `+` | food |
| `#` | wall |

### Rules

- The snake starts at position (5, 5) with length 1.
- There are 10 pieces of food at random positions, different in every game.
- Eating a piece of food adds 1 segment to the snake and 1 point to the score.
- The game is over if the head touches a wall or the snake's body.
- The final score is shown when the game ends.

## Building and running

The code uses `termios.h` and `unistd.h`, so it runs on **Linux, macOS or WSL** (on Windows, use WSL). You need a C compiler such as `gcc`.

```bash
git clone https://github.com/carlamcq/snake_game.git
cd snake_game
gcc main.c -o snake
./snake
```

## Project structure

```
snake_game/
├── main.c      # game source code
├── snake       # precompiled binary (Linux x86-64)
└── snake.exe   # precompiled binary (Linux x86-64, despite the extension)
```

Both binaries are Linux (ELF) executables, not Windows ones. If you are not on Linux x86-64, compile from `main.c` yourself.

## How the code works

The main loop in `main()` repeats the following every turn:

1. `fill_board()`: builds the empty board with walls.
2. `draw_food()` and `draw_snake()`: draw the food and the snake.
3. `print_board()`: prints the board and the score.
4. `read_keyboard()`: reads a key and moves the snake.
5. `game_rules()`: checks wall collision, self collision, and whether the snake ate any food.

Adjustable constants at the top of the file:

| Constant | Value | Controls |
|----------|-------|----------|
| `columns` | 20 | board width |
| `rows` | 20 | board height |
| `foods` | 10 | number of food pieces |
| `max_length` | 256 | maximum snake length |

