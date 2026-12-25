#include <stdio.h>
#define PI 3.142
int main(int argc, char *argv[])
{
	double a,b,c;
	scanf("%lf",&a);
	b=PI*2*a;
	c=PI*a*a;
	printf("%.2f\n%.2f\n",b,c); 
	return 0;
}