#include "raylib.h"
#include <stdlib.h>
#include <time.h>

#define columns 20
#define rows 20
#define foods 10
#define max_length 256
#define TILE 32

int isGameOver = 0;
int isWin = 0;
int dirX = 1, dirY = 0;

struct Food{
    int x,y;
    int consumed;
} food [foods];

struct SnakePart
{
    int x,y;
};

struct Snake
{
    int length;
    struct SnakePart part[max_length];
} snake;

Texture2D tex_agua, tex_chao, tex_fantasma, tex_necro;

// desenha qualquer imagem esticada para ocupar 1 casinha
void draw_tile(Texture2D t, int x, int y){
    Rectangle origem  = { 0, 0, t.width, t.height };
    Rectangle destino = { x*TILE, y*TILE, TILE, TILE };
    DrawTexturePro(t, origem, destino, (Vector2){0,0}, 0, WHITE);
}

void setup_food(){
    for (int i=0; i<foods; i++){
        food[i].x = 1 + rand() % (columns-2);
        food[i].y = 1 + rand() % (rows-2);
        food[i].consumed = 0;
    }
}

void move_snake(int deltaX, int deltaY){
    for (int i = snake.length-1; i>0; i--){
        snake.part[i] = snake.part[i-1];
    }
    snake.part[0].x += deltaX;
    snake.part[0].y += deltaY;
}

void read_keyboard(){
    if (IsKeyPressed(KEY_W) && dirY != 1)  { dirX = 0;  dirY = -1; }
    if (IsKeyPressed(KEY_S) && dirY != -1) { dirX = 0;  dirY = 1;  }
    if (IsKeyPressed(KEY_A) && dirX != 1)  { dirX = -1; dirY = 0;  }
    if (IsKeyPressed(KEY_D) && dirX != -1) { dirX = 1;  dirY = 0;  }
}

void game_rules(){
    // 1. bateu na parede?
    if (snake.part[0].x == 0 || snake.part[0].x == columns -1 || snake.part[0].y == 0 || snake.part[0].y == rows -1){
        isGameOver = 1;
    }

    // 2. bateu no próprio corpo?
    for (int i = 1; i < snake.length; i++){
        if (snake.part[i].x == snake.part[0].x && snake.part[i].y == snake.part[0].y){
            isGameOver = 1;
        }
    }

    // 3. comeu?
    for (int i = 0; i < foods; i++){
        if (!food[i].consumed && food[i].x == snake.part[0].x && food[i].y == snake.part[0].y){
            food[i].consumed = 1;
            snake.part[snake.length] = snake.part[snake.length - 1];
            snake.length++;
        }
    }

    // 4. comeu todas? vitória
    if (snake.length - 1 == foods){
        isWin = 1;
    }
}

void draw_board(){
    for (int i = 0; i<rows; i++){
        for (int j= 0; j<columns; j++){
            if (i == 0 || j == 0 || i == rows-1 || j == columns-1){
                draw_tile(tex_agua, j, i);   // água na borda
            }
            else {
                draw_tile(tex_chao, j, i);   // pedra no chão
            }
        }
    }
}

void draw_food(){
    for (int i=0; i<foods; i++){
        if (!food[i].consumed){
            draw_tile(tex_fantasma, food[i].x, food[i].y);   // comida = fantasma
        }
    }
}

void draw_snake(){
    for (int i = snake.length-1; i>0; i--){
        draw_tile(tex_fantasma, snake.part[i].x, snake.part[i].y);   // corpo = fantasmas comidos
    }
    draw_tile(tex_necro, snake.part[0].x, snake.part[0].y);          // cabeça = mago
}

int main (int argc, char **argv){
    srand(time(NULL));
    InitWindow(columns*TILE, rows*TILE, "Snake");
    SetTargetFPS(60);

    // carregar imagens (sempre depois do InitWindow)
    tex_agua     = LoadTexture("assets/tiles/tile_r11_c11.png");
    tex_chao     = LoadTexture("assets/tiles/tile_r01_c01.png");
    tex_fantasma = LoadTexture("assets/monstros/ghost.png");
    tex_necro    = LoadTexture("assets/necro/mago.png");

    setup_food();
    snake.length = 1;
    snake.part[0].x = 5;
    snake.part[0].y = 5;

    float tempo = 0;

    while (!WindowShouldClose()) {
        if (!isGameOver && !isWin){
            read_keyboard();
            tempo += GetFrameTime();
            if (tempo >= 0.15f){
                move_snake(dirX, dirY);
                game_rules();
                tempo = 0;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        draw_board();
        draw_food();
        draw_snake();
        DrawText(TextFormat("Score: %d", snake.length - 1), 40, 6, 20, WHITE);
        if (isGameOver){
            DrawText("GAME OVER", 200, 300, 40, RED);
        }
        if (isWin){
            DrawText("YOU WIN!", 220, 300, 40, GOLD);
        }
        EndDrawing();
    }

    UnloadTexture(tex_agua);
    UnloadTexture(tex_chao);
    UnloadTexture(tex_fantasma);
    UnloadTexture(tex_necro);
    CloseWindow();
    return 0;
}