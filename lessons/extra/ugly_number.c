
#include <stdio.h>
int q(int a)
{
  while(a%2==0)
  {
  	a=a/2;
  }	
  while(a%3==0)
  {
  	a=a/3;
  }
  while(a%5==0)
  {
  	a=a/5;
  }
  return a==1?1:0;	
}
int main(int argc, char *argv[])
{
	int n;
	scanf("%d",&n);
	int count = 0;
    int a=2;
    while (count <n) {
        if (q(a)) {
            printf("%d\n", a);
            count++;
        }
        a++;
    }
    printf("\n");
	
	
	return 0;
}
