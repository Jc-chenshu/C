#include <stdio.h>

int main(int argc, char *argv[])
{
	int a,b,c,d,f;
	int y[4]={
		a,b,c,d
	};

	scanf("%d %d %d %d",&a,&b,&c,&d);
	if(a>b>c||a<b<c||b>c>d||b<c<d)
	   f=f+5;
    else if(a==b==c||b==c==d)
    {
    	f=f+3;
    	if(a==b==c==d)
    	f=f+6;
    }
    else if(a==b||c==d||a==c||b==d)
    {
    	f=f+1;
    	if(a==b==c==d)
    	f=f+2;
    }
   
	printf("%d\n",f);
	
	
	
	
	return 0;
}