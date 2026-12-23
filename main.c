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
Rectangle botao = { 220, 360, 200, 50 };   // x, y, largura, altura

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

Texture2D tex_parede, tex_chao_claro, tex_chao_escuro, tex_elfa, tex_mago;

// animação da elfa
Image gif_elfa;        // guarda todos os frames do GIF
int total_elfa = 0;
int frame_elfa = 0;
float tempo_elfa = 0;

// animação do mago
Image gif_mago;
int total_mago = 0;
int frame_mago = 0;
float tempo_mago = 0;

// desenha qualquer imagem esticada para ocupar 1 casinha
void draw_tile(Texture2D t, int x, int y){
    Rectangle origem  = { 0, 0, t.width, t.height };
    Rectangle destino = { x*TILE, y*TILE, TILE, TILE };
    DrawTexturePro(t, origem, destino, (Vector2){0,0}, 0, WHITE);
}

// desenha um personagem 2x maior, com os pés na base da casinha
// (ele é mais alto que a casinha, então o chapéu passa um pouco para cima)
void draw_character(Texture2D t, int x, int y){
    Rectangle origem  = { 0, 0, t.width, t.height };
    Rectangle destino = { x*TILE, (y+1)*TILE - t.height*2, t.width*2, t.height*2 };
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
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP))    && dirY != 1)  { dirX = 0;  dirY = -1; }
    if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN))  && dirY != -1) { dirX = 0;  dirY = 1;  }
    if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))  && dirX != 1)  { dirX = -1; dirY = 0;  }
    if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && dirX != -1) { dirX = 1;  dirY = 0;  }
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

// passa para o próximo frame da elfa
void animate_elfa(){
    tempo_elfa += GetFrameTime();
    if (tempo_elfa >= 0.2f){
        tempo_elfa = 0;
        frame_elfa = (frame_elfa + 1) % total_elfa;

        int pulo = gif_elfa.width * gif_elfa.height * 4 * frame_elfa;
        UpdateTexture(tex_elfa, (unsigned char *)gif_elfa.data + pulo);
    }
}

// passa para o próximo frame do mago
void animate_mago(){
    tempo_mago += GetFrameTime();
    if (tempo_mago >= 0.15f){
        tempo_mago = 0;
        frame_mago = (frame_mago + 1) % total_mago;

        int pulo = gif_mago.width * gif_mago.height * 4 * frame_mago;
        UpdateTexture(tex_mago, (unsigned char *)gif_mago.data + pulo);
    }
}

void draw_board(){
    for (int i = 0; i<rows; i++){
        for (int j= 0; j<columns; j++){
            if (i == 0 || j == 0 || i == rows-1 || j == columns-1){
                draw_tile(tex_parede, j, i);        // espinhos na borda
            }
            else if ((i + j) % 2 == 0){
                draw_tile(tex_chao_claro, j, i);    // xadrez: soma par
            }
            else {
                draw_tile(tex_chao_escuro, j, i);   // xadrez: soma ímpar
            }
        }
    }
}

void draw_food(){
    for (int i=0; i<foods; i++){
        if (!food[i].consumed){
            draw_character(tex_elfa, food[i].x, food[i].y);   // comida = elfa
        }
    }
}

void draw_snake(){
    for (int i = snake.length-1; i>0; i--){
        draw_character(tex_elfa, snake.part[i].x, snake.part[i].y);   // corpo = elfas resgatadas
    }
    draw_character(tex_mago, snake.part[0].x, snake.part[0].y);       // cabeça = mago
}

void restart_game(){
    isGameOver = 0;
    isWin = 0;
    dirX = 1;
    dirY = 0;
    snake.length = 1;
    snake.part[0].x = 5;
    snake.part[0].y = 5;
    setup_food();
}

void draw_button(){
    DrawRectangleRec(botao, DARKGRAY);
    int largura = MeasureText("RESTART", 30);
    DrawText("RESTART", botao.x + (botao.width - largura)/2, botao.y + 10, 30, WHITE);
}

int main (int argc, char **argv){
    srand(time(NULL));
    InitWindow(columns*TILE, rows*TILE, "Snake");
    SetTargetFPS(60);

    // carregar imagens (sempre depois do InitWindow)
    tex_parede      = LoadTexture("assets/dungeon/parede_espinhos.png");
    tex_chao_claro  = LoadTexture("assets/dungeon/chao_claro.png");
    tex_chao_escuro = LoadTexture("assets/dungeon/chao_escuro.png");

    gif_elfa = LoadImageAnim("assets/dungeon/elfa.gif", &total_elfa);
    tex_elfa = LoadTextureFromImage(gif_elfa);

    gif_mago = LoadImageAnim("assets/dungeon/mago.gif", &total_mago);
    tex_mago = LoadTextureFromImage(gif_mago);

    restart_game();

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
        else {   // o jogo acabou: espera o clique no botão
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), botao)){
                restart_game();
                tempo = 0;
            }
        }

        animate_elfa();
        animate_mago();

        BeginDrawing();
        ClearBackground(BLACK);
        draw_board();
        draw_food();
        draw_snake();
        DrawRectangle(32, 3, 120, 26, Fade(BLACK, 0.8f));   // fundo do placar
        DrawText(TextFormat("Score: %d", snake.length - 1), 40, 6, 20, WHITE);
        if (isGameOver){
            DrawText("GAME OVER", 200, 300, 40, RED);
            draw_button();
        }
        if (isWin){
            DrawText("YOU WIN!", 220, 300, 40, GOLD);
            draw_button();
        }
        EndDrawing();
    }

    UnloadTexture(tex_parede);
    UnloadTexture(tex_chao_claro);
    UnloadTexture(tex_chao_escuro);
    UnloadTexture(tex_elfa);
    UnloadTexture(tex_mago);
    UnloadImage(gif_elfa);
    UnloadImage(gif_mago);
    CloseWindow();
    return 0;
}
