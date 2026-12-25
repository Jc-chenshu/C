#include <stdio.h>
int main(int argc, char *argv[])
{
    printf("请输入头和脚的数字并用空格隔开：");
    int a,b,ch,rab;
    scanf("%d %d",&a,&b);
    rab = b-a*2;
    int c;
    c = rab/2;
    ch = a-c;
    printf("%d %d",ch,c);
    
    
}