#include <stdio.h>
#include<stdlib.h>

typedef struct {
    int length;
    int array[0]; // 这是一个零长数组
} FlexibleArray;

int main() {
    FlexibleArray *flex_arr = malloc(sizeof(FlexibleArray) + 10 * sizeof(int)); // 为length和10个整数分配空间
    printf("sizeof(FlexibleArray):%ld\n ", sizeof(FlexibleArray));
    if (flex_arr != NULL) {
        flex_arr->length = 10;
        for (int i = 0; i < flex_arr->length; i++) {
            flex_arr->array[i] = i;
        }

        printf("The flexible array has a length of: %d\n", flex_arr->length);
        for (int i = 0; i < flex_arr->length; i++) {
            printf("%d ", flex_arr->array[i]);
        }
        printf("\n");

        free(flex_arr); // 释放内存
    }

    return 0;
}
