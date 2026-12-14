#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include "cJSON.h"

struct data
{
    char date[50];
    char temperature[50];
    char weather[50];
    char manner[50];
    char pm[50];
};

// 定义未来6天的天气
struct data day[6];

// 获取天气
static void get_weather(char * city, char * city_addr, char * date_h, char * date_day)
{
    // 清空天气数组
    memset(day, 0, sizeof(day));

    // 三步握手与服务器建立链接
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

    // 设置服务器地址 183.136.132.78:80
    struct sockaddr_in server_addr;
    server_addr.sin_family      = AF_INET;
    server_addr.sin_port        = htons(80);
    server_addr.sin_addr.s_addr = inet_addr("183.136.132.78");

    // 连接服务器
    if(connect(tcp_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("connect error\n");
        exit(0);
    }

    // http://www.apii.cn/api/weather/?city=%E5%8C%97%E4%BA%AC
    char request[1024] = {0};
    sprintf(request, "GET /api/weather/?city=%s HTTP/1.1\r\nHost:www.apii.cn\r\n\r\n", city);
    // 发送请求
    write(tcp_socket, request, strlen(request));

    // 接收响应
    char response[4096] = {0};
    read(tcp_socket, response, sizeof(response));

    // 提取json 数据包
    char json_data[4096] = {0};

    // http去头
    char * p = strstr(response, "{");
	
    // http 去尾
    char * q = response;
    while(*q != '\0') {
        q++;
    }
    // 从末尾找 }
    while(*q != '}') q--;
    q[1] = '\0';

    // 赋值处理后的数据包
    strcpy(json_data, p);
    printf("------处理后的数据包------\n");
    printf("%s\n", json_data);

    // 解析json数据包
    cJSON * root = cJSON_Parse(json_data);
    if(root == NULL) {

        printf("json 解析失败: %s\n", cJSON_GetErrorPtr());
        exit(0);
    }

    // 获取城市
    cJSON * _city = cJSON_GetObjectItem(root, "city");
    strcpy(city_addr, cJSON_GetStringValue(_city));

    cJSON * _date_h = cJSON_GetObjectItem(root, "date_h");
    strcpy(date_h, cJSON_GetStringValue(_date_h));

    cJSON * _date_day = cJSON_GetObjectItem(root, "date_day");
    strcpy(date_day, cJSON_GetStringValue(_date_day));

    // 获取未来6天的天气
    cJSON * data_arry = cJSON_GetObjectItem(root, "data");

    for(int i = 0; i < cJSON_GetArraySize(data_arry); i++) 
	{
        // 获取数组项
        cJSON * data = cJSON_GetArrayItem(data_arry, i);

        strcpy(day[i].date, cJSON_GetObjectItem(data, "date")->valuestring);
        strcpy(day[i].temperature, cJSON_GetObjectItem(data, "temperature")->valuestring);
        strcpy(day[i].weather, cJSON_GetObjectItem(data, "weather")->valuestring);
        strcpy(day[i].manner, cJSON_GetObjectItem(data, "manner")->valuestring);
        strcpy(day[i].pm, cJSON_GetObjectItem(data, "pm")->valuestring);
    }

    // 关闭socket
    close(tcp_socket);
}


int main(void)
{
	// 获取天气
    char city_addr[100] = {0};
    char date_h[100]    = {0};
    char date_day[100]  = {0};
    get_weather("北京", city_addr, date_h, date_day);

    // 打印测试
    printf("city_addr:%s\n", city_addr);
    printf("date_h:%s\n", date_h);
    printf("date_day:%s\n", date_day);
	
	for(int i = 0; i < 6; i++) 
	{
        printf("day[%d].date:%s\n", i, day[i].date);
        printf("day[%d].temperature:%s\n", i, day[i].temperature);
        printf("day[%d].weather:%s\n", i, day[i].weather);
        printf("day[%d].manner:%s\n", i, day[i].manner);
        printf("day[%d].pm:%s\n", i, day[i].pm);
    }
}