#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>
#include <stdbool.h>

// 游戏区域大小
#define WIDTH 12
#define HEIGHT 20
// 方块类型数量
#define NUM_SHAPES 7

// 游戏区域数组，0表示空，1表示有方块
int board[HEIGHT][WIDTH] = {0};

// 7种经典俄罗斯方块形状的4x4矩阵表示
const int shapes[NUM_SHAPES][4][4] = {
    // I
    {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
    // J
    {{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // L
    {{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // O
    {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // S
    {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}},
    // T
    {{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
    // Z
    {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}
};

// 当前方块的状态
int current_shape[4][4];
int current_x, current_y;
int current_type;
int score = 0;
bool game_over = false;

// 将光标移动到控制台的指定位置
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// 隐藏控制台光标
void hide_cursor() {
    CONSOLE_CURSOR_INFO cursor_info = {1, 0};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor_info);
}

// 旋转当前方块（顺时针90度）
void rotate_shape() {
    int rotated[4][4];
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            rotated[i][j] = current_shape[3 - j][i];
        }
    }
    // 碰撞检测
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (rotated[i][j]) {
                int new_x = current_x + j;
                int new_y = current_y + i;
                if (new_x < 0 || new_x >= WIDTH || new_y >= HEIGHT || (new_y >= 0 && board[new_y][new_x])) {
                    return;
                }
            }
        }
    }
    // 覆盖原方块
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            current_shape[i][j] = rotated[i][j];
        }
    }
}

// 碰撞检测
bool check_collision() {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (current_shape[i][j]) {
                int new_x = current_x + j;
                int new_y = current_y + i;
                if (new_x < 0 || new_x >= WIDTH || new_y >= HEIGHT || (new_y >= 0 && board[new_y][new_x])) {
                    return true;
                }
            }
        }
    }
    return false;
}

// 方块固定到地图
void lock_shape() {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (current_shape[i][j]) {
                int board_y = current_y + i;
                int board_x = current_x + j;
                if (board_y < 0) {
                    game_over = true;
                    return;
                }
                board[board_y][board_x] = 1;
            }
        }
    }
}

// 消行计分
void clear_lines() {
    int lines_cleared = 0;
    int i, j, k;
    for (i = HEIGHT - 1; i >= 0; i--) {
        bool full_line = true;
        for (j = 0; j < WIDTH; j++) {
            if (board[i][j] == 0) {
                full_line = false;
                break;
            }
        }
        if (full_line) {
            lines_cleared++;
            // 整行下移
            for (k = i; k > 0; k--) {
                for (j = 0; j < WIDTH; j++) {
                    board[k][j] = board[k - 1][j];
                }
            }
            // 顶部清空
            for (j = 0; j < WIDTH; j++) {
                board[0][j] = 0;
            }
            i++;
        }
    }
    // 计分规则
    switch (lines_cleared) {
        case 1: score += 100; break;
        case 2: score += 300; break;
        case 3: score += 500; break;
        case 4: score += 800; break;
    }
}

// 生成新方块
void spawn_shape() {
    int i, j;
    current_type = rand() % NUM_SHAPES;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            current_shape[i][j] = shapes[current_type][i][j];
        }
    }
    current_x = WIDTH / 2 - 2;
    current_y = -1;
    if (check_collision()) {
        game_over = true;
    }
}

// 绘制界面（核心修复：清屏+双字符对齐）
void draw() {
    system("cls"); // 每次刷新清空屏幕，消除文字重叠
    int i, j, ci, cj;
    gotoxy(0, 0);

    printf("俄罗斯方块 - 当前得分: %d\n", score);
    // 顶部双#边框
    for (i = 0; i < WIDTH * 2 + 4; i++) printf("#");
    printf("\n");

    for (i = 0; i < HEIGHT; i++) {
        printf("##"); // 左双边框
        for (j = 0; j < WIDTH; j++) {
            bool is_current = false;
            for (ci = 0; ci < 4; ci++) {
                for (cj = 0; cj < 4; cj++) {
                    if (current_shape[ci][cj] && (i == current_y + ci) && (j == current_x + cj)) {
                        is_current = true;
                    }
                }
            }
            // 双字符，格子宽度统一，方块清晰不偏移
            if (is_current) {
                printf("■■");
            } else if (board[i][j]) {
                printf("□□");
            } else {
                printf("  ");
            }
        }
        printf("##\n"); // 右双边框
    }
    // 底部边框
    for (i = 0; i < WIDTH * 2 + 4; i++) printf("#");
    printf("\n");
    printf("操作说明：A/D 左右移动 | W 旋转 | S 加速下落 | ESC 退出游戏\n");
}

// 游戏主循环
void game_loop() {
    char key;
    while (!game_over) {
        if (_kbhit()) {
            key = _getch();
            if (key == 27) break; // ESC退出
            switch (key) {
                case 'a': case 'A':
                    current_x--;
                    if (check_collision()) current_x++;
                    break;
                case 'd': case 'D':
                    current_x++;
                    if (check_collision()) current_x--;
                    break;
                case 's': case 'S':
                    current_y++;
                    if (check_collision()) {
                        current_y--;
                        lock_shape();
                        clear_lines();
                        spawn_shape();
                    }
                    break;
                case 'w': case 'W':
                    rotate_shape();
                    break;
            }
        }

        // 自动下落
        current_y++;
        if (check_collision()) {
            current_y--;
            lock_shape();
            clear_lines();
            spawn_shape();
            if(game_over) break;
        }

        draw();
        Sleep(350); // 下落速度，数值越大下落越慢
    }

    system("cls");
    printf("=============================\n");
    printf("游戏结束！你的最终得分：%d\n", score);
    printf("=============================\n");
    system("pause");
}

int main() {
    srand((unsigned int)time(NULL));
    hide_cursor();
    spawn_shape();
    game_loop();
    return 0;
}
