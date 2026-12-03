#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

// 屏幕拉长：宽度 60，高度 15
#define WIDTH 60
#define HEIGHT 15

int ball_x, ball_y;
int ball_dir_x, ball_dir_y;
int p1_y, p2_y;
int game_over, winner;
int i, x, y;
int tick = 0; // 速度控制器

void setup() {
    ball_x = WIDTH / 2;
    ball_y = HEIGHT / 2;
    ball_dir_x = 1;
    ball_dir_y = 1;
    p1_y = HEIGHT / 2;
    p2_y = HEIGHT / 2;
    game_over = 0;
    winner = 0;
}

void draw() {
    system("cls"); // 最基础的重绘，如果有闪烁请包涵
    
    // 上边框
    for (i = 0; i < WIDTH; i++) printf("-");
    printf("\n");

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            if (x == 1 && y >= p1_y - 1 && y <= p1_y + 1) {
                printf("|"); // 左边球拍
            } else if (x == WIDTH - 2 && y >= p2_y - 1 && y <= p2_y + 1) {
                printf("|"); // 右边球拍
            } else if (x == ball_x && y == ball_y) {
                printf("O"); // 小球
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    // 下边框
    for (i = 0; i < WIDTH; i++) printf("-");
    printf("\n");
    
    // 没字幕键了，干干净净
}

void logic() {
    // 上下墙壁反弹
    if (ball_y <= 0 || ball_y >= HEIGHT - 1) { 
        ball_dir_y *= -1; 
    }
    
    // 撞左边球拍
    if (ball_x == 2 && ball_y >= p1_y - 1 && ball_y <= p1_y + 1) { 
        ball_dir_x = 1; 
    }
    
    // 撞右边球拍
    if (ball_x == WIDTH - 3 && ball_y >= p2_y - 1 && ball_y <= p2_y + 1) { 
        ball_dir_x = -1; 
    }

    // 没接住，结束
    if (ball_x <= 0) { game_over = 1; winner = 2; }
    if (ball_x >= WIDTH - 1) { game_over = 1; winner = 1; }
}

int main() {
    setup();
    
    while (!game_over) {
        draw();
        
        // 【玩家 1 控制】用 1(上) 和 2(下)。绝对不弹输入法。
        if (GetAsyncKeyState('1') & 0x8000) { if (p1_y > 1) p1_y--; }
        if (GetAsyncKeyState('2') & 0x8000) { if (p1_y < HEIGHT - 2) p1_y++; }
        
        // 【玩家 2 控制】用 ↑(上) 和 ↓(下)。方向键绝对不弹输入法。
        if (GetAsyncKeyState(VK_UP) & 0x8000) { if (p2_y > 1) p2_y--; }
        if (GetAsyncKeyState(VK_DOWN) & 0x8000) { if (p2_y < HEIGHT - 2) p2_y++; }
        
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) { exit(0); }

        // 【速度控制核心】
        tick++;
        // 数字 8 就是适中的速度。如果嫌快改成 10，嫌慢改成 6。
        if (tick >= 8) { 
            ball_x += ball_dir_x;
            ball_y += ball_dir_y;
            logic();
            tick = 0;
        }

        Sleep(30); // 基础延时
    }
    
    system("cls");
    printf("\n\n==================================\n");
    printf("            GAME OVER!            \n");
    if (winner == 1) printf("        WINNER: Player 1!        \n");
    else printf("        WINNER: Player 2!        \n");
    printf("==================================\n\n");
    
    system("pause");
    return 0;
}
