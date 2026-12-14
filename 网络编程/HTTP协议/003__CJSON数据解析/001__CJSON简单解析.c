#include <stdio.h>
#include "cJSON.h"  // 添加cJson解析头文件

int main(int argc, char const *argv[])
{
    // 0、打印cJson的版本
    printf("cJson Version = %s\n", cJSON_Version());

    // 1、设计一个json数据
    char *json_str = "{\"name\":\"zhangsan\",\"age\":18,\"gender\":\"male\"}";  // \是转义字符，让"号单纯表示这个符号，而非字符串标识

    // 2、把字符串转换为json 对象
    cJSON *json_obj = cJSON_Parse(json_str);
    if (json_obj == NULL)
    {
        // 获取错误原因
        const char *err = cJSON_GetErrorPtr();
        printf("解析json失败: %s\n", err);
    }
    else
    {
        printf("解析json成功\n");
    }  

    // 3、通过key ->   name   获取value  ->  zhangsan      // 4、获取value的字符串  ->  zhangsan
    // a、name
    cJSON *value = cJSON_GetObjectItem(json_obj, "name");
    char *str = cJSON_GetStringValue(value);
    printf("name: %s\n", str);


    // b、age
    value = cJSON_GetObjectItem(json_obj, "age");
    printf("age: %0.1f\n", cJSON_GetNumberValue(value));

    // c、gender
    value = cJSON_GetObjectItem(json_obj, "gender");
    str = cJSON_GetStringValue(value);
    printf("gender: %s\n", str);

    return 0;
}
