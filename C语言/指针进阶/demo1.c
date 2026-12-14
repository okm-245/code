#include <stdio.h> //包含头文件：当前stdio.h提供printf函数使用

/*主函数，是程序入口*/
int main(int argc, char *argv[])
{
	char a[3][12] = {"12345", "6789#", "abcdef"};
	char **p = a;
	char *p1 = a;

	printf("a=%p\n", a);

	printf("p+2=%p\n", p + 2);

	printf("p1+2=%p\n", p1 + 2);

	printf("%c\n", *(char *)(p + 2));

	printf("%c\n", *(char *)(p1 + 2));

	return 0;
}