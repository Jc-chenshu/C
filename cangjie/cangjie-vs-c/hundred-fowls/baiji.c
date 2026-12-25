#include <stdio.h>

/* 百钱买百鸡
 * 公鸡 5 钱一只，母鸡 3 钱一只，小鸡 1 钱三只；
 * 用 100 钱买 100 只鸡，问公鸡、母鸡、小鸡各多少只？ */
int main(void)
{
    int cock, hen, chick;

    for (cock = 0; cock <= 20; cock++) {          /* 公鸡最多 20 只（100/5） */
        for (hen = 0; hen <= 33; hen++) {         /* 母鸡最多 33 只（100/3） */
            chick = 100 - cock - hen;             /* 剩下的小鸡 */
            if (chick % 3 == 0 && cock * 5 + hen * 3 + chick / 3 == 100)
                printf("公鸡 %2d 只, 母鸡 %2d 只, 小鸡 %2d 只\n",
                       cock, hen, chick);
        }
    }
    return 0;
}
