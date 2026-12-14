#include <stdio.h>
#include <string.h>

char* my_strcat(char* dest, const char* src) {
    char* ptr = dest + strlen(dest); // 指向 dest 字符串末尾

    while (*src != '\0') {
        *ptr++ = *src++; // 逐个复制 src 字符串的字符到 dest 字符串末尾
    }

    *ptr = '\0'; // 在连接后的字符串末尾添加字符串结束符

    return dest;
}

int main() {
    char str1[50] = "Hello, ";
    char str2[] = "world!";
    
    my_strcat(str1, str2);

    printf("Concatenated string: %s\n", str1);

    return 0;
}
