#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#define columns 20
#define rows 20
#define foods 10
char board [columns * rows];
#define max_length 256
int isGameOver = 0;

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

void fill_board(){
    for (int i = 0; i<rows; i++){
        for (int j= 0; j<columns; j++){
            if (i == 0 || j == 0 || i == rows-1 || j == columns-1){
                board[i*columns + j] = '#';
            }
            else {
                board[i*columns + j] = ' ';
            }
        }
    }
}

void print_board(){
    for (int i = 0; i<rows; i++){
        for (int j= 0; j<columns; j++){
            putchar(board[i*columns + j]);
        }
        putchar('\n');
    }
    printf("Pontos: %d\n", snake.length - 1);
} 

void move_snake(int deltaX, int deltaY){

    for (int i = snake.length-1; i>0; i--){
        snake.part[i] = snake.part[i-1];
    }
    snake.part[0].x += deltaX;
    snake.part[0].y += deltaY;
}

void draw_snake(){

    for (int i = snake.length-1; i>=0; i--){
        board[snake.part[i].y*columns + snake.part[i].x ] = '*';
    }

    board[snake.part[0].y*columns + snake.part[0].x ] = '@';
}

void read_keyboard(){
    int ch;

    do{
        ch = getchar();
    } while (ch== '\n'); // pula os Enters e só segue com uma tecla de verdade

    if (ch =='w'){
        move_snake(0,-1);
    }
    else if (ch =='s'){
        move_snake(0,1);
    }
    else if (ch =='a'){
        move_snake(-1,0);
    }
    else if (ch =='d'){
        move_snake(1,0);
    }
    else {
        printf("Jogo interrompido pelo usuário\n");
        exit(0);
    }

}

void draw_food(){
    for (int i=0; i<foods; i++){
        if (!food[i].consumed){
            board[food[i].y*columns + food[i].x] = '+';
        }
    }
}

void setup_food(){
    for (int i=0; i<foods; i++){
        food[i].x = 1 + rand() % (columns-2);
        food[i].y = 1 + rand() % (rows-2);
        food[i].consumed = 0;
    }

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

    // 3. comeu? (por último, para o pedaço novo não contar como colisão)
    for (int i = 0; i < foods; i++){
        if (!food[i].consumed && food[i].x == snake.part[0].x && food[i].y == snake.part[0].y){
            food[i].consumed = 1;
            snake.part[snake.length] = snake.part[snake.length - 1];
            snake.length++;
        }
    }
}

int main (int argc, char **argv){
    srand(time(NULL)); // se nao sempre randomiza da mesma forma, a cada abertura
    setup_food();
    snake.length = 1;
    snake.part[0].x = 5;
    snake.part[0].y = 5;

    while (!isGameOver) {
        fill_board();
        draw_food();
        draw_snake();
        print_board();
        read_keyboard();
        game_rules();
    }

    printf("Game Over! Pontos: %d\n", snake.length - 1);

    return 0;
}