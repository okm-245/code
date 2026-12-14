#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    // 打开源文件以读取数据
    FILE *fp = fopen("1.txt", "r");
    if (fp == NULL) {
        perror("Error opening source file");
        return -1;
    }

    // 打开目标文件以写入数据
    FILE *fp2 = fopen("2.txt", "w");
    if (fp2 == NULL) 
    {
        perror("Error opening destination file");
        fclose(fp); // 确保源文件被关闭
        return -1;
    }

    // 定义一个缓冲区
    char buffer[12];
    // 读取源文件内容并写入到目标文件
    while (fread(buffer, sizeof(char), sizeof(buffer), fp) > 0) 
    {
        fwrite(buffer, sizeof(char), sizeof(buffer), fp2);
    }

    // 关闭文件
    fclose(fp);
    fclose(fp2);

    printf("File copied successfully from 1.txt to 2.txt\n");

    return 0;
}