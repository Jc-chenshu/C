#include <stdio.h>

/* 判断 n 是否为回文数（正着读和倒着读一样，如 121、12321）
 * 思路：把 n 的各位数字倒过来得到 rev，rev 与 n 相等就是回文数。 */
int is_palindrome(int n)
{
    int rev = 0, m = n;

    if (n < 0)
        return 0;                    /* 负数带负号，倒过来不一样，不算回文数 */

    while (m > 0) {
        rev = rev * 10 + m % 10;     /* 取出末位，接到 rev 的末尾 */
        m = m / 10;                  /* 去掉末位 */
    }

    return rev == n;
}

int main(void)
{
    int n;

    printf("请输入一个整数: ");
    if (scanf("%d", &n) != 1) {
        printf("输入无效\n");
        return 1;
    }

    if (is_palindrome(n))
        printf("%d 是回文数\n", n);
    else
        printf("%d 不是回文数\n", n);

    return 0;
}
