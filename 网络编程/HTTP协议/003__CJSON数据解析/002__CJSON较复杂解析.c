#include <stdio.h>
#include "cJSON.h"  // 添加cJson解析头文件

int main(int argc, char const *argv[])
{
     // 0、打印cJson的版本
    printf("cJson Version = %s\n", cJSON_Version());

    // 1、设计一个json数据
    char *json_str = "{\"name\":\"zhangsan\",\"age\":18,\"address\":{\"city\":\"beijing\",\"zipcode\":100000}}";  // \是转义字符，让"号单纯表示这个符号，而非字符串标识

    // 2、解析json数据(获取大对象)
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

    // 2、获取小对象
    cJSON *small_obj = cJSON_GetObjectItem(json_obj, "address");

    // 3、获取小对象里中的city对应的beijing
    cJSON *value = cJSON_GetObjectItem(small_obj, "city");
    // 转换成字符串打印
    char *str = cJSON_GetStringValue(value);
    printf("city = %s\n", str);

    value = cJSON_GetObjectItem(small_obj, "zipcode");
    // 转换成数值打印
    double num  = cJSON_GetNumberValue(value);
    printf("zipcode = %0.1f\n", num);

    // 4、销毁json对象
    cJSON_Delete(json_obj);

}
