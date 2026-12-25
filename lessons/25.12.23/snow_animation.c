#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

#define SNOW_COUNT 80
#define WIN_WIDTH 70
#define WIN_HEIGHT 25

typedef struct {
    int x;
    int y;
    int speed;
    int active;
} Snowflake;

Snowflake snow[SNOW_COUNT];

void setCursorPos(int x, int y) {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut == INVALID_HANDLE_VALUE) return;
    COORD coord = {x, y};
    SetConsoleCursorPosition(hOut, coord);
}

void hideCursor() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo = {1, FALSE};
    SetConsoleCursorInfo(hOut, &cursorInfo);
}

void initSnow() {
    srand((unsigned int)time(NULL));
    int i; // 提前定义循环变量（兼容C89）
    for (i = 0; i < SNOW_COUNT; i++) {
        snow[i].x = rand() % WIN_WIDTH;
        snow[i].y = rand() % WIN_HEIGHT;
        snow[i].speed = rand() % 2 + 1;
        snow[i].active = 1;
    }
}

void updateSnow() {
    int i; // 提前定义循环变量（兼容C89）
    for (i = 0; i < SNOW_COUNT; i++) {
        if (!snow[i].active) continue;

        if (snow[i].x >= 0 && snow[i].x < WIN_WIDTH && snow[i].y >= 0 && snow[i].y < WIN_HEIGHT) {
            setCursorPos(snow[i].x, snow[i].y);
            printf(" ");
        }

        snow[i].y += snow[i].speed;

        if (snow[i].y >= WIN_HEIGHT) {
            snow[i].x = rand() % WIN_WIDTH;
            snow[i].y = 0;
            snow[i].speed = rand() % 2 + 1;
        }

        int offset = rand() % 2 - 0;
        snow[i].x += offset;
        if (snow[i].x < 0) snow[i].x = 0;
        if (snow[i].x >= WIN_WIDTH) snow[i].x = WIN_WIDTH - 1;

        setCursorPos(snow[i].x, snow[i].y);
        printf("*");
    }
}

int main() {
    SetConsoleOutputCP(CP_ACP);
    initSnow();
    hideCursor();
    system("cls");

    // 主循环修复：提前定义变量（若有需要）
    while (1) {
        if (_kbhit()) {
            _getch();
            break;
        }
        updateSnow();
        Sleep(80);
    }

    setCursorPos(0, WIN_HEIGHT);
    printf("\n程序已退出！\n");
    CONSOLE_CURSOR_INFO cursorInfo = {1, TRUE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    return 0;
}
// 新增空行：修复末尾无换行符警告