#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <conio.h>

#define MEM_SECOND 7
#define ANS_SECOND 5
#define CORRECT_NEED 5

typedef enum {
    STAGE1,
    STAGE2,
    STAGE3
} Stage;

// 阶段用时统计
typedef struct {
    double totalAllTime;
    int totalCount;
} StageStat;
StageStat stat[3] = {0};

int maxUnlockStage = STAGE1; // 最高解锁阶段，永久保存

void createNumber(char *numStr, Stage stage) {
    int len, i;
    numStr[0] = '\0';
    if (stage == STAGE1) len = rand() % 6 + 5;
    else if (stage == STAGE2) len = rand() % 11 + 10;
    else len = rand() % 8 + 20;
    for (i = 0; i < len; i++)
        numStr[i] = rand() % 10 + '0';
    numStr[len] = '\0';
}

void showAdvice(Stage stage) {
    printf("\n====================记忆提升建议====================\n");
    if (stage == STAGE1) {
        printf("【入门阶段】2~3个数字分组记忆，轻声朗读辅助记忆\n");
    } else if (stage == STAGE2) {
        printf("【进阶阶段】4个数字一组联想画面，拆分长串记忆\n");
    } else {
        printf("【高阶阶段】数字编码图像联想，5位一大组拆分记忆\n");
    }
    printf("====================================================\n\n");
}

// 记忆界面，仅N/n跳过，返回记忆耗时
double showMemoryCountdown(const char *num) {
    int left;
    time_t startMem = time(NULL);
    time_t tick;
    for (left = MEM_SECOND; left > 0; left--) {
        system("cls");
        printf("剩余记忆时间：%d 秒 | 按 N/n 提前结束记忆\n", left);
        printf("\n%s\n\n", num);
        tick = time(NULL);
        while (time(NULL) - tick < 1) {
            if (_kbhit()) {
                char ch = _getch();
                if (ch == 'N' || ch == 'n') goto mem_end;
            }
        }
    }
mem_end:
    system("cls");
    return difftime(time(NULL), startMem);
}

// 5秒实时倒计时答题
int answerWithCountdown(char *inputBuf) {
    memset(inputBuf, 0, 30);
    int idx = 0;
    time_t start = time(NULL);
    printf("数字已隐藏，请在%d秒内输入数字：\n", ANS_SECOND);

    while (1) {
        time_t now = time(NULL);
        int pass = difftime(now, start);
        int left = ANS_SECOND - pass;

        if (left <= 0) {
            printf("\r答题时间耗尽！判定答错\n");
            return 0;
        }
        printf("\r剩余答题时间：%d ｜已输入：%s", left, inputBuf);
        fflush(stdout);

        if (_kbhit()) {
            char ch = _getch();
            if (ch == '\r') break;
            if (ch == 8 && idx > 0) {
                idx--;
                inputBuf[idx] = '\0';
            }
            if (ch >= '0' && ch <= '9' && idx < 27) {
                inputBuf[idx++] = ch;
            }
        }
    }
    return 1;
}

void waitSecond(int sec) {
    time_t s = time(NULL);
    while (time(NULL) - s < sec);
}

int main() {
    char targetNum[30], inputNum[30];
    Stage nowStage = STAGE1;
    int continuousRight = 0;
    time_t roundStartAll, roundEndAll;
    double memCost, allCost;
    int ansOK;
    srand((unsigned int)time(NULL));

    printf("=====数字短时记忆训练程序=====\n");
    printf("1.记忆7秒倒计时，按N/n提前结束记忆\n");
    printf("2.答题限时5秒，实时刷新剩余答题时间\n");
    printf("3.每题结束单独展示本次记忆用时\n");
    printf("4.通关阶段永久解锁，答错不会退回低难度\n");
    printf("5.单阶段连续答对5题解锁下一阶段，全部通关输出平均用时\n");
    printf("按下回车开始训练...");
    getchar();
    system("cls");

    while (1) {
        // 阶段标题
        if (nowStage == STAGE1)
            printf("====第一阶段 5~10位数字====\n");
        else if (nowStage == STAGE2)
            printf("====第二阶段 10~20位数字====\n");
        else
            printf("====第三阶段 20~27位数字====\n");
        printf("当前连续答对：%d / %d\n", continuousRight, CORRECT_NEED);
        printf("准备生成数字，等待1秒...\n");
        waitSecond(1);
        system("cls");

        createNumber(targetNum, nowStage);
        roundStartAll = time(NULL);
        memCost = showMemoryCountdown(targetNum);
        ansOK = answerWithCountdown(inputNum);
        roundEndAll = time(NULL);
        allCost = difftime(roundEndAll, roundStartAll);
        stat[nowStage].totalAllTime += allCost;
        stat[nowStage].totalCount++;

        // 单独输出记忆耗时
        printf("\n本次记忆用时：%.0lf 秒\n", memCost);

        if (ansOK && strcmp(targetNum, inputNum) == 0) {
            continuousRight++;
            printf("? 回答正确！完整总耗时(记忆+答题)：%.0lf秒\n", allCost);
            waitSecond(1);

            // 连续答对5题，解锁下一阶段
            if (continuousRight >= CORRECT_NEED) {
                continuousRight = 0;
                system("cls");
                if (nowStage == STAGE1) {
                    printf("?? 通关阶段1，永久解锁第二阶段\n");
                    nowStage = STAGE2;
                    maxUnlockStage = STAGE2;
                } else if (nowStage == STAGE2) {
                    printf("?? 通关阶段2，永久解锁第三阶段\n");
                    nowStage = STAGE3;
                    maxUnlockStage = STAGE3;
                } else {
                    printf("?? 全部训练通关！各阶段平均完整用时统计\n");
                    printf("阶段1：答题%d次，平均%.2lf秒\n", stat[0].totalCount, stat[0].totalAllTime / stat[0].totalCount);
                    printf("阶段2：答题%d次，平均%.2lf秒\n", stat[1].totalCount, stat[1].totalAllTime / stat[1].totalCount);
                    printf("阶段3：答题%d次，平均%.2lf秒\n", stat[2].totalCount, stat[2].totalAllTime / stat[2].totalCount);
                    printf("程序结束\n");
                    break;
                }
                waitSecond(1);
            }
        } else {
            continuousRight = 0;
            printf("? 回答错误！完整总耗时(记忆+答题)：%.0lf秒\n正确数字：%s\n", allCost, targetNum);
            showAdvice(nowStage);
            printf("按回车继续当前阶段下一题...");
            getchar();
            getchar();
        }
        system("cls");
    }
    return 0;
}