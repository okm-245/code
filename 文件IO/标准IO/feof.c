#include <stdio.h>
#include <errno.h>
#include <string.h>
int main(int argc, char **argv)
{
    FILE *fp;
    int c;

    fp = fopen("1.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return 1;
    }


    while (1)
    {
        c = fgetc(fp);
        if (c == EOF)
            break;
        printf("%c", c);
    }
    printf("\n");
    if (feof(fp))
    {
        printf("达到文件的末尾\n");
    }

    fclose(fp);

    return 0;
}