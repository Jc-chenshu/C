#include <stdio.h>
int main(int argc, char *argv[])
{
	int a,b,c;
	scanf("%d %d %d\n",&a,&b,&c);
	max=a;
	if(b>a)
	{
		max=b;
	}	
	if(c>b)
	{
		max=c;
	}
	if(c>a)
	{
		max=c
	}
	printf("%d\n",max);
	return 0;
}