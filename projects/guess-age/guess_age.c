#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // 1. 生成一个随机的目标年龄 (1 到 100 之间)
    srand((unsigned int)time(NULL));
    int target_age = rand() % 100 + 1;
    
    int guess = 0;
    int attempts = 0;

    printf("========== 猜年龄游戏 ==========\n");
    printf("我已经想好了一个 1 到 100 之间的年龄，你来猜猜看！\n\n");

    // 2. 循环直到猜中
    while (1) {
        printf("请输入你猜的年龄: ");
        
        // 处理输入非数字的情况，防止程序死循环
        if (scanf("%d", &guess) != 1) {
            printf("输入无效，请输入一个整数！\n");
            while (getchar() != '\n'); // 清空输入缓冲区
            continue;
        }

        attempts++; // 增加猜测次数

        // 3. 判断猜测结果
        if (guess < target_age) {
            printf("猜小了！再试试。\n\n");
        } else if (guess > target_age) {
            printf("猜大了！再试试。\n\n");
        } else {
            printf("\n🎉 恭喜你，猜中了！目标年龄就是 %d 岁！\n", target_age);
            printf("你一共猜了 %d 次。\n", attempts);
            
            
            // 根据次数给出评价
            if (attempts <= 3) {
                printf("评价：你简直是神算子！\n");
            } else if (attempts <= 7) {
                printf("评价：逻辑清晰，表现不错！\n");
            } else {
                printf("评价：还需要多加练习哦~\n");
            }
            break; // 猜中，退出循环
        }
    }

    return 0;
}
