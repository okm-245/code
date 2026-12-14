#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
 * 把输入字符串解析成一个整数。
 * 支持纯数字（如 "42"）和简单算式（如 "3+4"、"2^3"、"8/2"）。
 * 解析失败时退回 atoi，把字符串当十进制整数处理。
 */
int calculate(const char* expr) {
    int a, b;
    char op;
    // 尝试按 "整数 运算符 整数" 解析；格式串里的空格表示“跳过任意空白”
    // 成功匹配 3 项才进入运算，否则说明不是算式，直接当数字
    if (sscanf(expr, "%d %c %d", &a, &op, &b) != 3) return atoi(expr);

    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return b ? a / b : 0;   // 除零保护：b 为 0 时返回 0，避免崩溃
        case '^': return (int)pow(a, b);  // pow 返回 double，强转 int 取整数部分
        default:  return atoi(expr);      // 运算符不认识，退回纯数字解析
    }
}

/*
 * 快速排序：对 a[l..r] 闭区间原地升序排序。
 * 选区间中点元素作为基准，双指针从两端向中间扫描并交换错位元素。
 */
void quick_sort(int a[], int l, int r) {
    if (l >= r) return;                  // 区间为空或只有一个元素，天然有序

    int i = l, j = r;
    int p = a[(l + r) / 2];              // 基准取中点值，避免有序输入退化成 O(n?)

    while (i <= j) {
        while (a[i] < p) i++;            // i 从左找“不小于基准”的元素（该去右边）
        while (a[j] > p) j--;            // j 从右找“不大于基准”的元素（该去左边）

        if (i <= j) {
            // 找到一对错位元素，交换：小的去左边，大的去右边
            int t = a[i]; a[i] = a[j]; a[j] = t;
            i++;                         // 交换后 a[i] 已合格，跳过
            j--;                         // 交换后 a[j] 已合格，跳过
        }
    }
    // 循环结束时 j < i，数组被切成互不重叠的两段：
    // [l, j] 全部 ≤ 基准，[i, r] 全部 ≥ 基准，基准本身已归位在中间
    quick_sort(a, l, j);                 // 递归排左半段
    quick_sort(a, i, r);                 // 递归排右半段
}

int main() {
    int arr[6];
    char input[100];

    printf("请输入6个整数，用空格分隔: \r\n");

    // 读 6 个不含空格的字符串，逐个解析成整数存入 arr
    for (int n = 0; n < 6; n++) {        // 注意 n 必须初始化为 0
        scanf("%s", input);              // %s 遇空白停止，所以算式中间不能带空格
        arr[n] = calculate(input);       // 纯数字或算式都会被转换成整数
    }

    quick_sort(arr, 0, 5);               // 对 6 个元素排序，下标 0..5

    printf("排序结果为: ");
    for (int i = 0; i < 6; i++) printf("%d ", arr[i]);
    return 0;
}