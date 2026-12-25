#include <stdio.h>

#define N 20

int main(void)
{
    int n, k, i, j, a[N][N];

    scanf("%d", &n);

    i = 1; j = (n + 1) / 2; a[i][j] = 1;
    for (k = 2; k <= n * n; k++) {
        if (k % n == 1)
            i = i + 1;
        else {
            i = i - 1; j = j + 1;
        }
        if (i == 0) i = n;
        if (j == n + 1) j = 1;
        a[i][j] = k;
    }
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= n; j++) printf("%4d", a[i][j]);
        printf("\n");
    }
    return 0;
}
