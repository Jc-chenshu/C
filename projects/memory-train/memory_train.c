#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <conio.h>
#include <math.h>
#include <float.h>

// ANSI颜色控制码,机房CMD不兼容可注释关闭
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_RESET "\033[0m"

#define FULL_SCORE_PER_STAGE 100.0
#define MAX_PAUSE_SEC 12.0 // 超过12秒封顶扣分
#define FAIL_RATE 0.92     // 无尽模式失败判定阈值:匹配度低于92%失败

// 6个进阶阶段枚举
typedef enum {
    COPPER,     // 铜青
    SILVER,     // 银白
    GOLD,       // 金黄
    DIAMOND,    // 石钻
    STAR,       // 耀星
    KING,       // 者王
    ENDLESS     // 无尽模式
} Stage;

// 阶段配置:每轮题量、数字最小长度、数字最大长度、记忆时间、淘汰分数线、暂停扣分规则
typedef struct {
    int qCount;
    int minLen;
    int maxLen;
    int memSec;
    double passScore;
    // 暂停扣分:<=5秒/5-7秒/7-10秒/10-12秒/>12秒
    double deduct[5];
} StageConfig;
const StageConfig stageCfg[] = {
    // 铜青:17题,0~5位,记忆3秒,淘汰<96分,暂停>5秒直接淘汰
    {17, 0, 5, 3, 96.0, {0, 999, 999, 999, 999}},
    // 银白:15题,5~9位,记忆5.5秒,淘汰<96分,暂停>5秒直接淘汰
    {15, 5, 9, 6, 96.0, {0, 999, 999, 999, 999}},
    // 金黄:13题,9~15位,记忆8秒,淘汰<96分,暂停>5秒直接淘汰
    {13, 9, 15, 8, 96.0, {0, 999, 999, 999, 999}},
    // 石钻:10题,15~20位,记忆10.5秒,淘汰<93分,暂停扣分:0/4/5.5/7.5/7.5
    {10, 15, 20, 11, 93.0, {0, 4.0, 5.5, 7.5, 7.5}},
    // 耀星:7题,20~27位,记忆14.5秒,淘汰<93分,暂停扣分:0/4/5.5/7.5/7.5
    {7, 20, 27, 15, 93.0, {0, 4.0, 5.5, 7.5, 7.5}},
    // 者王:5题,27~36位,记忆17.5秒,淘汰<90分,暂停扣分:0/7/7.5/9.5/9.5
    {5, 27, 36, 18, 90.0, {0, 7.0, 7.5, 9.5, 9.5}},
    // 无尽:单题,0~50位,记忆时间随题长,答题上限35秒
    {1, 0, 50, 0, 0, {0,0,0,0,0}}
};

// 阶段名称文字
const char* stageName[] = {
    "铜青", "银白", "金黄", "石钻", "耀星", "者王", "无尽模式"
};

typedef struct {
    double totalAllTime;
    int totalCount;
} StageStat;
StageStat stat[6] = {0}; // 仅统计6个通关阶段,无尽不计入统计

int maxUnlockStage = COPPER;

// 暂停时长向上取整函数:2.0→2,2.1/2.9→3
int ceilPause(double sec)
{
    if (sec == floor(sec))
        return (int)sec;
    else
        return (int)floor(sec) + 1;
}

// 根据当前阶段生成对应长度数字
void createNumber(char *numStr, Stage stage) {
    int min = stageCfg[stage].minLen;
    int max = stageCfg[stage].maxLen;
    int len = rand() % (max - min + 1) + min;
    int i;
    numStr[0] = '\0';
    for (i = 0; i < len; i++)
        numStr[i] = rand() % 10 + '0';
    numStr[len] = '\0';
}

// 计算本轮每题满分:按数字长度中位数为基准,按比例赋分
void calcPerQuestionScore(Stage stage, int *lens, double *perScore) {
    int qCount = stageCfg[stage].qCount;
    int i, j;
    if (qCount == 0) return;

    // 复制长度数组并排序找中位数
    int sortedLens[20];
    memcpy(sortedLens, lens, qCount * sizeof(int));
    for (i = 0; i < qCount - 1; i++) {
        for (j = i + 1; j < qCount; j++) {
            if (sortedLens[i] > sortedLens[j]) {
                int t = sortedLens[i];
                sortedLens[i] = sortedLens[j];
                sortedLens[j] = t;
            }
        }
    }
    int midLen = sortedLens[qCount / 2];
    double baseScore = FULL_SCORE_PER_STAGE / qCount;

    for (i = 0; i < qCount; i++) {
        perScore[i] = baseScore * (double)lens[i] / midLen;
    }
}

void showAdvice(Stage stage) {
    printf("\n====================记忆提升建议====================\n");
    switch (stage)
    {
    case COPPER:
        printf("【铜青阶段】短数字,整体默读记忆即可\n");
        break;
    case SILVER:
        printf("【银白阶段】2~3个数字分组朗读记忆\n");
        break;
    case GOLD:
        printf("【金黄阶段】4个数字一组联想画面,拆分长串记忆\n");
        break;
    case DIAMOND:
        printf("【石钻阶段】4位一组分段记忆,重复默念每组数字\n");
        break;
    case STAR:
        printf("【耀星阶段】数字编码图像联想,5位一大组拆分记忆\n");
        break;
    case KING:
        printf("【者王阶段】超长数字,分段+图像联想双重记忆法\n");
        break;
    case ENDLESS:
        printf("【无尽模式】随机0~50位数字,匹配度低于92%直接结束\n");
        break;
    default:
        break;
    }
    printf("====================================================\n\n");
}

// 修复:直接打印数字,不再显示“(（)数字为空）”
double showMemoryCountdown(const char *num, int *usedMemTimeOut, Stage stage) {
    int leftTotal = stageCfg[stage].memSec;
    // 无尽模式记忆时间 = 数字位数 * 0.5,最低5秒,最高25秒
    if (stage == ENDLESS) {
        int numLen = strlen(num);
        leftTotal = (int)ceil(0.5 * numLen);
        if (leftTotal < 5) leftTotal = 5;
        if (leftTotal > 25) leftTotal = 25;
    }
    int usedTime = 0;
    int isPause = 0;
    time_t startMem = time(NULL);
    time_t tick;
    double pauseReal = 0.0;

    while (leftTotal > 0) {
        system("cls");
        double totalRun = difftime(time(NULL), startMem);
        pauseReal = totalRun - usedTime;
        int pauseCeil = ceilPause(pauseReal);

        if (!isPause) {
            printf("剩余记忆时间:%d 秒 | 按 N/n 提前结束记忆 | 按 M 暂停倒计时\n", leftTotal);
        } else {
            printf("=====【倒计时已暂停】=====\n");
            printf("已倒计时 %d 秒,剩余 %d 秒 | 按 B 恢复倒计时\n", usedTime, leftTotal);
        }
        printf("当前累计暂停时长:%s%d%s 秒\n", COLOR_RED, pauseCeil, COLOR_RESET);
        // 直接打印数字,确保记忆界面能看到数字
        printf("\n%s\n\n", num);

        tick = time(NULL);
        while (time(NULL) - tick < 1) {
            if (_kbhit()) {
                char ch = _getch();
                if (ch == 'N' || ch == 'n')
                    goto mem_end;
                if (ch == 'M' || ch == 'm')
                    isPause = 1;
                if (ch == 'B' || ch == 'b')
                    isPause = 0;
            }
        }
        if (!isPause) {
            leftTotal--;
            usedTime++;
        }
    }
mem_end:
    system("cls");
    *usedMemTimeOut = usedTime;
    return difftime(time(NULL), startMem);
}

int answerWithCountdown(char *inputBuf, int ansTime) {
    memset(inputBuf, 0, 50);
    int idx = 0;
    time_t start = time(NULL);
    printf("数字已隐藏,请在%d秒内输入数字:\n", ansTime);

    while (1) {
        time_t now = time(NULL);
        int pass = difftime(now, start);
        int left = ansTime - pass;

        if (left <= 0) {
            printf("\r答题时间耗尽！判定答错\n");
            return 0;
        }
        printf("\r剩余答题时间:%d ｜已输入:%s", left, inputBuf);
        fflush(stdout);

        if (_kbhit()) {
            char ch = _getch();
            if (ch == '\r')
                break;
            if (ch == 8 && idx > 0) {
                idx--;
                inputBuf[idx] = '\0';
            }
            if (ch >= '0' && ch <= '9' && idx < 49) {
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

// 计算本题匹配率得分:匹配率 * 本题满分
double calcQuestionScore(const char *target, const char *input, double perFullScore) {
    int targetLen = strlen(target);
    int inputLen = strlen(input);
    int matchCnt = 0;
    int minLen = targetLen < inputLen ? targetLen : inputLen;
    int i;
    for (i = 0; i < minLen; i++) {
        if (target[i] == input[i])
            matchCnt++;
    }
    double rate = (double)matchCnt / targetLen;
    return perFullScore * rate;
}

// 返回匹配正确率,用于无尽模式判断失败
double getMatchRate(const char *target, const char *input)
{
    int targetLen = strlen(target);
    int inputLen = strlen(input);
    int matchCnt = 0;
    int minLen = targetLen < inputLen ? targetLen : inputLen;
    int i;
    for (i = 0; i < minLen; i++)
    {
        if (target[i] == input[i])
            matchCnt++;
    }
    return (double)matchCnt / targetLen;
}

// 计算本轮暂停扣分
double calcRoundTotalDeduct(Stage stage, double roundAllPauseSec) {
    int pauseCeil = ceilPause(roundAllPauseSec);
    // 金黄及以下:暂停>5秒直接淘汰(（)返回极大值）
    if (stage <= GOLD) {
        if (pauseCeil > 5)
            return 999.0;
        else
            return 0.0;
    }
    // 石钻/耀星/者王:按阶段配置扣分
    if (pauseCeil <= 5)
        return stageCfg[stage].deduct[0];
    else if (pauseCeil <= 7)
        return stageCfg[stage].deduct[1];
    else if (pauseCeil <= 10)
        return stageCfg[stage].deduct[2];
    else if (pauseCeil <= 12)
        return stageCfg[stage].deduct[3];
    else
        return stageCfg[stage].deduct[4];
}

int main() {
    char targetNum[50], inputNum[50];
    Stage nowStage = COPPER;
    double memTotalRealTime;
    int ansOK;
    int usedMemSeconds;
    double singlePauseTime;
    double roundAllPause = 0.0;
    double finalSingleScore;
    double roundRawTotal = 0.0;
    double roundFinalTotal;
    double roundDeduct;
    int qIdx, i;
    srand((unsigned int)time(NULL));

    printf("=====数字短时记忆训练程序=====\n");
    printf("【六大进阶阶段数字范围与题量】\n");
    printf("  铜青:17题,0~5位,记忆3秒,淘汰<96分,暂停>5秒直接淘汰\n");
    printf("  银白:15题,5~9位,记忆5.5秒,淘汰<96分,暂停>5秒直接淘汰\n");
    printf("  金黄:13题,9~15位,记忆8秒,淘汰<96分,暂停>5秒直接淘汰\n");
    printf("  石钻:10题,15~20位,记忆10.5秒,淘汰<93分,暂停扣分:0/4/5.5/7.5/7.5\n");
    printf("  耀星:7题,20~27位,记忆14.5秒,淘汰<93分,暂停扣分:0/4/5.5/7.5/7.5\n");
    printf("  者王:5题,27~36位,记忆17.5秒,淘汰<90分,暂停扣分:0/7/7.5/9.5/9.5\n");
    printf("  无尽模式:随机0~50位,匹配度低于92%直接结束,答题上限35秒\n\n");
    printf("1.记忆时间随阶段变化,N/n提前结束;M暂停倒计时,B恢复倒计时\n");
    printf("2.答题时间规则:基础计算公式 答题时长=数字位数*0.6+1,小数向上取整\n");
    printf("   常规阶段最高限制22秒,无尽模式最高限制35秒\n");
    printf("3.计分规则:每阶段满分100分,按数字长度中位数为基准赋分,匹配率计算得分\n");
    printf("   金黄及以下:总分<96淘汰;石钻/耀星<93淘汰;者王<90淘汰(不掉级,重开本阶段）\n");
    printf("4.暂停扣分:金黄及以下>5秒直接淘汰;石钻/耀星/者王按阶段配置扣分\n");
    printf("按下回车开始训练...");
    while (_kbhit()) _getch();
    getchar();
    system("cls");

    while (1) {
        // 无尽模式单独逻辑
        if (nowStage == ENDLESS)
        {
            double matchRate;
            while (1)
            {
                system("cls");
                printf("====无尽模式 随机0~50位数字====\n");
                printf("规则:单次匹配正确率低于92%%立即退出无尽模式\n");
                printf("准备生成数字,等待1秒...\n");
                waitSecond(1);
                system("cls");

                createNumber(targetNum, ENDLESS);
                int numLen = strlen(targetNum);
                double rawTime = 0.6 * numLen + 1;
                int ansTime = (int)ceil(rawTime);
                if (ansTime < 5) ansTime = 5;
                if (ansTime > 35) ansTime = 35; // 无尽模式答题上限35秒

                memTotalRealTime = showMemoryCountdown(targetNum, &usedMemSeconds, ENDLESS);
                ansOK = answerWithCountdown(inputNum, ansTime);
                matchRate = getMatchRate(targetNum, inputNum);

                printf("\n本次匹配正确率:%.2lf%%\n", matchRate * 100);
                printf("正确数字:%s\n", targetNum); // 无尽模式也显示正确答案
                if (matchRate < FAIL_RATE)
                {
                    printf(COLOR_RED "匹配度低于92%%,无尽模式结束！\n" COLOR_RESET);
                    printf("按回车返回阶段选择...");
                    while (_kbhit()) _getch();
                    getchar();
                    nowStage = KING;
                    break;
                }
                else
                {
                    printf(COLOR_GREEN "匹配合格,继续下一题\n" COLOR_RESET);
                    printf("按回车继续无尽挑战...");
                    while (_kbhit()) _getch();
                    getchar();
                }
            }
            system("cls");
            continue;
        }

        // 常规6个阶段逻辑:强制初始化,避免浮点数异常
        int roundQTotal = stageCfg[nowStage].qCount;
        double roundScores[20] = {0};
        int numLens[20] = {0};
        double perFullScores[20] = {0};
        roundRawTotal = 0.0;  // 每次阶段开始清零,避免残留值
        roundAllPause = 0.0;
        qIdx = 0;

        // 先收集本轮所有数字长度,计算每题满分
        char tempNums[20][50];
        for (qIdx = 0; qIdx < roundQTotal; qIdx++) {
            createNumber(tempNums[qIdx], nowStage);
            numLens[qIdx] = strlen(tempNums[qIdx]);
        }
        calcPerQuestionScore(nowStage, numLens, perFullScores);

        // 正式答题
        qIdx = 0;
        for (; qIdx < roundQTotal; qIdx++) {
            printf("====%s阶段 %d~%d位数字====\n",
                stageName[nowStage], stageCfg[nowStage].minLen, stageCfg[nowStage].maxLen);
            printf("本轮进度:第%d / %d 题\n", qIdx + 1, roundQTotal);
            printf("当前本轮原始总分(未扣暂停）:%s%.2lf%s / %.0lf(通关需>%.0lf)\n",
                COLOR_GREEN, roundRawTotal, COLOR_RESET, FULL_SCORE_PER_STAGE, stageCfg[nowStage].passScore);
            printf("本题满分:%.2lf 分\n", perFullScores[qIdx]);
            printf("准备生成数字,等待1秒...\n");
            waitSecond(1);
            system("cls");

            strcpy(targetNum, tempNums[qIdx]);
            int numLen = numLens[qIdx];
            double rawTime = 0.6 * numLen + 1;
            int ansTime = (int)ceil(rawTime);
            if (ansTime < 5) ansTime = 5;
            if (ansTime > 22) ansTime = 22; // 常规阶段答题上限22秒

            memTotalRealTime = showMemoryCountdown(targetNum, &usedMemSeconds, nowStage);
            ansOK = answerWithCountdown(inputNum, ansTime);

            singlePauseTime = memTotalRealTime - usedMemSeconds;
            roundAllPause += singlePauseTime;
            int totalPauseCeil = ceilPause(roundAllPause);
            int remainMaxPause = MAX_PAUSE_SEC - totalPauseCeil;
            if (remainMaxPause < 0) remainMaxPause = 0;

            finalSingleScore = calcQuestionScore(targetNum, inputNum, perFullScores[qIdx]);
            // 修复:过滤非法浮点数,避免出现-1.#J
            if (finalSingleScore < 0 || isnan(finalSingleScore) || isinf(finalSingleScore)) {
                finalSingleScore = 0.0;
            }

            roundScores[qIdx] = finalSingleScore;
            roundRawTotal += finalSingleScore;
            // 再次过滤总分异常
            if (isnan(roundRawTotal) || isinf(roundRawTotal)) {
                roundRawTotal = 0.0;
            }
            stat[nowStage].totalAllTime += memTotalRealTime;
            stat[nowStage].totalCount++;

            printf("\n记忆界面总停留时长(含暂停等待）:%.0lf 秒\n", memTotalRealTime);
            printf("记忆有效倒计时时长(暂停不计入倒计时）:%d 秒\n", usedMemSeconds);
            printf("====本题暂停与得分详情====\n");
            printf("本题单独原始暂停时长:%.1lf 秒,向上取整后:%d 秒\n", singlePauseTime, ceilPause(singlePauseTime));
            printf("本轮累计取整后总暂停时长:%d 秒\n", totalPauseCeil);
            printf("本题得分:%s%.2lf%s / %.2lf 分\n", COLOR_GREEN, finalSingleScore, COLOR_RESET, perFullScores[qIdx]);
            printf("本轮累计原始总分(未扣总暂停）:%s%.2lf%s 分\n", COLOR_GREEN, roundRawTotal, COLOR_RESET);
            
            // 按要求修改文字展示格式
            double remainFull = FULL_SCORE_PER_STAGE - roundRawTotal;
            double remainPass = stageCfg[nowStage].passScore - roundRawTotal;
            double fullShow = remainFull > 0 ? remainFull : 0.00;
            double passShow = remainPass > 0 ? remainPass : 0.00;
            printf("目前%.2lf/100.00,距离本阶段满分还差%.2lf分\n", roundRawTotal, fullShow);
            printf("目前%.2lf/%.2lf,距离通关分数线还差%.2lf分\n", roundRawTotal, stageCfg[nowStage].passScore, passShow);

            // 无论对错,都显示正确答案
            if (strcmp(targetNum, inputNum) == 0) {
                printf("? 回答完全正确！正确数字:%s\n", targetNum);
            } else {
                printf("? 存在位置匹配错误！正确数字:%s\n", targetNum);
                showAdvice(nowStage);
            }
            if (qIdx != roundQTotal - 1) {
                printf("按回车进入下一题...");
                while (_kbhit()) _getch();
                getchar();
            }
            system("cls");
        }
        // 本轮结算
        roundDeduct = calcRoundTotalDeduct(nowStage, roundAllPause);
        roundFinalTotal = roundRawTotal - roundDeduct;
        if (roundFinalTotal < 0 || isnan(roundFinalTotal) || isinf(roundFinalTotal)) roundFinalTotal = 0;

        printf("====================%s阶段本轮结算====================\n", stageName[nowStage]);
        int finalCeilPause = ceilPause(roundAllPause);
        printf("本轮全部%d题原始暂停总时长:%.1lf 秒,向上取整后总暂停:%d 秒\n",
            roundQTotal, roundAllPause, finalCeilPause);
        if (roundDeduct >= 999.0) {
            printf(COLOR_RED "暂停时长超过5秒,直接淘汰！\n" COLOR_RESET);
            roundFinalTotal = 0;
        } else {
            printf("统一扣除总分:%s%.1lf%s 分\n", COLOR_RED, roundDeduct, COLOR_RESET);
        }
        printf("本阶段一轮%d题原始得分明细:\n", roundQTotal);
        i = 0;
        for (; i < roundQTotal; i++) {
            printf("第%d题:%s%.2lf分%s  ", i + 1, COLOR_GREEN, roundScores[i], COLOR_RESET);
            if ((i + 1) % 3 == 0) printf("\n");
        }
        printf("\n本轮原始总分:%s%.2lf%s 分,扣除暂停分后最终总分:%s%.2lf%s 分\n",
            COLOR_GREEN, roundRawTotal, COLOR_RESET, COLOR_GREEN, roundFinalTotal, COLOR_RESET);

        // 淘汰判断
        if (roundFinalTotal < stageCfg[nowStage].passScore || roundDeduct >= 999.0) {
            printf(COLOR_RED "? 未达到通关分数或暂停超时,本阶段淘汰,重新挑战！\n" COLOR_RESET);
            printf("按回车重新开始本轮...");
            while (_kbhit()) _getch();
            getchar();
            system("cls");
            continue;
        }

        // 通关解锁下一阶段
        printf("?? 扣除暂停分后总分超过%.0lf分,%s阶段挑战成功！解锁下一阶段\n",
            stageCfg[nowStage].passScore, stageName[nowStage]);
        waitSecond(1);
        system("cls");
        if (nowStage == COPPER) {
            nowStage = SILVER;
            maxUnlockStage = SILVER;
        } else if (nowStage == SILVER) {
            nowStage = GOLD;
            maxUnlockStage = GOLD;
        } else if (nowStage == GOLD) {
            nowStage = DIAMOND;
            maxUnlockStage = DIAMOND;
        } else if (nowStage == DIAMOND) {
            nowStage = STAR;
            maxUnlockStage = STAR;
        } else if (nowStage == STAR) {
            nowStage = KING;
            maxUnlockStage = KING;
        } else if (nowStage == KING) {
            printf("?? 全部常规阶段通关！是否进入无尽模式？\n");
            printf("输入Y/y进入无尽模式,其他按键重新挑战者王阶段\n");
            char sel = _getch();
            if (sel == 'Y' || sel == 'y')
            {
                nowStage = ENDLESS;
                printf("已进入无尽模式！按回车确认\n");
            }
            else
            {
                printf("返回者王阶段继续挑战\n");
            }
            waitSecond(2);
            system("cls");
        }
        waitSecond(1);
    }
    return 0;
}

// 文件末尾空行,消除编译器警告
