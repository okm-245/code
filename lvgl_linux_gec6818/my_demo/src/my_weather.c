#include "my_weather.h"

const lv_img_dsc_t duoyun;
const lv_img_dsc_t dayu;
const lv_img_dsc_t leizhengyu;
const lv_img_dsc_t sun;
const lv_img_dsc_t xiaoyu;
const lv_img_dsc_t ying;
const lv_img_dsc_t zhongyu;
struct data
{
    char date[50];
    char temperature[50];
    char weather[50];
    char manner[50];
    char pm[50];
};

typedef struct {
    const char *weather_description;
    const void *image_declaration;
} WeatherImagePair;

WeatherImagePair weatherimg[] = 
{
    {"多云", &duoyun},
    {"大雨", &dayu},
    {"雷阵雨", &leizhengyu},
    {"晴", &sun},
    {"小雨", &xiaoyu},
    {"阴",&ying},
    {"中雨", &zhongyu},
    
};

LV_IMG_DECLARE(duoyun);
LV_IMG_DECLARE(dayu);
LV_IMG_DECLARE(leizhengyu);
LV_IMG_DECLARE(duoyun);
LV_IMG_DECLARE(sun);
LV_IMG_DECLARE(ying);
LV_IMG_DECLARE(zhongyu);

 
// 定义未来6天的天气
struct data day[6];

#include "my_weather.h"

static const char *getenv_default(const char *name, const char *dflt)
{
    return getenv(name) ?: dflt;
}

// #if LV_USE_LINUX_FBDEV
// 初始化linux的显示器设备
// static void lv_linux_disp_init(void)
// {
//     const char * device = getenv_default("LV_LINUX_FBDEV_DEVICE", "/dev/fb0");
//     lv_display_t * disp = lv_linux_fbdev_create();

//     lv_linux_fbdev_set_file(disp, device);
// }

// // 初始化linux的触摸屏设备
// static void lv_linux_touch_init(void)
// {
//     // 创建触摸屏设备 (需要根据实际情况修改设备路径)
//     lv_indev_t * touch = lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event0");
//     // 校准屏幕设备 ,根据 自己屏幕滑动的坐标范围修改
//     lv_evdev_set_calibration(touch, 0, 0, 1024, 600);
// }

//  #elif LV_USE_LINUX_DRM
// static void lv_linux_disp_init(void)
// {
//     const char * device = getenv_default("LV_LINUX_DRM_CARD", "/dev/dri/card0");
//     lv_display_t * disp = lv_linux_drm_create();

//     lv_linux_drm_set_file(disp, device, -1);
// }
// #elif LV_USE_SDL
// static void lv_linux_disp_init(void)
// {
//     const int width  = atoi(getenv("LV_SDL_VIDEO_WIDTH") ?: "800");
//     const int height = atoi(getenv("LV_SDL_VIDEO_HEIGHT") ?: "480");

//     lv_sdl_window_create(width, height);
// }

// static void lv_linux_sdl_input_init(void)
// {
//     // // 创建SDL鼠标设备
//     lv_sdl_mouse_create();
//     // // 创建SDL鼠标滚轮设备
//     lv_sdl_mousewheel_create();
// }
// #endif

LV_FONT_DECLARE(mychinesefont_12);
LV_FONT_DECLARE(mychinesefont_24);
LV_FONT_DECLARE(mychinesefont_32);
LV_FONT_DECLARE(mychinesefont_64);



// 获取天气
static void get_weather(char *city, char *city_addr, char *date_h, char *date_day)
{
    // 清空天气数组
    memset(day, 0, sizeof(day));

    // 三步握手与服务器建立链接
    int tcp_socket = socket(AF_INET, SOCK_STREAM, 0);

    // 设置服务器地址 183.136.132.78:80
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr("183.136.132.78");

    // 连接服务器
    if (connect(tcp_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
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
    char *p = strstr(response, "{");
    // http 去尾
    char *q = response;
    while (*q != '\0')
    {
        q++;
    }
    // 从末尾找 }
    while (*q != '}')
        q--;
    q[1] = '\0';

    // 赋值处理后的数据包
    strcpy(json_data, p);
    printf("------处理后的数据包------\n");
    printf("%s\n", json_data);

    // 解析json数据包
    cJSON *root = cJSON_Parse(json_data);
    if (root == NULL)
    {

        printf("json 解析失败: %s\n", cJSON_GetErrorPtr());
        exit(0);
    }

    // 获取城市
    cJSON *_city = cJSON_GetObjectItem(root, "city");
    strcpy(city_addr, cJSON_GetStringValue(_city));

    cJSON *_date_h = cJSON_GetObjectItem(root, "date_h");
    strcpy(date_h, cJSON_GetStringValue(_date_h));

    cJSON *_date_day = cJSON_GetObjectItem(root, "date_day");
    strcpy(date_day, cJSON_GetStringValue(_date_day));

    // 获取未来6天的天气
    cJSON *data_arry = cJSON_GetObjectItem(root, "data");

    for (int i = 0; i < cJSON_GetArraySize(data_arry); i++)
    {
        // 获取数组项
        cJSON *data = cJSON_GetArrayItem(data_arry, i);

        strcpy(day[i].date, cJSON_GetObjectItem(data, "date")->valuestring);
        strcpy(day[i].temperature, cJSON_GetObjectItem(data, "temperature")->valuestring);
        strcpy(day[i].weather, cJSON_GetObjectItem(data, "weather")->valuestring);
        strcpy(day[i].manner, cJSON_GetObjectItem(data, "manner")->valuestring);
        strcpy(day[i].pm, cJSON_GetObjectItem(data, "pm")->valuestring);
    }

    // 关闭socket
    close(tcp_socket);
}

void show_weather(char *city_addr, char *date_h, char *date_day)
{
    // 创建显示当天天气的对象
    lv_obj_t *weather_today = lv_obj_create(lv_scr_act());
    lv_obj_set_size(weather_today, 800, 240);
    lv_obj_set_style_bg_color(weather_today, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(weather_today, LV_OPA_TRANSP, 0);

    // 创建一个城市标签
    lv_obj_t *city_label = lv_label_create(weather_today);
    lv_obj_set_style_text_font(city_label, &lv_font_simsun_16_cjk, 0);
    // 设置城市标签的大小
    lv_obj_set_size(city_label, 200, 50);
    // 设置中文字体
    lv_label_set_text(city_label, city_addr);
    lv_obj_align(city_label, LV_ALIGN_TOP_LEFT, 10, 10);

    // 创建天气图标
    lv_obj_t *img;
    img = lv_img_create(weather_today);
    // 设置天气图标的大小
     lv_obj_set_size(img, 80, 50);
     lv_img_set_zoom(img, 512);//缩放

    // 根据天气信息设置图标
    const char *currentWeather = day[0].weather;
    for (int i = 0; i < sizeof(weatherimg) / sizeof(WeatherImagePair); i++)
    {
        if (strstr(currentWeather, weatherimg[i].weather_description) != NULL)
        {
            lv_img_set_src(img, weatherimg[i].image_declaration); // 图片显示
            
            break;
        }
    }
    
    // 设置图标图标的位置
    lv_obj_align_to(img, city_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 0);

    // 显示当天温度大标签
    lv_obj_t *temp_label = lv_label_create(weather_today);
    // 设置字体大小
    lv_obj_set_style_text_font(temp_label, &lv_font_simsun_16_cjk, 0);
    lv_label_set_text(temp_label, &day[0].temperature[3]);
    // 设置中文字体
    lv_obj_set_size(temp_label, 200, 150);
    // 设置图标图标的位置
    lv_obj_align_to(temp_label, img, LV_ALIGN_OUT_RIGHT_MID, 0, 0);

    // 创建时间日期标签
    lv_obj_t *time_label = lv_label_create(weather_today);
    // 设置字体大小
    lv_obj_set_style_text_font(time_label, &lv_font_simsun_16_cjk, 0);

    // 设置内容
    char time[1024] = {0};
    sprintf(time, "%s %s", date_day, date_h);
    lv_label_set_text(time_label, time);
    // 放入底部
    lv_obj_align(time_label, LV_ALIGN_BOTTOM_LEFT, 0, -10);
}

// 显示未来的天气
void show_Future()
{
    lv_obj_t *cont_row = lv_obj_create(lv_scr_act());

    lv_obj_set_size(cont_row, 800, 240);
    // 设置对齐规则
    lv_obj_align(cont_row, LV_ALIGN_TOP_MID, 0, 5);
    // 💯设置对象为 👉 LV_FLEX_FLOW_ROW 水平布局
    lv_obj_set_flex_flow(cont_row, LV_FLEX_FLOW_ROW);
    // 设置为透明属性
    lv_obj_set_style_bg_color(cont_row, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(cont_row, LV_OPA_TRANSP, 0);
    // 放入底部
    lv_obj_align(cont_row, LV_ALIGN_BOTTOM_MID, 0, 0);

    // 循环显示未来的天气
    for (int i = 0; i < 6; i++)
    {

        // 创建一个每天的小对象
        lv_obj_t *cont_day = lv_obj_create(cont_row);
        lv_obj_set_size(cont_day, 120, 200);
        // LV_FLEX_FLOW_COLUMN 垂直布局
        lv_obj_set_flex_flow(cont_day, LV_FLEX_FLOW_COLUMN);
        // 添加标签对象
        lv_obj_t *day_label = lv_label_create(cont_day); // 日期
        lv_obj_set_style_text_font(day_label, &lv_font_simsun_16_cjk, 0);
        lv_obj_t *image = lv_img_create(cont_day);  // 图标
        lv_obj_t *temp = lv_label_create(cont_day); // 温度
        lv_obj_set_style_text_font(temp, &lv_font_simsun_16_cjk, 0);
        lv_obj_t *pm = lv_label_create(cont_day); // 空气质量
        lv_obj_set_style_text_font(pm, &lv_font_simsun_16_cjk, 0);

        // 设置标签内容
        lv_label_set_text(day_label, day[i].date); // 日期

        // 根据天气信息设置图标
        const char *futureWeather = day[i].weather;
        for (int j = 0; j < sizeof(weatherimg) / sizeof(WeatherImagePair); j++)
        {
            if (strstr(futureWeather, weatherimg[j].weather_description) != NULL)
            {
                lv_img_set_src(image, weatherimg[j].image_declaration);
                break;
            }
        } // 图标
        lv_label_set_text(temp, day[i].temperature); // 温度
        lv_label_set_text(pm, day[i].pm);            // 空气质量
    }
}
int my_weather(void)
{

    //     // 初始化LVGL核心部件
    //     lv_init();

    //     /*初始化linux显示设备*/
    //     lv_linux_disp_init();

    // #if LV_USE_LINUX_FBDEV
    //     lv_linux_touch_init();
    // #elif LV_USE_SDL
    //     lv_linux_sdl_input_init();
    // #endif

    // 获取天气
    char city_addr[100] = {0};
    char date_h[100] = {0};
    char date_day[100] = {0};
    get_weather("北京", city_addr, date_h, date_day);

    // 打印测试
    printf("city_addr:%s\n", city_addr);
    printf("date_h:%s\n", date_h);
    printf("date_day:%s\n", date_day);

    for (int i = 0; i < 6; i++)
    {
        printf("day[%d].date:%s\n", i, day[i].date);
        printf("day[%d].temperature:%s\n", i, day[i].temperature);
        printf("day[%d].weather:%s\n", i, day[i].weather);
        printf("day[%d].manner:%s\n", i, day[i].manner);
        printf("day[%d].pm:%s\n", i, day[i].pm);
    }

    lv_obj_t *img2 = lv_img_create(lv_scr_act());
    lv_obj_set_size(img2, 800, 480);
    lv_img_set_src(img2, "S:/tmp/weather/pic//1background.bmp");
    lv_obj_align(img2, LV_ALIGN_CENTER, 0, 0);

    show_weather(city_addr, date_h, date_day);
    show_Future();

    /*Handle LVGL tasks  */
    // while(1) {

    //     lv_timer_handler();
    //     usleep(5000);
    // }
    return 0;
}
