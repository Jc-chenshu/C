#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define W 30
#define H 20

// 蛇基础数据
int snakeX[100], snakeY[100];
int len = 3;
int dir = 2; // 1上 2右 3下 4左
int game = 0;
int score = 0;
int life = 3;    // 生命数
int level = 1;   // 难度等级
int throughWall = 0; // 0撞墙死 1穿墙模式

// 食物相关
int foodX, foodY;
int foodType; // 1普通F 2金色G 3毒药X

// 障碍物
int obsX[50], obsY[50];
int obsNum = 12; // 障碍物数量

// 隐藏光标
void HideCursor() {
    CONSOLE_CURSOR_INFO cursor = {1, 0};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
}

// 设置控制台光标位置
void SetPos(int x, int y) {
    COORD pos = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 生成随机障碍物
void CreateObstacle() {
    int i;
    for (i = 0; i < obsNum; i++) {
        obsX[i] = rand() % (W - 4) + 2;
        obsY[i] = rand() % (H - 4) + 2;
        // 避开蛇初始位置
        while ((obsX[i] == W/2 && obsY[i] == H/2) ||
               (obsX[i] == W/2-1 && obsY[i] == H/2) ||
               (obsX[i] == W/2-2 && obsY[i] == H/2)) {
            obsX[i] = rand() % (W - 4) + 2;
            obsY[i] = rand() % (H - 4) + 2;
        }
    }
}

// 生成食物，随机三种类型
void CreateFood() {
    foodX = rand() % (W - 2) + 1;
    foodY = rand() % (H - 2) + 1;
    // 1普通60% 2金色30% 3毒药10%
    int r = rand() % 10;
    if(r < 6) foodType = 1;
    else if(r < 9) foodType = 2;
    else foodType = 3;

    // 食物不能生成在蛇和障碍物上
    int repeat = 0;
    int i;
    do {
        repeat = 0;
        // 判断蛇身
        for(i = 0; i < len; i++){
            if(foodX == snakeX[i] && foodY == snakeY[i]) repeat = 1;
        }
        // 判断障碍物
        for(i = 0; i < obsNum; i++){
            if(foodX == obsX[i] && foodY == obsY[i]) repeat = 1;
        }
        if(repeat){
            foodX = rand() % (W - 2) + 1;
            foodY = rand() % (H - 2) + 1;
        }
    }while(repeat);
}

// 游戏初始化
void Init() {
    HideCursor();
    game = 0;
    score = 0;
    life = 3;
    len = 3;
    dir = 2;
    throughWall = 0;
    // 蛇初始位置
    snakeX[0] = W / 2;
    snakeY[0] = H / 2;
    snakeX[1] = W / 2 - 1;
    snakeY[1] = H / 2;
    snakeX[2] = W / 2 - 2;
    snakeY[2] = H / 2;
    CreateObstacle();
    CreateFood();
}

// 绘制游戏画面
void Draw() {
    system("cls"); // 清屏，避免旧内容残留
    SetPos(0, 0);
    int i, x, y;
    // 上边框
    for (i = 0; i < W + 2; i++) printf("#");
    printf("\n");

    for (y = 0; y < H; y++) {
        for (x = 0; x < W; x++) {
            if (x == 0) printf("#"); // 左边框

            int printFlag = 0;
            // 绘制障碍物（使用半角字符[]，解决排版错乱）
            for(i = 0; i < obsNum; i++){
                if(x == obsX[i] && y == obsY[i]){
                    printf("[]");
                    printFlag = 1;
                    break;
                }
            }
            if(printFlag) continue;

            // 蛇头
            if (x == snakeX[0] && y == snakeY[0]) {
                printf("@");
                printFlag = 1;
            }
            else {
                // 蛇身
                int isBody = 0;
                for (i = 1; i < len; i++) {
                    if (x == snakeX[i] && y == snakeY[i]) {
                        printf("O");
                        isBody = 1;
                        printFlag = 1;
                        break;
                    }
                }
                if (!isBody) {
                    // 绘制食物
                    if (x == foodX && y == foodY) {
                        if(foodType == 1) printf("F");
                        else if(foodType == 2) printf("G");
                        else printf("X");
                        printFlag = 1;
                    }
                }
            }
            if(!printFlag) printf(" ");

            if (x == W - 1) printf("#"); // 右边框
        }
        printf("\n");
    }

    // 下边框
    for (i = 0; i < W + 2; i++) printf("#");
    printf("\n得分：%d | 生命：%d | 穿墙模式：%s", score, life, throughWall ? "开启" : "关闭");
    printf("\nWASD移动 空格暂停 R重开 T切换穿墙 ESC退出");
    printf("\nF普通食物+10分 | G金色+30分 | X毒药-10分缩短身体\n");
}

// 按键输入处理
void Input() {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'w': if (dir != 3) dir = 1; break;
            case 's': if (dir != 1) dir = 3; break;
            case 'a': if (dir != 2) dir = 4; break;
            case 'd': if (dir != 4) dir = 2; break;
            case 27: game = 1; break; // ESC退出
            case 'r': Init(); break;  // R重新开局
            case 't': throughWall = !throughWall; break; // T切换穿墙
            case ' ': // 空格暂停
                while(!_kbhit());
                break;
        }
    }
}

// 碰撞检测、移动、食物逻辑
void Logic() {
    // 身体跟随
    int prevX = snakeX[0], prevY = snakeY[0];
    int tempX, tempY;
    int i;
    // 更新蛇头坐标
    switch(dir){
        case 1: snakeY[0]--; break;
        case 3: snakeY[0]++; break;
        case 2: snakeX[0]++; break;
        case 4: snakeX[0]--; break;
    }

    // 穿墙逻辑
    if(throughWall){
        if(snakeX[0] < 0) snakeX[0] = W - 1;
        if(snakeX[0] >= W) snakeX[0] = 0;
        if(snakeY[0] < 0) snakeY[0] = H - 1;
        if(snakeY[0] >= H) snakeY[0] = 0;
    } else {
        // 撞墙死亡
        if(snakeX[0] < 0 || snakeX[0] >= W || snakeY[0] < 0 || snakeY[0] >= H){
            life--;
            if(life <= 0) game = 1;
            else Init();
            return;
        }
    }

    // 撞障碍物死亡
    for(i = 0; i < obsNum; i++){
        if(snakeX[0] == obsX[i] && snakeY[0] == obsY[i]){
            life--;
            if(life <= 0) game = 1;
            else Init();
            return;
        }
    }

    // 撞自己身体死亡
    for(i = 1; i < len; i++){
        if(snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]){
            life--;
            if(life <= 0) game = 1;
            else Init();
            return;
        }
    }

    // 身体跟随移动
    for(i = 1; i < len; i++){
        tempX = snakeX[i];
        tempY = snakeY[i];
        snakeX[i] = prevX;
        snakeY[i] = prevY;
        prevX = tempX;
        prevY = tempY;
    }

    // 吃食物逻辑
    if(snakeX[0] == foodX && snakeY[0] == foodY){
        if(foodType == 1){
            score += 10;
            len++;
        } else if(foodType == 2){
            score += 30;
            len += 2;
        } else {
            score -= 10;
            len--;
            if(len < 3) len = 3;
        }
        CreateFood();
    }
}

int main() {
    srand((unsigned)time(NULL));
    Init();
    while(!game){
        Draw();
        Input();
        Logic();
        Sleep(100);
    }
    SetPos(0, H+5);
    printf("游戏结束！最终得分：%d\n", score);
    return 0;
}