#include <stdio.h>

int main() {
    
    double zhi = 0.1;      
    double zhu;    
    printf("请输入珠峰高度(单位: 米): ");
    scanf("%lf", &zhu);
    int cishu = 0;                    
    double zhihou = zhi; 

    while (zhihou < zhu) {
        zhihou *= 2.0;    
        cishu++;                      
    }

    printf("折叠到第 %d 次后，超过输入的珠峰高度，最终厚度为: %.1f 米\n", cishu, zhihou);

    return 0;
}
