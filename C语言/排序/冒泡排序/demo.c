#include <stdio.h>
#include <stdbool.h>
#include <math.h>  
#include <stdlib.h>
// void bubble_sort_optimized(int arr[], int n) 
// {
//     int i, j, temp;
//     bool swapped;
 
//     for (i = 0; i < n - 1; i++) 
//     {
//         swapped = false;
//         for (j = 0; j < n - 1 - i; j++) 
//         {
//             if (arr[j] > arr[j + 1]) 
//             {
//                 temp = arr[j];
//                 arr[j] = arr[j + 1];
//                 arr[j + 1] = temp;
//                 swapped = true;
//             }
//         }
 
//         // 如果没有发生交换，说明已经有序
//         if (!swapped)
//             break;
//     }
// }
 
// int main() 
// {
//     int arr[] = {5, 1, 4, 2, 8};
//     int n = sizeof(arr) / sizeof(arr[0]);
 
//     bubble_sort_optimized(arr, n);
 
//     printf("排序结果:\n");
//     for (int i = 0; i < n; i++) 
//     {
//         printf("%d ", arr[i]);
//     }
//     return 0;
// }
int calculate(const char* expr) 
{
    int a, b;
    char op;
    if(sscanf(expr, "%d %c %d", &a,&op,&b) != 3) 
    {
        return atoi(expr);
    }
    switch (op)
    {
    case '+':
        return a + b;
    case '-':
        return a - b;
    case '*':
        return a * b;
    case '/':
        return a / b;
    case '^':
        return (int)pow(a, b);;
    default:
        return atoi(expr);
    }

}

int main()
{
    int i,j,temp;
    int arr[6];//={8,2,1,5,6,4};
    char input[100];
    printf("请输入6个整数，用空格分隔: \r\n");
    for(int n;n<6;n++)
    {
        scanf("%s",input);
        arr[n] = calculate(input);
    }   
    int m=sizeof(arr)/sizeof(arr[0]);
    for(i=0;i<m-1;i++)
    {
        for(j=0;j<m-1;j++)
        {
            if(arr[j]>arr[j+1])
            {
                temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
       
    }

    printf("排序结果为: ");
    for(i = 0; i < 6; i++)
    {
        
        printf("%d ", arr[i]);
    }
    return 0;
}