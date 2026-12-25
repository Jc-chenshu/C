#include <stdio.h>
int main(int argc, char *argv[])
{
	char c='a';
	printf("&c\n",c);
	printf("%d\n",c);
	printf("%o\n",c);
	printf("%x\n",c);
	printf("%c\n",c);
	putchar(c);
	printf('\n');
	printf("%d%d\n",sizeof(char),sizeof(int));
	return 0;
}
