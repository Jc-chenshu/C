#include <stdio.h>
int main(int argc, char *argv[])
{
	
	int a=320;
	int b=300;
	int *p=NULL;
	p=&a;
	a=a+100;
	*p=*p-200;
	printf("ap:%p\n",&a);
	printf("ap:%p\n",p);
	printf("ap:%08x\n",p);
	printf("now a%d\n",*p);
	
	p=&b;
	printf("bp:%p\n",p);
	*p=*p+300;
	printf("now b%d\n",b); 
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	
	return 0;
}