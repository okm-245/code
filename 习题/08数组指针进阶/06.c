#include <stdio.h>
#include <string.h>

void removeDuplicates(char *str)
{
    if (str == NULL)
        return; // 处理空指针情况

    int len = strlen(str);
    if (len < 2)
        return; // 字符串长度小于2时无重复字符

    int tail = 1; // 指向当前不重复字符的位置

    for (int i = 1; i < len; ++i)
    {
        int j;
        for (j = 0; j < tail; ++j)
        {
            if (str[i] == str[j])
                break; // 发现重复字符，退出内层循环
        }
        if (j == tail)
        {                       // 扫描完所有不重复字符
            str[tail] = str[i]; // 将当前字符移到有效位置
            ++tail;             // 更新不重复字符位置
        }
    }
    str[tail] = '\0'; // 字符串末尾加上结束符

    // 如果需要输出结果，可以在这里添加打印语句
}

int main()
{
    char str[] = "abacadb";
    printf("原始字符串: %s
", str);

    removeDuplicates(str);

    printf("去重后的字符串: %s", str);

    return 0;
}

// 函数声明  
void removeDuplicates(char *str);  
  
int main() {  
    char str[] = "geeksforgeeks";  
    printf("Original string: %s\n", str);  
    removeDuplicates(str);  
    printf("String after removing duplicates: %s\n", str);  
    return 0;  
}  
  
// 函数定义：去除字符串中的重复字符  
// void removeDuplicates(char *str) {  
//     // 创建一个布尔数组来跟踪字符是否已出现  
//     // 假设只处理ASCII字符  
//     int seen[256] = {0};  
      
//     // 读写指针  
//     char *readPtr = str;  
//     char *writePtr = str;  
      
//     while (*readPtr) {  
//         // 如果字符未出现过，则写入并标记为已出现  
//         if (!seen[(unsigned char)*readPtr]) {  
//             *writePtr = *readPtr;  
//             writePtr++;  
//             seen[(unsigned char)*readPtr] = 1;  
//         }  
//         readPtr++;  
//     }  
      
//     // 在字符串末尾添加null字符  
//     *writePtr = '\0';  
// }
