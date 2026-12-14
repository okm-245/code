#include "my_vm.h"
#include "mplayer.h"

// #include "lv_gui_password_keyboard.h"

#define DISP_BUF_SIZE (480 * 800)
#define LOGIN_USER1 "okm" // 用户名
#define LOGIN_USER2 "OKM"
#define LOGIN_PASSWORD "123" // 密码

struct sockaddr_in serverAddr; // 服务器
struct sockaddr_in clientAddr; // 客户端
int sockfd;
char *wepay = "使用微信付款";
char *apay = "使用支付宝付款";
static const char *btns[] = {"关闭", ""}; // 消息框关闭的按钮
lv_obj_t *usern;                          // 用户名框
lv_obj_t *passw;                          // 密码框
lv_obj_t *search;                         // 搜索框
lv_obj_t *change_price_textarea;
lv_timer_t *carousel_timer;
 struct link_node *head;
LV_IMG_DECLARE(fenda);
LV_IMG_DECLARE(xuebi);
LV_IMG_DECLARE(kele);
LV_IMG_DECLARE(shupian);
LV_IMG_DECLARE(mozhua);
LV_IMG_DECLARE(chapai);
LV_IMG_DECLARE(wahaha);
LV_IMG_DECLARE(maidong);
LV_IMG_DECLARE(guolicheng);
LV_IMG_DECLARE(asamu);
LV_IMG_DECLARE(binghongcha);

// char *path[] = {
//     "S:/tmp/pic_1/fenda.jpg",
//     "S:/tmp/pic_1/xuebi.jpg",
//     "S:/tmp/pic_1/kele.jpg",
//     "S:/tmp/pic_1/shupian.jpg",
//     "S:/tmp/pic_1/mozhua.jpg",
//     "S:/tmp/pic_1/chapai.jpg",
//     "S:/tmp/pic_1/maidong.jpg",
//     };
// char *path[] = {
//     "&fenda",
//     "&xuebi",
//     "&kele",
//     "&shupian",
//     "&mozhua",
//     "&chapai",
//     "&maidong",
//     };
typedef struct {
    const char *chat;
    const void *image;
} path;
path ppath[] = {
    {"芬达",&fenda},
    { "雪碧",&xuebi},
    { "可乐",&kele},
    { "薯片",&shupian},
    {"茶兀",&chapai},
    {"脉动",&maidong},
    {"魔爪",&mozhua},
    {"娃哈哈",&wahaha},
    {"果粒橙",&guolicheng},
    {"阿萨姆",&asamu},
    {"冰红茶",&binghongcha},

    };


// 节点结构体
struct link_node
{
    char jpgpath[128]; // 存放图片路径名
    char cname[64];    // 中文商品名
    char name[32];     // 英文商品名
    float price;       // 商品价格
    int number;        // 商品数量

    struct link_node *next; // 用来存放下一个节点
    struct link_node *prve; // 用来存放上一个节点
};

// 大结构体存放一个商品信息的节点与购买的数量
struct buy_info
{
    struct link_node *node; // 商品节点
    int sum_goods;          // 总购买数量
};

void lvgl_tab(lv_event_t *e);
// static void lvgl_tab_event(lv_event_t *e);
static void ta_event_cb(lv_event_t *e);
static void Root_login(lv_event_t *e);//管理员界面
void decide_buy(lv_event_t *e);//确认购买
void goods_info(void);//商品链表信息存储初始化
void root_goods(lv_event_t *e);//管理员商品管理页面
void manageup_goods(lv_event_t *e);// 管理员商品上架管理页面
static void login_btn_event_cb(lv_event_t *e);//管理员登录按钮回调函数
void goods_add(lv_event_t *e);//商品增加
void goods_redu(lv_event_t *e);//商品减少
void goods_Choose(lv_event_t *e);//商品选择
void Advertisement(void);//开屏广告
void manage_goods(lv_event_t *e);//管理员商品加减页面
void manage_add(lv_event_t *e);//管理员加商品
void manage_redu(lv_event_t *e);//管理员减商品
void wechat_success(lv_event_t *e);//微信支付成功
void alipay_success(lv_event_t *e);//支付宝支付成功
void search_box(void);//搜索框加键盘
void search_goods(lv_event_t *e);//搜索
void goods_search_Choose(struct link_node *node);//商品选择
void chack_search(lv_event_t *e);//点击搜索框
void enter_change(lv_event_t *e);//确认修改价格
void change_price(lv_event_t *e);//修改商品价格
void update_goods(lv_event_t *e);//更新商品信息，将信息存入文件
void up_goods(lv_event_t *e);// 上架商品信息，将信息存入文件
void delete_goods(lv_event_t *e);//删除商品
void *recv_data(void *arg);//客户端接受数据


// 申请一个新的节点
struct link_node *request_link_node(void)
{
    struct link_node *new_node;

    new_node = malloc(sizeof(struct link_node)); // 申请内存
    if (new_node == NULL)                        // 判断链表节点是否申请成功
    {
        perror("申请节点失败\n");
        return NULL;
    }

    new_node->next = new_node;
    new_node->prve = new_node;

    return new_node;
}

// 插入到指定节点的前面
void insert_node_to_list_tail(struct link_node *head, struct link_node *node)
{
    node->prve = head->prve;
    node->next = head;

    head->prve->next = node;
    head->prve = node;
}

// 删除节点
int remove_link_node(struct link_node *head_node, struct link_node *del_node)
{
    struct link_node *pos, *npos;

    for (pos = head_node, npos = pos->next; npos != head_node; pos = npos, npos = npos->next)
    {
        if (strcmp(npos->name, del_node->name) == 0)
        {
            pos->next = npos->next;
            npos->next->prve = pos;

            npos->next = npos;
            npos->prve = npos;
            break;
        }
    }

    free(npos);
    return 0;
}

// 商品链表信息存储初始化
void goods_info(void)
{
    int c;
    struct link_node *new_node;
    new_node = request_link_node();
    FILE *fp;
    fp = fopen("goods.txt", "r");
    if (fp == NULL)
    {
        perror("open fail1");
        return;
    }
    while (1)
    {
        new_node = request_link_node();
        if (c == EOF && feof(fp))
        {
            break;
        }
        fscanf(fp, "%s %s %s %f %d", new_node->jpgpath, new_node->cname, new_node->name, &new_node->price, &new_node->number);

        c = fgetc(fp);
        if (c == EOF && feof(fp))
        {
            break;
        }

        insert_node_to_list_tail(head, new_node);
    }

    fclose(fp);
}

/*管理员登录有关函数*/
// 键盘回调函数
static void ta_event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *ta = lv_event_get_target(e);
    lv_obj_t *kb = lv_event_get_user_data(e);
    if (code == LV_EVENT_FOCUSED)
    {
        lv_keyboard_set_textarea(kb, ta);
        lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }

    if (code == LV_EVENT_DEFOCUSED)
    {
        lv_keyboard_set_textarea(kb, NULL);
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

// 删除商品
void delete_goods(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    struct link_node *del_node, *p;
    del_node = e->user_data;

    remove_link_node(head, del_node);


    FILE *fp;
    fp = fopen("goods.txt", "w+");
    if (fp == NULL)
    {
        perror("open fail2");
        return;
    }
   
    p = head->next;

    for (p; p != head; p = p->next)
    {
        fprintf(fp, "%s %s %s %f %d\n", p->jpgpath, p->cname, p->name, p->price, p->number);
        // 添加一些打印语句
        printf("Writing data for node: %s\n", p->name);
    }

    fclose(fp);
   

    // 删除成功消息框
    lv_obj_t *deletebox = lv_msgbox_create(lv_scr_act(), "下架", "下架成功", btns, false);
    lv_obj_add_style(deletebox, &style1, 0);
    lv_obj_add_event_cb(deletebox, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(deletebox);
}

// 更新商品信息，将信息存入文件
void update_goods(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    FILE *fp;
    fp = fopen("goods.txt", "w+");
    if (fp == NULL)
    {
        perror("open fail3");
        return;
    }

    struct link_node *p;
    p = head->next;

    // 遍历链表，将数据存入文件
    for (p; p != head; p = p->next)
    {
        fprintf(fp, "%s %s %s %f %d\n", p->jpgpath, p->cname, p->name, p->price, p->number);
        // 添加打印信息
        printf("Saving data for item: %s\n", p->name);
    }

    printf("update success\n");

    fclose(fp);

    // 消息弹窗
    lv_obj_t *updatebox2 = lv_msgbox_create(lv_scr_act(), "更新商品", "更新商品信息成功", btns, false);
    lv_obj_add_style(updatebox2, &style1, 0);
    lv_obj_add_event_cb(updatebox2, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(updatebox2);
}


// 确认修改价格
void enter_change(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    struct link_node *p;
    p = e->user_data;
    char *pEnd;
    float new;
    const char *new_price = lv_textarea_get_text(change_price_textarea); // 获取价格
    new = strtod(new_price, &pEnd);
    p->price = new;
    lv_obj_t *changebox1 = lv_msgbox_create(lv_scr_act(), "更改价格", "更改商品价格成功", btns, false);
    lv_obj_add_style(changebox1, &style1, 0);
    lv_obj_add_event_cb(changebox1, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(changebox1);
}

// 修改商品价格
void change_price(lv_event_t *e)
{
    struct link_node *p;
    p = e->user_data;

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    lv_obj_t *srg = lv_obj_create(lv_scr_act());
    lv_obj_set_style_bg_color(srg, lv_color_hex(0xFFFFFF), 0); // 白色
    lv_obj_set_size(srg, 800, 480);
    lv_obj_set_pos(srg, 0, 0);

    // 键盘
    lv_obj_t *changekb = lv_keyboard_create(lv_scr_act());
    lv_keyboard_set_mode(changekb, LV_KEYBOARD_MODE_NUMBER); // 设为数字模式
    // 创建修改文本框
    change_price_textarea = lv_textarea_create(lv_scr_act());
    lv_obj_align(change_price_textarea, LV_ALIGN_CENTER, 0, -90);
    lv_obj_add_event_cb(change_price_textarea, ta_event_cb, LV_EVENT_ALL, changekb);
    lv_textarea_set_placeholder_text(change_price_textarea, "price");
    lv_textarea_set_one_line(change_price_textarea, true); // 设置单行模式
    lv_obj_set_size(change_price_textarea, 200, 50);

    // 确认按钮
    lv_obj_t *change_price_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(change_price_btn, 80, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_CENTER, 150, -90);
    lv_obj_t *change_price_label = lv_label_create(change_price_btn);
    lv_label_set_text(change_price_label, "enter");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);

    // 返回按钮
    lv_obj_t *btn_back = lv_btn_create(lv_scr_act()); // 返回
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t *back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    // 回调函数
    lv_obj_add_event_cb(btn_back, manage_goods, LV_EVENT_SHORT_CLICKED, p);         // 返回
    lv_obj_add_event_cb(change_price_btn, enter_change, LV_EVENT_SHORT_CLICKED, p); // 确认购买
}

// 管理员加商品
void manage_add(lv_event_t *e)
{
    struct link_node *p;
    p = e->user_data;
    p->number++;

    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    /*选项卡列表*/
    lv_obj_t *tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0); // 创建选项卡并规定标签方向（为顶部）
    lv_obj_set_size(tabview, 800, 480);                       // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); // 背景颜色

    // 加一个选项卡标签Tab1,不显示
    lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");

    // 定义一个部件，在部件里显示图片，按钮等
    lv_obj_t *temp = lv_obj_create(tab1);
    lv_obj_set_size(temp, 350, 350);
    lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
    lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

    // 修改商品价格按钮
    lv_obj_t *change_price_btn = lv_btn_create(tab1);
    lv_obj_set_size(change_price_btn, 100, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
    lv_obj_t *change_price_label = lv_label_create(change_price_btn);
    lv_obj_add_style(change_price_label, &style1, 0);
    lv_label_set_text(change_price_label, "修改价格");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

    // 删除商品按钮
    lv_obj_t *delete_btn = lv_btn_create(tab1);
    lv_obj_set_size(delete_btn, 100, 80);
    lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t *delete_label = lv_label_create(delete_btn);
    lv_obj_add_style(delete_label, &style1, 0);
    lv_label_set_text(delete_label, "删除商品");
    lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_goods, LV_EVENT_SHORT_CLICKED, p);

    lv_obj_t *add_num = lv_btn_create(temp);        // 加按钮
    lv_obj_t *sub_num = lv_btn_create(temp);        // 减按钮
    lv_obj_t *btn_back = lv_btn_create(temp);       // 返回
    lv_obj_t *img_picture = lv_img_create(temp);    // 商品图片
    lv_obj_t *label_price = lv_label_create(temp);  // 商品价格
    lv_obj_t *label_name = lv_label_create(temp);   // 商品名
    lv_obj_t *label_Margin = lv_label_create(temp); // 余量

   //lv_img_set_src(img_picture, p->jpgpath); // 商品图片
     for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp( p->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);
   

    char buf[128] = {"\0"};
    // sprintf(buf, "%d", p->number); // 商品余量
    // lv_label_set_text(label_Margin, buf);
    // lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);
    sprintf(buf, "余量:%d", p->number); // 商品余量
    lv_label_set_text(label_Margin, buf);
    lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
    lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);

    // 显示标签--商品信息
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, p->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

    sprintf(buf, "$%.1f", p->price); // 商品价格
    lv_label_set_text(label_price, buf);
    lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 90);
    

    // 加按钮
    lv_obj_set_size(add_num, 50, 50);
    lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t *add_label = lv_label_create(add_num); // 按钮标签
    lv_label_set_text(add_label, LV_SYMBOL_PLUS);
    lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

    // 减按钮
    lv_obj_set_size(sub_num, 50, 50);
    lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_t *sub_label = lv_label_create(sub_num); // 按钮标签
    lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
    lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

    // 返回按钮
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t *back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);     // 加商品
    lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);    // 减商品
    lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL); // 返回

    lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);
}

// 管理员减商品
void manage_redu(lv_event_t *e)
{
    struct link_node *p;
    p = e->user_data;
    if (p->number == 0)
    {
        return;
    }
    p->number--;

    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    /*选项卡列表*/
    lv_obj_t *tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);
    lv_obj_set_size(tabview, 800, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); // 颜色

    // 加一个标签选项卡Tab1,不显示
    lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");

    lv_obj_t *temp = lv_obj_create(tab1);
    lv_obj_set_size(temp, 350, 350);
    lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
    lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

    // 修改商品价格按钮
    lv_obj_t *change_price_btn = lv_btn_create(tab1);
    lv_obj_set_size(change_price_btn, 100, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
    lv_obj_t *change_price_label = lv_label_create(change_price_btn);
    lv_obj_add_style(change_price_label, &style1, 0);
    lv_label_set_text(change_price_label, "修改价格");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

    // 删除商品按钮
    lv_obj_t *delete_btn = lv_btn_create(tab1);
    lv_obj_set_size(delete_btn, 100, 80);
    lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t *delete_label = lv_label_create(delete_btn);
    lv_obj_add_style(delete_label, &style1, 0);
    lv_label_set_text(delete_label, "删除商品");
    lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_goods, LV_EVENT_SHORT_CLICKED, p);

    lv_obj_t *add_num = lv_btn_create(temp);        // 加按钮
    lv_obj_t *sub_num = lv_btn_create(temp);        // 减按钮
    lv_obj_t *btn_back = lv_btn_create(temp);       // 返回
    lv_obj_t *img_picture = lv_img_create(temp);    // 商品图片
    lv_obj_t *label_price = lv_label_create(temp);  // 商品价格
    lv_obj_t *label_name = lv_label_create(temp);   // 商品名
    lv_obj_t *label_Margin = lv_label_create(temp); // 余量

   //lv_img_set_src(img_picture, p->jpgpath); // 商品图片
     for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp( p->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    char buf[128] = {"\0"};
    // sprintf(buf, "%d", p->number); // 商品余量
    // lv_label_set_text(label_Margin, buf);
    // lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 90);
    sprintf(buf, "余量:%d", p->number); // 商品余量
        lv_label_set_text(label_Margin, buf);
        lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
        lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);

    // 显示标签--商品信息
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, p->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

    sprintf(buf, "$%.1f", p->price); // 商品价格
    lv_label_set_text(label_price, buf);
    lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 70);

    // 加按钮
    lv_obj_set_size(add_num, 50, 50);
    lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);

    lv_obj_t *add_label = lv_label_create(add_num);
    lv_label_set_text(add_label, LV_SYMBOL_PLUS);
    lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

    // 减按钮
    lv_obj_set_size(sub_num, 50, 50);
    lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);

    lv_obj_t *sub_label = lv_label_create(sub_num);
    lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
    lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

    // 返回按钮
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t *back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);     // 加商品
    lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);    // 减商品
    lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL); // 减商品

    lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);
}

// 管理员商品加减页面
void manage_goods(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    struct link_node *p;
    p = e->user_data;

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    /*选项卡列表*/
    lv_obj_t *tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);
    lv_obj_set_size(tabview, 800, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); // 颜色

    // 加一个标签选项卡Tab1,不显示
    lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");
    // lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP); // 布局

    lv_obj_t *temp = lv_obj_create(tab1);
    lv_obj_set_size(temp, 350, 350);
    lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
    lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

    // 修改商品价格按钮
    lv_obj_t *change_price_btn = lv_btn_create(tab1);
    lv_obj_set_size(change_price_btn, 100, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
    lv_obj_t *change_price_label = lv_label_create(change_price_btn);
    lv_obj_add_style(change_price_label, &style1, 0);
    lv_label_set_text(change_price_label, "修改价格");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

    // 删除商品按钮
    lv_obj_t *delete_btn = lv_btn_create(tab1);
    lv_obj_set_size(delete_btn, 100, 80);
    lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t *delete_label = lv_label_create(delete_btn);
    lv_obj_add_style(delete_label, &style1, 0);
    lv_label_set_text(delete_label, "删除商品");
    lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_goods, LV_EVENT_SHORT_CLICKED, p);

    lv_obj_t *add_num = lv_btn_create(temp);        // 加按钮
    lv_obj_t *sub_num = lv_btn_create(temp);        // 减按钮
    lv_obj_t *btn_back = lv_btn_create(temp);       // 返回
    lv_obj_t *img_picture = lv_img_create(temp);    // 商品图片
    lv_obj_t *label_price = lv_label_create(temp);  // 商品价格
    lv_obj_t *label_name = lv_label_create(temp);   // 商品名
    lv_obj_t *label_Margin = lv_label_create(temp); // 余量

   //lv_img_set_src(img_picture, p->jpgpath); // 商品图片
     for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp( p->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    char buf[128] = {"\0"};
    // sprintf(buf, "%d", p->number); // 商品余量
    // lv_label_set_text(label_Margin, buf);
    // lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);
    sprintf(buf, "余量:%d", p->number); // 商品余量
        lv_label_set_text(label_Margin, buf);
        lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
        lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);

    // 显示标签--商品信息
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, p->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

    sprintf(buf, "$%.1f", p->price); // 商品价格
    lv_label_set_text(label_price, buf);
    lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 90);

    // 加按钮
    lv_obj_set_size(add_num, 50, 50);
    lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);

    lv_obj_t *add_label = lv_label_create(add_num);
    lv_label_set_text(add_label, LV_SYMBOL_PLUS);
    lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

    // 减按钮
    lv_obj_set_size(sub_num, 50, 50);
    lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);

    lv_obj_t *sub_label = lv_label_create(sub_num);
    lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
    lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

    // 返回按钮
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t *back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);     // 加商品
    lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);    // 减商品
    lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL); // 返回

    lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);
}

// // 定义全局变量表示弹窗
// static lv_obj_t *popup;

// void confirm_callback(lv_event_t *e) {
//     struct link_node *p = (struct link_node *)lv_event_get_user_data(e);
//     // 更新商品信息到文件
//     FILE *fp;
//     fp = fopen("goods.txt", "w");
//     if (fp == NULL) {
//         perror("Error opening file");
//         return;
//     }
//     struct link_node *temp = head->next;
//     while (temp!= NULL) {
//         if (temp == p) {
//             fprintf(fp, "%s %.1f %d\n", temp->cname, temp->price, temp->number);
//         } else {
//             fprintf(fp, "%s %.1f %d\n", temp->cname, temp->price, temp->number);
//         }
//         temp = temp->next;
//     }
//     fclose(fp);
//     // 关闭弹窗
//     lv_obj_del(popup);
// }

// void manageup_goods(lv_event_t *e) 
// {
//     /*创建一个字体*/
//     static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
//     /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
//     info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
//     info.weight = 16;                  // 字号
//     info.style = FT_FONT_STYLE_NORMAL; // 字体风格
//     info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
//     // 初始化
//     if (!lv_ft_font_init(&info))
//     {
//         LV_LOG_ERROR("creat.");
//     }
//     /*将上面字体添加到下面的lvgl样式对象中*/
//     static lv_style_t style1;
//     lv_style_init(&style1);
//     lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
//     lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
//     lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
//     lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

//     struct link_node *p;
//     p = e->user_data;

//     lv_obj_clean(lv_scr_act()); // 清理屏幕
//         /*选项卡列表*/
//     lv_obj_t *tabview;
//     tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);
//     lv_obj_set_size(tabview, 800, 480); // 设置选项卡列表的大小
//     lv_obj_set_pos(tabview, 0, 0);
//     lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); // 颜色

//     // 加一个标签选项卡Tab1,不显示
//     lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");
//     // lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP); // 布局

//     lv_obj_t *temp = lv_obj_create(tab1);
//     lv_obj_set_size(temp, 350, 350);
//     lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
//     lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

//     // 修改商品价格按钮
//     lv_obj_t *change_price_btn = lv_btn_create(tab1);
//     lv_obj_set_size(change_price_btn, 100, 80);
//     lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
//     lv_obj_t *change_price_label = lv_label_create(change_price_btn);
//     lv_obj_add_style(change_price_label, &style1, 0);
//     lv_label_set_text(change_price_label, "修改价格");
//     lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
//     lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

//     // 删除商品按钮
//     lv_obj_t *delete_btn = lv_btn_create(tab1);
//     lv_obj_set_size(delete_btn, 100, 80);
//     lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
//     lv_obj_t *delete_label = lv_label_create(delete_btn);
//     lv_obj_add_style(delete_label, &style1, 0);
//     lv_label_set_text(delete_label, "上架商品");
//     lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
//     lv_obj_add_event_cb(delete_btn, confirm_callback, LV_EVENT_SHORT_CLICKED, p);
     

//     lv_obj_t *add_num = lv_btn_create(temp);        // 加按钮
//     lv_obj_t *sub_num = lv_btn_create(temp);        // 减按钮
//     lv_obj_t *btn_back = lv_btn_create(temp);       // 返回
//     lv_obj_t *img_picture = lv_img_create(temp);    // 商品图片
//     lv_obj_t *label_price = lv_label_create(temp);  // 商品价格
//     lv_obj_t *label_name = lv_label_create(temp);   // 商品名
//     lv_obj_t *label_Margin = lv_label_create(temp); // 余量

//    //lv_img_set_src(img_picture, p->jpgpath); // 商品图片
//      for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
//         {
//         if (strcmp( p->jpgpath, ppath[i].chat) == 0)
//         {
//             lv_img_set_src(img_picture, ppath[i].image);
//             break;
//         }
//         }
//     lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
//     lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

//     char buf[128] = {"\0"};
//     // sprintf(buf, "%d", p->number); // 商品余量
//     // lv_label_set_text(label_Margin, buf);
//     // lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);
//     sprintf(buf, "余量:%d", p->number); // 商品余量
//         lv_label_set_text(label_Margin, buf);
//         lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
//         lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);

//     // 显示标签--商品信息
//     lv_obj_add_style(label_name, &style1, 0);
//     lv_label_set_text(label_name, p->cname); // 商品名
//     lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

//     sprintf(buf, "$%.1f", p->price); // 商品价格
//     lv_label_set_text(label_price, buf);
//     lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 90);

//     // 加按钮
//     lv_obj_set_size(add_num, 50, 50);
//     lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);

//     lv_obj_t *add_label = lv_label_create(add_num);
//     lv_label_set_text(add_label, LV_SYMBOL_PLUS);
//     lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

//     // 减按钮
//     lv_obj_set_size(sub_num, 50, 50);
//     lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);

//     lv_obj_t *sub_label = lv_label_create(sub_num);
//     lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
//     lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

//     // 返回按钮
//     lv_obj_set_size(btn_back, 60, 50);
//     lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
//     lv_obj_t *back_label = lv_label_create(btn_back);
//     lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
//     lv_label_set_text(back_label, "back");

//     lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);     // 加商品
//     lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);    // 减商品
//     lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL); // 返回

//     lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);
   
// }


// void up_goodsfunc(lv_event_t*e) 
// {
//     /*创建一个字体*/
//     static lv_ft_info_t info;
//     info.name = "/tmp/simkai.ttf";
//     info.weight = 16;
//     info.style = FT_FONT_STYLE_NORMAL;
//     info.mem = NULL;
//     if (!lv_ft_font_init(&info)) {
//         LV_LOG_ERROR("creat.");
//     }
//     static lv_style_t style1;
//     lv_style_init(&style1);
//     lv_color_t c = lv_color_hex(0xFF000000);
//     lv_style_set_text_font(&style1, info.font);
//     lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER);
//     lv_style_set_text_color(&style1, c);

//     lv_obj_clean(lv_scr_act());

//     // 设置返回按钮相关代码省略...

//     /*选项卡列表*/
//     lv_obj_t *tabview;
//     tabview = lv_tabview_create(lv_scr_act(), LV_DIR_LEFT, 0);
//     lv_obj_set_size(tabview, 750, 480);
//     lv_obj_set_pos(tabview, 0, 0);
//     lv_obj_set_style_bg_color(tabview, lv_color_black(), 0);
//     lv_obj_set_style_bg_opa(tabview, LV_OPA_TRANSP, 0);

//     // 选项卡Tab1
//     lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");
//     lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP);

//     // 打开另一个文件读取商品信息
//     FILE *fp = fopen("upgoods.txt", "r");
//     if (fp == NULL) {
//         perror("Error opening file");
//         return;
//     }

//     char line[256];
//     while (fgets(line, sizeof(line), fp)) 
//     {
//         struct link_node *new_node = (struct link_node *)malloc(sizeof(struct link_node));
//         sscanf(line, "%s %f %d", new_node->cname, &new_node->price, &new_node->number);

//         lv_obj_t *temp = lv_obj_create(tab1);
//         lv_obj_set_size(temp, 160, 260);
//         lv_obj_t *label_name = lv_label_create(temp);
//         lv_obj_t *label_price = lv_label_create(temp);
//         lv_obj_t *label_Margin = lv_label_create(temp);
//         lv_obj_t *img_picture = lv_img_create(temp);

//        // 显示标签--商品信息
//         lv_obj_add_style(label_name, &style1, 0);
//         lv_label_set_text(label_name, new_node->cname); // 商品名
//         lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

//         char buf[128] = {"\0"};
//         // sprintf(buf, "%d", p->number); // 商品余量
//         // lv_label_set_text(label_Margin, buf);
//         // lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);
//         sprintf(buf, "余量:%d", new_node->number); // 商品余量
//         lv_label_set_text(label_Margin, buf);
//         lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
//         lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);

//         sprintf(buf, "$%.1f", new_node->price); // 商品价格
//         lv_label_set_text(label_price, buf);
//         lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 90);

//        //lv_img_set_src(img_picture, p->jpgpath); // 商品图片
//         for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
//         {
//         if (strcmp( new_node->jpgpath, ppath[i].chat) == 0)
//         {
//             lv_img_set_src(img_picture, ppath[i].image);
//             break;
//         }
//         }
//         lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
//         lv_obj_set_pos(img_picture, 10, 0);

//         lv_obj_add_flag(img_picture, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击
//         lv_obj_add_event_cb(img_picture, manageup_goods, LV_EVENT_SHORT_CLICKED, new_node);
//     }

//     fclose(fp);
// }

// 管理员商品管理页面
void root_goods(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    lv_obj_clean(lv_scr_act()); // 清理屏幕
    

    LV_IMG_DECLARE(gg);
    lv_obj_t * gly = lv_img_create(lv_scr_act());
    lv_img_set_src(gly, &gg);
    lv_obj_set_size(gly, 800, 480);
    lv_obj_set_pos(gly, 0, 0); 

    // 设置返回按钮
    lv_obj_t *back_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(back_btn, 50, 50);
    lv_obj_set_pos(back_btn, 750, 0);
    lv_obj_t *btn_label = lv_label_create(back_btn);
    lv_label_set_text(btn_label, "back");
    lv_obj_align(btn_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(back_btn, lvgl_tab, LV_EVENT_SHORT_CLICKED, NULL); // 返会管理页面

    // 更新商品信息按钮
    lv_obj_t *update_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(update_btn, 50, 50);
    lv_obj_set_pos(update_btn, 750, 215);
    lv_obj_t *update_label = lv_label_create(update_btn);
    lv_label_set_text(update_label, "update");
    lv_obj_align(update_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(update_btn, update_goods, LV_EVENT_SHORT_CLICKED, NULL); // 商品信息更新到文件

    //  // 上架商品按钮
    // lv_obj_t *up_goods_btn = lv_btn_create(lv_scr_act());
    // lv_obj_set_size(up_goods_btn, 50, 50);
    // lv_obj_set_pos(up_goods_btn, 750, 175);
    // lv_obj_t *up_goods = lv_label_create(up_goods_btn);
    // lv_label_set_text(up_goods, "goods");
    // lv_obj_align(up_goods, LV_ALIGN_CENTER, 0, 0);
    // lv_obj_add_event_cb(up_goods, up_goodsfunc, LV_EVENT_SHORT_CLICKED, NULL); 
    // printf("Up goods button created at position (%d, %d) with size (%d, %d).\n", lv_obj_get_x(up_goods_btn), lv_obj_get_y(up_goods_btn), lv_obj_get_width(up_goods_btn), lv_obj_get_height(up_goods_btn));


    /*选项卡列表*/
    lv_obj_t *tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_LEFT, 0);
    lv_obj_set_size(tabview, 750, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    // lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFF7F27), 0); // 颜色
    lv_obj_set_style_bg_color(tabview, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(tabview, LV_OPA_TRANSP, 0);


    // 选项卡Tab1
    lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");
    lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP); // 弹性布局，自动帮你布局

    struct link_node *p = head->next;
    while (1)
    {
        // 先进行一次判断，没有商品就退出
        if (p == head)
        {
            printf("manage info complete\n");
            break;
        }
        lv_obj_t *temp = lv_obj_create(tab1);
        lv_obj_set_size(temp, 160, 260);                // 设置商品对象的大小
        lv_obj_t *label_name = lv_label_create(temp);   // 创建标签对象--商品名
        lv_obj_t *label_price = lv_label_create(temp);  // 创建标签对象--商品价格
        lv_obj_t *label_Margin = lv_label_create(temp); // 创建标签对象--商品余量
        lv_obj_t *img_picture = lv_img_create(temp);    // 创建标签对象--商品照片

        // 显示标签--商品信息
        lv_obj_add_style(label_name, &style1, 0);
        lv_label_set_text(label_name, p->cname); // 商品名
        lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

        char buf[128] = {"\0"};
        // sprintf(buf, "%d", p->number); // 商品余量
        // lv_label_set_text(label_Margin, buf);
        // lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);
        sprintf(buf, "余量:%d", p->number); // 商品余量
        lv_label_set_text(label_Margin, buf);
        lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
        lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);

        sprintf(buf, "$%.1f", p->price); // 商品价格
        lv_label_set_text(label_price, buf);
        lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 90);

       //lv_img_set_src(img_picture, p->jpgpath); // 商品图片
        for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp( p->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
        lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
        lv_obj_set_pos(img_picture, 10, 0);

        lv_obj_add_flag(img_picture, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击
        lv_obj_add_event_cb(img_picture, manage_goods, LV_EVENT_SHORT_CLICKED, p);

        p = p->next;
        if (p == head)
        {
            printf("manage info complete\n");
            break;
        }
    }

   

    lv_obj_clear_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE);
}

// 管理员登录按钮回调函数
static void login_btn_event_cb(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    const char *username = lv_textarea_get_text(usern); // 获取输入的电话号码  lv_textarea_get_text(textarea)
    const char *password = lv_textarea_get_text(passw); // 获取输入的密码

    if ((strcmp(username, LOGIN_USER1) == 0 || strcmp(username, LOGIN_USER2) == 0) && (strcmp(password, LOGIN_PASSWORD) == 0))
    {
        // 验证成功
        // 显示登录成功
        // 弹窗:登录成功,删除所有控件
        lv_obj_t *mbox1 = lv_msgbox_create(lv_scr_act(), "登录", "登录成功", btns, false);
        lv_obj_add_style(mbox1, &style1, 0);
        lv_obj_add_event_cb(mbox1, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
        lv_obj_center(mbox1);
    }
    else
    {
        // 验证失败,弹出提示
        // 显示登录失败
        lv_obj_t *mbox2 = lv_msgbox_create(lv_scr_act(), "失败", "登录失败\n错误的用户名或密码", btns, false);
        lv_obj_add_style(mbox2, &style1, 0);
        lv_obj_add_event_cb(mbox2, Root_login, LV_EVENT_VALUE_CHANGED, NULL);
        lv_obj_center(mbox2);
    }
}

// 管理员界面
static void Root_login(lv_event_t *e)
{
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    // 字体样式2
    static lv_ft_info_t info1; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info1.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info1.weight = 24;                  // 字号
    info1.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info1.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info1))
    {
        LV_LOG_ERROR("creat.");
    }
    static lv_style_t style2;
    lv_style_init(&style2);
    lv_color_t c1 = lv_color_hex(0xFF000000);               // 定义颜色值  黑色
    lv_style_set_text_font(&style2, info1.font);            // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style2, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style2, c1);                   // 设置该样式文本颜色

    lv_obj_clean(lv_scr_act()); // 清理屏幕
    close_timer(carousel_timer);

    // lv_obj_t *img = lv_img_create(lv_scr_act());
    // lv_obj_set_size(img, 800, 480);            // 设置大小
    // lv_obj_set_pos(img, 0, 0);                 // 位置
    // lv_img_set_src(img, "S:/tmp/pic_1/aa.jpg"); // 显示图片
    LV_IMG_DECLARE(gg1);
    lv_obj_t * img = lv_img_create(lv_scr_act());
    lv_img_set_src(img, &gg1);
    lv_obj_set_size(img, 800, 480);
    lv_obj_set_pos(img, 0, 0); 

    // 返回按钮
    lv_obj_t *btn;
    btn = lv_btn_create(lv_scr_act());
    // 同时设置部件的大小
    lv_obj_set_size(btn, 150, 70);
    // 同时设置部件的起点坐标
    lv_obj_set_pos(btn, 0, 0);
    // 设置背景的颜色
    lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF6464), LV_STATE_DEFAULT); /* 设置部件的样式 */
    lv_obj_t *label1;
    label1 = lv_label_create(btn);
    lv_label_set_text(label1, "back");
    lv_obj_set_align(label1, LV_ALIGN_CENTER); // 居中
    lv_obj_add_event_cb(btn, lvgl_tab, LV_EVENT_PRESSED, NULL);

    // 键盘
    lv_obj_t *kb = lv_keyboard_create(lv_scr_act());
    // 用户名文本框
    usern = lv_textarea_create(lv_scr_act());
    lv_obj_align(usern, LV_ALIGN_CENTER, 100, -90);
    lv_obj_add_event_cb(usern, ta_event_cb, LV_EVENT_ALL, kb);
    lv_textarea_set_placeholder_text(usern, "USERNAME");
    lv_textarea_set_one_line(usern, true); // 设置单行模式
    lv_obj_set_size(usern, 200, 50);
    // 用户名文本框标签
    lv_obj_t *nlabel = lv_label_create(lv_scr_act()); // lv_scr_act()
    lv_obj_align(nlabel, LV_ALIGN_CENTER, -60, -80);
    lv_obj_add_style(nlabel, &style2, 0);
    lv_label_set_text(nlabel, "用户名:");
    lv_obj_set_size(nlabel, 90, 50); // 设置大小

    // 密码文本框
    passw = lv_textarea_create(lv_scr_act());
    lv_obj_align(passw, LV_ALIGN_CENTER, 100, -30);
    lv_obj_add_event_cb(passw, ta_event_cb, LV_EVENT_ALL, kb);
    lv_textarea_set_placeholder_text(passw, "PASSWORD");
    lv_textarea_set_one_line(passw, true);      // 设置单行模式
    lv_textarea_set_password_mode(passw, true); // 启用密码模式，输入内容会显示*或者·
    lv_obj_set_size(passw, 200, 50);
    // 密码文本框标签
    lv_obj_t *plabel = lv_label_create(lv_scr_act()); // lv_scr_act()
    lv_obj_align(plabel, LV_ALIGN_CENTER, -50, -20);
    lv_obj_add_style(plabel, &style2, 0);
    lv_label_set_text(plabel, "密码:");
    lv_obj_set_size(plabel, 80, 50); // 设置大小

    // 登录按键
    lv_obj_t *login_btn = lv_btn_create(lv_scr_act());
    lv_obj_align(login_btn, LV_ALIGN_CENTER, 0, 50);
    lv_obj_set_size(login_btn, 120, 50);
    lv_obj_set_style_bg_color(login_btn, lv_color_hex(0xFFFFFF), 0);
    lv_obj_t *label_login = lv_label_create(login_btn);
    lv_obj_add_style(label_login, &style1, 0);
    lv_label_set_text(label_login, "登录");
    lv_obj_align(label_login, LV_ALIGN_CENTER, 0, 0);

    lv_obj_add_event_cb(login_btn, login_btn_event_cb, LV_EVENT_PRESSED, NULL); // 登录回调函数
    lv_obj_set_parent(kb, lv_scr_act());                                        // 将键盘置于屏幕的最上层(覆盖按钮)

    lv_keyboard_set_textarea(kb, usern);
}

/*****************/

/**商品购买有关函数**/
// 商品增加
void goods_add(lv_event_t *e)
{
    float r;
    char buff[64] = {"\0"};
    struct buy_info *bnode;

    bnode = e->user_data;
    if (bnode->sum_goods == bnode->node->number)
    {
        return;
    }
    bnode->sum_goods++;

    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    // 选择商品界面(标签页)
    lv_obj_t *C_choose = lv_obj_create(lv_scr_act());
    lv_obj_set_size(C_choose, 160, 260); // 设置大小
    lv_obj_set_pos(C_choose, 640, 90);    // 设置位置

    lv_obj_t *img_picture = lv_img_create(C_choose);
    //lv_img_set_src(img_picture, bnode->node->jpgpath); // 商品图片
      for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp(bnode->node->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);            // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t *label_name = lv_label_create(C_choose);
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, bnode->node->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    // 显示购买数量
    lv_obj_t *num1 = lv_label_create(C_choose);
    lv_obj_add_style(num1, &style1, 0);
    sprintf(buff, "数量:%d", bnode->sum_goods);
    lv_label_set_text(num1, buff);
    lv_obj_set_size(num1, 60, 40);                     // 设置大小
    lv_obj_align(num1, LV_ALIGN_BOTTOM_LEFT, -20, 35); // 设置位置

    // 购买数量的总价格
    r = bnode->node->price * bnode->sum_goods;
    memset(buff, 0, sizeof(buff));
    lv_obj_t *num2 = lv_label_create(C_choose);
    sprintf(buff, "$%.1f", r);
    lv_label_set_text(num2, buff);
    lv_obj_set_size(num2, 50, 40);
    lv_obj_align(num2, LV_ALIGN_BOTTOM_RIGHT, 5, 35);

    // 添加添加按钮
    lv_obj_t *add = lv_obj_create(lv_scr_act());
    lv_obj_set_size(add, 50, 50);
    lv_obj_set_pos(add, 750, 350);
    // lv_obj_t *add_picture = lv_img_create(lv_scr_act()); // 添加图片
    // lv_obj_set_pos(add_picture, 750, 350);
    // lv_img_set_src(add_picture, "S:/tmp/pic_1/add.jpg");
    LV_IMG_DECLARE(add1);
    lv_obj_t * add_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(add_picture, &add1);
    lv_obj_set_pos(add_picture, 750, 350);





    

    // 添加减少按钮
    lv_obj_t *down = lv_obj_create(lv_scr_act());
    lv_obj_set_size(down, 50, 50);
    lv_obj_set_pos(down, 640, 350);
    // lv_obj_t *down_picture = lv_img_create(lv_scr_act()); // 添加图片
    // lv_obj_set_pos(down_picture, 640, 350);
    // lv_img_set_src(down_picture, "S:/tmp/pic_1/down.jpg");
    LV_IMG_DECLARE(down1);
    lv_obj_t * down_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(down_picture, &down1);
    lv_obj_set_pos(down_picture, 640, 350);


    // 添加确认按钮
    lv_obj_t *btn1 = lv_obj_create(lv_scr_act());
    lv_obj_set_size(btn1, 85, 65);
    lv_obj_align(btn1, LV_ALIGN_BOTTOM_LEFT, 715, 0);
    lv_obj_set_style_bg_color(btn1, lv_color_hex(0x4BFF6C), 0);
    lv_obj_t *label_en = lv_label_create(btn1);
    lv_obj_add_style(label_en, &style1, 0);
    lv_label_set_text(label_en, "确认");
    lv_obj_center(label_en);

    lv_obj_add_event_cb(add, goods_add, LV_EVENT_SHORT_CLICKED, bnode);   // 商品增加
    lv_obj_add_event_cb(down, goods_redu, LV_EVENT_SHORT_CLICKED, bnode); // 商品减少
    lv_obj_add_event_cb(btn1, decide_buy, LV_EVENT_SHORT_CLICKED, bnode); // 确认购买

    lv_obj_clear_flag(C_choose, LV_OBJ_FLAG_SCROLLABLE);
}

// 商品减少
void goods_redu(lv_event_t *e)
{
    float r;
    char buff[64] = {"\0"};
    struct buy_info *bnode;
    bnode = e->user_data;
    if (bnode->sum_goods == 1)
    {
        return;
    }
    bnode->sum_goods--;

    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    // 选择商品界面(标签页)
    lv_obj_t *C_choose = lv_obj_create(lv_scr_act());
    lv_obj_set_size(C_choose, 160, 260); // 设置大小
    lv_obj_set_pos(C_choose, 640, 90);    // 设置位置

    lv_obj_t *img_picture = lv_img_create(C_choose);
    //lv_img_set_src(img_picture, bnode->node->jpgpath); // 商品图片
      for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp(bnode->node->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);            // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t *label_name = lv_label_create(C_choose);
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, bnode->node->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    // 显示购买数量
    lv_obj_t *num1 = lv_label_create(C_choose);
    lv_obj_add_style(num1, &style1, 0);
    sprintf(buff, "数量:%d", bnode->sum_goods);
    lv_label_set_text(num1, buff);
    lv_obj_set_size(num1, 60, 40);                     // 设置大小
    lv_obj_align(num1, LV_ALIGN_BOTTOM_LEFT, -20, 35); // 设置位置

    // 购买数量的总价格
    r = bnode->node->price * bnode->sum_goods;
    memset(buff, 0, sizeof(buff));
    lv_obj_t *num2 = lv_label_create(C_choose);
    sprintf(buff, "$%.1f", r);
    lv_label_set_text(num2, buff);
    lv_obj_set_size(num2, 50, 40);
    lv_obj_align(num2, LV_ALIGN_BOTTOM_RIGHT, 5, 35);

    // 添加添加按钮
    lv_obj_t *add = lv_obj_create(lv_scr_act());
    lv_obj_set_size(add, 50, 50);
    lv_obj_set_pos(add, 750, 350);
    // lv_obj_t *add_picture = lv_img_create(lv_scr_act()); // 添加图片
    // lv_obj_set_pos(add_picture, 750, 350);
    // lv_img_set_src(add_picture, "S:/tmp/pic_1/add.jpg");
     LV_IMG_DECLARE(add1);
    lv_obj_t * add_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(add_picture, &add1);
    lv_obj_set_pos(add_picture, 750, 350);


    // 添加减少按钮
    lv_obj_t *down = lv_obj_create(lv_scr_act());
    lv_obj_set_size(down, 50, 50);
    lv_obj_set_pos(down, 640, 350);
    // lv_obj_t *down_picture = lv_img_create(lv_scr_act()); // 添加图片
    // lv_obj_set_pos(down_picture, 640, 350);
    // lv_img_set_src(down_picture, "S:/tmp/pic_1/down.jpg");
        LV_IMG_DECLARE(down1);
    lv_obj_t * down_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(down_picture, &down1);
    lv_obj_set_pos(down_picture, 640, 350);

    // 添加确认按钮
    lv_obj_t *btn1 = lv_obj_create(lv_scr_act());
    lv_obj_set_size(btn1, 85, 65);
    lv_obj_align(btn1, LV_ALIGN_BOTTOM_LEFT, 715, 0);
    lv_obj_set_style_bg_color(btn1, lv_color_hex(0x4BFF6C), 0);
    lv_obj_t *label_en = lv_label_create(btn1);
    lv_obj_add_style(label_en, &style1, 0);
    lv_label_set_text(label_en, "确认");
    lv_obj_center(label_en);

    lv_obj_add_event_cb(add, goods_add, LV_EVENT_SHORT_CLICKED, bnode);   // 商品增加
    lv_obj_add_event_cb(down, goods_redu, LV_EVENT_SHORT_CLICKED, bnode); // 商品增加
    lv_obj_add_event_cb(btn1, decide_buy, LV_EVENT_SHORT_CLICKED, bnode); // 确认购买

    lv_obj_clear_flag(C_choose, LV_OBJ_FLAG_SCROLLABLE);
}

// 确认购买
void decide_buy(lv_event_t *e)
{
    close_timer(carousel_timer);
    // 创建个字体
    static lv_ft_info_t info2; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info2.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info2.weight = 36;                  // 字号
    info2.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info2.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info2))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style2;
    lv_style_init(&style2);
    lv_color_t c = lv_color_hex(0xFF000000);
    lv_style_set_text_font(&style2, info2.font);            // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style2, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style2, c);                    // 设置该样式文本颜色

    struct buy_info *bnode;
    bnode = e->user_data;

    // 选项卡
    lv_obj_t *tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);
    lv_obj_set_size(tabview, 800, 480);
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFF0D3), 0);
    lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");

    // 文本
    lv_obj_t *label = lv_label_create(tab1);
    lv_obj_set_size(label, 400, 80);
    lv_obj_add_style(label, &style2, 0);
    lv_label_set_text(label, "请选择付款方式");
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 0);

    // 微信支付
    lv_obj_t *wechat = lv_img_create(tab1);
    //lv_img_set_src(wechat, "S:/tmp/pic_1/pay/wechat.jpg");
    LV_IMG_DECLARE(wechatpay);
    lv_img_set_src(wechat, &wechatpay);
    lv_obj_set_size(wechat, 250, 340); // 设置图片大小
    lv_obj_align(wechat, LV_ALIGN_CENTER, -130, 10);
    lv_obj_add_flag(wechat, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击
    // lv_obj_set_pos(wechat, 10, 0);

    // 支付宝支付
    lv_obj_t *alipay = lv_img_create(tab1);
    //lv_img_set_src(alipay, "S:/tmp/pic_1/pay/alipay.jpg");
     LV_IMG_DECLARE(alipaypay);
    lv_img_set_src(alipay, &alipaypay);
    lv_obj_set_size(alipay, 250, 340); // 设置图片大小
    lv_obj_align(alipay, LV_ALIGN_CENTER, 130, 10);
    lv_obj_add_flag(alipay, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击

    // 返回
    lv_obj_t *btn_back = lv_btn_create(lv_scr_act());
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_t *back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(btn_back, lvgl_tab, LV_EVENT_PRESSED, NULL);            // 不买回到选择商品页
    lv_obj_add_event_cb(wechat, wechat_success, LV_EVENT_SHORT_CLICKED, bnode); // 微信支付
    lv_obj_add_event_cb(alipay, alipay_success, LV_EVENT_SHORT_CLICKED, bnode); // 支付宝支付

    lv_obj_clear_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE);
}

// 微信支付成功
void wechat_success(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    float money;
    char send_buff[256] = {0};
    struct buy_info *bnode;
    bnode = e->user_data;
    bnode->node->number = bnode->node->number - bnode->sum_goods;
    money = bnode->node->price * bnode->sum_goods;
    sprintf(send_buff, "%d %s %d %.1f %s", 1, bnode->node->cname, bnode->sum_goods, money, wepay);
    send(sockfd, send_buff, strlen(send_buff), 0);

    lv_obj_t *mbox1 = lv_msgbox_create(lv_scr_act(), "支付", "支付成功", btns, false);
    lv_obj_add_style(mbox1, &style1, 0);
    lv_obj_add_event_cb(mbox1, lvgl_tab, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(mbox1);
}

// 支付宝支付成功
void alipay_success(lv_event_t *e)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    float money;
    char send_buff[256] = {0};
    struct buy_info *bnode;
    bnode = e->user_data;
    bnode->node->number = bnode->node->number - bnode->sum_goods;
    money = bnode->node->price * bnode->sum_goods;
    sprintf(send_buff, "%d %s %d %.1f %s", 1, bnode->node->cname, bnode->sum_goods, money, apay);
    send(sockfd, send_buff, strlen(send_buff), 0);

    lv_obj_t *mbox1 = lv_msgbox_create(lv_scr_act(), "支付", "支付成功", btns, false);
    lv_obj_add_style(mbox1, &style1, 0);
    lv_obj_add_event_cb(mbox1, lvgl_tab, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(mbox1);
}

// 商品选择
void goods_Choose(lv_event_t *e)
{
    char buff[64] = {"\0"};
    struct buy_info *bnode;
    bnode = malloc(sizeof(struct buy_info)); // 申请大结构体空间
    bnode->node = e->user_data;
    bnode->sum_goods = 1;

    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    // 选择商品界面(标签页)
    lv_obj_t *C_choose = lv_obj_create(lv_scr_act());
    lv_obj_set_size(C_choose, 160, 260); // 设置大小
    lv_obj_set_pos(C_choose, 640, 90);   // 设置位置

    lv_obj_t *img_picture = lv_img_create(C_choose);
    //lv_img_set_src(img_picture,bnode->node->jpgpath); // 商品图片
      for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp(bnode->node->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);            // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);


    lv_obj_t *label_name = lv_label_create(C_choose);
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, bnode->node->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    // 显示购买数量
    lv_obj_t *num1 = lv_label_create(C_choose);
    lv_obj_add_style(num1, &style1, 0);
    sprintf(buff, "数量:%d", bnode->sum_goods);
    lv_label_set_text(num1, buff);
    lv_obj_set_size(num1, 60, 40);                     // 设置大小
    lv_obj_align(num1, LV_ALIGN_BOTTOM_LEFT, -20, 35); // 设置位置

    // 购买数量的总价格
    memset(buff, 0, sizeof(buff));
    lv_obj_t *num2 = lv_label_create(C_choose);
    sprintf(buff, "$%.1f", bnode->node->price);
    lv_label_set_text(num2, buff);
    lv_obj_set_size(num2, 50, 40);
    lv_obj_align(num2, LV_ALIGN_BOTTOM_RIGHT, 5, 35);

    // 添加添加按钮
    lv_obj_t *add = lv_obj_create(lv_scr_act());
    lv_obj_set_size(add, 50, 50);
    lv_obj_set_pos(add, 750, 350);
    // lv_obj_t *add_picture = lv_img_create(lv_scr_act());
    // lv_obj_set_pos(add_picture, 750, 350);
    // lv_img_set_src(add_picture, "S:/tmp/pic_1/add.jpg");
    LV_IMG_DECLARE(add1);
    lv_obj_t * add_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(add_picture, &add1);
    lv_obj_set_pos(add_picture, 750, 350);


    // 添加减少按钮
    lv_obj_t *down = lv_obj_create(lv_scr_act());
    lv_obj_set_size(down, 50, 50);
    lv_obj_set_pos(down, 640, 350);
    // lv_obj_t *down_picture = lv_img_create(lv_scr_act());
    // lv_obj_set_pos(down_picture, 640, 350);
    // lv_img_set_src(down_picture, "S:/tmp/pic_1/down.jpg");
        LV_IMG_DECLARE(down1);
    lv_obj_t * down_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(down_picture, &down1);
    lv_obj_set_pos(down_picture, 640, 350);

    // 添加确认按钮
    lv_obj_t *btn1 = lv_obj_create(lv_scr_act());
    lv_obj_set_size(btn1, 85, 65);
    lv_obj_align(btn1, LV_ALIGN_BOTTOM_LEFT, 715, 0);
    lv_obj_set_style_bg_color(btn1, lv_color_hex(0x4BFF6C), 0);
    lv_obj_t *label_en = lv_label_create(btn1);
    lv_obj_add_style(label_en, &style1, 0);
    lv_label_set_text(label_en, "确认");
    lv_obj_center(label_en);

    lv_obj_add_event_cb(add, goods_add, LV_EVENT_SHORT_CLICKED, bnode);   // 商品增加
    lv_obj_add_event_cb(btn1, decide_buy, LV_EVENT_SHORT_CLICKED, bnode); // 确认购买

    lv_obj_clear_flag(C_choose, LV_OBJ_FLAG_SCROLLABLE);
    // lv_style_set_pattern_image(&style, LV_STATE_DEFAULT, LV_SYMBOL_BLUETOOTH);
}

// 商品选择
void goods_search_Choose(struct link_node *node)
{
    char buff[64] = {"\0"};
    struct buy_info *bnode;
    bnode = malloc(sizeof(struct buy_info)); // 申请大结构体空间
    bnode->node = node;
    bnode->sum_goods = 1;

    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    // 选择商品界面(标签页)
    lv_obj_t *C_choose = lv_obj_create(lv_scr_act());
    lv_obj_set_size(C_choose, 160, 260); // 设置大小
    lv_obj_set_pos(C_choose, 640, 90);    // 设置位置

    lv_obj_t *img_picture = lv_img_create(C_choose);
    //lv_img_set_src(img_picture,bnode->node->jpgpath); // 商品图片
      for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp(bnode->node->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);
            break;
        }
        }
    lv_obj_set_size(img_picture, 100, 128);            // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t *label_name = lv_label_create(C_choose);
    lv_obj_add_style(label_name, &style1, 0);
    lv_label_set_text(label_name, bnode->node->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    // 显示购买数量
    lv_obj_t *num1 = lv_label_create(C_choose);
    lv_obj_add_style(num1, &style1, 0);
    sprintf(buff, "数量:%d", bnode->sum_goods);
    lv_label_set_text(num1, buff);
    lv_obj_set_size(num1, 60, 40);                     // 设置大小
    lv_obj_align(num1, LV_ALIGN_BOTTOM_LEFT, -20, 35); // 设置位置

    // 购买数量的总价格
    memset(buff, 0, sizeof(buff));
    lv_obj_t *num2 = lv_label_create(C_choose);
    sprintf(buff, "$%.1f", bnode->node->price);
    lv_label_set_text(num2, buff);
    lv_obj_set_size(num2, 50, 40);
    lv_obj_align(num2, LV_ALIGN_BOTTOM_RIGHT, 5, 35);

    // 添加添加按钮
    lv_obj_t *add = lv_obj_create(lv_scr_act());
    lv_obj_set_size(add, 50, 50);
    lv_obj_set_pos(add, 750, 350);
    // lv_obj_t *add_picture = lv_img_create(lv_scr_act());
    // lv_obj_set_pos(add_picture, 750, 350);
    // lv_img_set_src(add_picture, "S:/tmp/pic_1/add.jpg");
     LV_IMG_DECLARE(add1);
    lv_obj_t * add_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(add_picture, &add1);
    lv_obj_set_pos(add_picture, 750, 350);


    // 添加减少按钮
    lv_obj_t *down = lv_obj_create(lv_scr_act());
    lv_obj_set_size(down, 50, 50);
    lv_obj_set_pos(down, 640, 350);
    // lv_obj_t *down_picture = lv_img_create(lv_scr_act());
    // lv_obj_set_pos(down_picture, 640, 350);
    // lv_img_set_src(down_picture, "S:/tmp/pic_1/down.jpg");
        LV_IMG_DECLARE(down1);
    lv_obj_t * down_picture = lv_img_create(lv_scr_act());
    lv_img_set_src(down_picture, &down1);
    lv_obj_set_pos(down_picture, 640, 350);

    // 添加确认按钮
    lv_obj_t *btn1 = lv_obj_create(lv_scr_act());
    lv_obj_set_size(btn1, 85, 65);
    lv_obj_align(btn1, LV_ALIGN_BOTTOM_LEFT, 715, 0);
    lv_obj_set_style_bg_color(btn1, lv_color_hex(0x4BFF6C), 0);
    lv_obj_t *label_en = lv_label_create(btn1);
    lv_obj_add_style(label_en, &style1, 0);
    lv_label_set_text(label_en, "确认");
    lv_obj_center(label_en);

    lv_obj_add_event_cb(add, goods_add, LV_EVENT_SHORT_CLICKED, bnode);   // 商品增加
    lv_obj_add_event_cb(btn1, decide_buy, LV_EVENT_SHORT_CLICKED, bnode); // 确认购买

    lv_obj_clear_flag(C_choose, LV_OBJ_FLAG_SCROLLABLE);
    // lv_style_set_pattern_image(&style, LV_STATE_DEFAULT, LV_SYMBOL_BLUETOOTH);
}

// 搜索框加键盘
void search_box(void)
{
    // 文本框
    search = lv_textarea_create(lv_scr_act());
    lv_obj_add_event_cb(search, chack_search, LV_EVENT_SHORT_CLICKED, NULL);
    lv_textarea_set_placeholder_text(search, "SEARCH");
    lv_textarea_set_one_line(search, true); // 设置单行模式
    lv_obj_set_size(search, 150, 50);
    lv_obj_set_pos(search,   600, 0);

    // 搜索按钮
    lv_obj_t *search_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(search_btn, 50, 50);
    lv_obj_set_pos(search_btn, 750, 0);
    lv_obj_t *search_label = lv_label_create(search_btn);
    lv_label_set_text(search_label, LV_SYMBOL_FILE);
    lv_obj_align(search_label, LV_ALIGN_CENTER, 0, 0);

    lv_obj_add_event_cb(search_btn, search_goods, LV_EVENT_PRESSED, NULL);
}

// 点击搜索框
void chack_search(lv_event_t *e)
{
    lv_obj_t *kb = lv_keyboard_create(lv_scr_act()); // 键盘
    lv_obj_set_parent(kb, lv_scr_act());             // 将键盘置于屏幕的最上层(覆盖按钮)
    lv_obj_set_size(kb, 640, 200);
    lv_obj_align(kb, LV_ALIGN_BOTTOM_LEFT, 0, 0);

    // 文本框
    search = lv_textarea_create(lv_scr_act());
    lv_obj_add_event_cb(search, ta_event_cb, LV_EVENT_ALL, kb);
    lv_textarea_set_placeholder_text(search, "SEARCH");
    lv_textarea_set_one_line(search, true); // 设置单行模式
    lv_obj_set_size(search, 150, 50);
    lv_obj_set_pos(search,   600, 0);
}

// 搜索
void search_goods(lv_event_t *e)
{
    const char *search_area = lv_textarea_get_text(search); // 获取输入商品信息
    struct link_node *p;
    p = head->next;

    for (p; p->next != head; p = p->next)
    {
        printf("Checking node: %s\n", p->name);
        if (strcmp(search_area, p->name) == 0)
        {
            printf("find\n");
            goods_search_Choose(p);
            break;
        }
    }
}
  LV_IMG_DECLARE(gg4);
  LV_IMG_DECLARE(gg5);

// 图片资源数组
const lv_img_dsc_t *images[] = {&gg4, &gg5};


// 轮播定时器回调函数
static void carousel_timer_cb(lv_timer_t *timer)
 {
    lv_obj_t *adgg = (lv_obj_t *)timer->user_data;
    static int current_image = 0;
    lv_img_set_src(adgg, images[current_image]);
    current_image = (current_image + 1) % (sizeof(images) / sizeof(images[0]));
}
 void close_timer(lv_timer_t *timer_to_close) 
 {
    
    lv_timer_del(timer_to_close);
}
// 选项卡
void lvgl_tab(lv_event_t *e)
{
    
    // 字体格式1
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 16;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    /*字体格式2*/
    // 创建第二个个字体
    static lv_ft_info_t info2; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info2.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info2.weight = 26;                  // 字号
    info2.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info2.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info2))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style2;
    lv_style_init(&style2);
    lv_style_set_text_font(&style2, info2.font);            // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style2, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style2, c);                    // 设置该样式文本颜色

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    // 创建背景图像对象
    LV_IMG_DECLARE(gg1);
    lv_obj_t *background = lv_img_create(lv_scr_act());
    lv_img_set_src(background, &gg1);
    lv_obj_set_size(background, LV_HOR_RES, LV_VER_RES);
    lv_obj_align(background, LV_ALIGN_TOP_LEFT, 0, 0);

     // 广告投放界面
    lv_obj_t *ad_placement = lv_obj_create(lv_scr_act());
    lv_obj_set_size(ad_placement, 300, 210);
    lv_obj_set_pos(ad_placement, 225, 0);
    // 设置为透明属性
    lv_obj_set_style_bg_color(ad_placement, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(ad_placement, LV_OPA_TRANSP, 0);
    //MPLAYER_Play(275,0,300,200,"S:/tmp/1.mp4");
    // LV_IMG_DECLARE(gg4);
    // lv_obj_t *adgg = lv_img_create(ad_placement);
    // lv_img_set_src(adgg, &gg4);
    // lv_obj_set_size(adgg, 300, 210);
    // //lv_obj_set_size(adgg, LV_HOR_RES, LV_VER_RES);
    // lv_obj_align(adgg, LV_ALIGN_CENTER, 0, 0);
     lv_obj_t *adgg = lv_img_create(ad_placement);
    lv_img_set_src(adgg, images[0]);
    lv_obj_set_size(adgg, 300, 210);
    lv_obj_align(adgg, LV_ALIGN_CENTER, 0, 0);

    // 创建定时器进行图片轮播
    carousel_timer = lv_timer_create(carousel_timer_cb, 1000, adgg);

    // while (1) {
    //     lv_task_handler();
    //     usleep(5000);
    // }
   
            

    // 选择商品界面
    lv_obj_t *C_choose = lv_obj_create(lv_scr_act());
    lv_obj_set_size(C_choose, 160, 260);
    lv_obj_set_pos(C_choose, 640, 90);
     // 设置为透明属性
    lv_obj_set_style_bg_color(C_choose, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(C_choose, LV_OPA_TRANSP, 0);

        

    // 初始提示语
    lv_obj_t *label_wel = lv_label_create(C_choose);
    lv_obj_align(label_wel, LV_ALIGN_CENTER, 0, 20);
    lv_obj_add_style(label_wel, &style2, 0);
    lv_label_set_text(label_wel, "欢迎光临!欢迎光临!");
    lv_obj_set_width(label_wel, 150);
    lv_obj_set_height(label_wel, 80);
    // 滚动文字
    lv_label_set_long_mode(label_wel, LV_LABEL_LONG_SCROLL_CIRCULAR); // 滚动文字
    // 设置字体颜色
    lv_obj_set_style_text_color(label_wel, lv_color_hex(0x00FF00), 0);


    // 确定按钮
    lv_obj_t *btn1 = lv_obj_create(lv_scr_act());
    lv_obj_set_size(btn1, 85, 65);
    lv_obj_align(btn1, LV_ALIGN_BOTTOM_LEFT, 715, 0);
    lv_obj_t *label_en = lv_label_create(btn1);
    lv_obj_add_style(label_en, &style1, 0);
    lv_label_set_text(label_en, "确认");
    lv_obj_center(label_en);

    /*选项卡列表*/
    lv_obj_t *tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_LEFT, 0); // 为0表示选项卡不显示
    lv_obj_set_size(tabview, 600, 270);                        // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 210);
    //lv_obj_set_style_bg_color(tabview, lv_palette_lighten(LV_PALETTE_LIGHT_BLUE, 2), 0); // 颜色
     // 设置为透明属性
    lv_obj_set_style_bg_color(tabview, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(tabview, LV_OPA_TRANSP, 0);



    lv_obj_t *tab_btns = lv_tabview_get_tab_btns(tabview);
    lv_obj_set_style_bg_color(tab_btns, lv_palette_darken(LV_PALETTE_BLUE, 3), 0);
    lv_obj_set_style_text_color(tab_btns, lv_palette_lighten(LV_PALETTE_BLUE, 5), 0);
    lv_obj_set_style_border_side(tab_btns, LV_BORDER_SIDE_RIGHT, LV_PART_ITEMS | LV_STATE_CHECKED);


    // 管理员功能
    // lv_obj_t *btn2 = lv_btn_create(lv_scr_act());
    // lv_obj_set_size(btn2, 70, 70);
    // lv_obj_set_pos(btn2, 0, 0);
    
    //  // 设置为透明属性
    // lv_obj_set_style_bg_color(btn2, lv_color_black(), 0);
    // lv_obj_set_style_bg_opa(btn2, LV_OPA_TRANSP, 0);

    //lv_obj_t *label_en2 = lv_label_create(btn2);
    // lv_label_set_text(label_en2, "Root");
    // lv_obj_center(label_en2);
    
    // lv_obj_t *label_en2 = lv_img_create(lv_scr_act());
    // lv_obj_align(label_en2, LV_ALIGN_CENTER, 0, 0);
    // lv_img_set_src(label_en2, "S:/tmp/pic_1/head1.png");
    LV_IMG_DECLARE(head1);
    lv_obj_t * label_en2 = lv_img_create(lv_scr_act());
    lv_img_set_src(label_en2, &head1);

    lv_obj_set_pos(label_en2, 0, 0);
    // 设置为透明属性
    lv_obj_set_style_bg_color(label_en2, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(label_en2, LV_OPA_TRANSP, 0);
    lv_obj_add_flag(label_en2, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击
    
    // 设置字体颜色
    //lv_obj_set_style_text_color(label_wel, lv_color_hex(0xFFFF00), 0);
    lv_obj_add_event_cb(label_en2, Root_login, LV_EVENT_CLICKED, NULL); // 点击调出管理界面

    // 选项卡Tab1
    lv_obj_t *tab1 = lv_tabview_add_tab(tabview, "Welcome!");
    // lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP); // 布局
    lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW); // 单行从左到右布局，不换行
   



    struct link_node *p = head->next;
    char send_buff[256] = {0};
    while (1)
    {
        if (p == head)
        {
            printf("info complete\n");
            break;
        }
        lv_obj_t *temp = lv_obj_create(tab1);
        lv_obj_set_size(temp, 160, 250);                // 设置商品对象的大小
        // lv_obj_set_style_bg_color(temp, lv_color_black(), 0);
        // lv_obj_set_style_bg_opa(temp, LV_OPA_TRANSP, 0);

        lv_obj_t *label_name = lv_label_create(temp);   // 创建标签对象--商品名
        lv_obj_t *label_price = lv_label_create(temp);  // 创建标签对象--商品价格
        lv_obj_t *label_Margin = lv_label_create(temp); // 创建标签对象--商品余量
        lv_obj_t *img_picture = lv_img_create(temp);    // 创建标签对象--商品照片

        if (p->number > 0) // 商品余量大于0，可以购买
        {
            // lv_obj_t *C_add = lv_obj_create(temp); // 购买
            // lv_obj_align(C_add, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
            // lv_obj_set_size(C_add, 35, 35);
            // lv_obj_add_event_cb(C_add, goods_Choose, LV_EVENT_SHORT_CLICKED, p); // 调用选择商品函数
            // lv_obj_t *img_picture1 = lv_img_create(temp);                        // 图片
            // lv_obj_align(img_picture1, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
            // lv_img_set_src(img_picture1, "S:/tmp/pic_1/buy.jpg");
            // LV_IMG_DECLARE(buy);
            // lv_obj_t * img_picture1 = lv_img_create(temp);
            // lv_img_set_src(img_picture1, &buy);
            // lv_obj_align(img_picture1, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
            lv_obj_add_flag(img_picture, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击
            lv_obj_add_event_cb(img_picture, goods_Choose, LV_EVENT_SHORT_CLICKED, p);
            
        }
        if (p->number == 0) // 少于0则不能购买，显示为售空
        {
            sprintf(send_buff, "%d %s", 2, p->cname);
            send(sockfd, send_buff, strlen(send_buff), 0);
            lv_obj_t *label_null = lv_label_create(temp);
            lv_obj_add_style(label_null, &style1, 0);
            lv_label_set_text(label_null, "售空");
            lv_obj_align(label_null, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
            memset(send_buff, 0, sizeof(send_buff));
        }
        // else
        // {
        // char buf[128] = {"\0"};
        // sprintf(buf, "$%.1f", p->price);    // 转为字符串
        // lv_label_set_text(label_price, buf); // 商品价格
        // lv_obj_align(label_price, LV_ALIGN_BOTTOM_LEFT, 45, 0);
        // }

        // 显示标签--商品信息
        lv_obj_add_style(label_name, &style1, 0);
        lv_label_set_text(label_name, p->cname); // 商品名
        lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 40);

         char buf[128] = {"\0"};
        sprintf(buf, "$%.1f", p->price);    // 转为字符串
        lv_label_set_text(label_price, buf); // 商品价格
        lv_obj_align(label_price, LV_ALIGN_BOTTOM_LEFT, 40, 0);

        sprintf(buf, "余量:%d", p->number); // 商品余量
        lv_label_set_text(label_Margin, buf);
        lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 60);
        lv_obj_set_style_text_font(label_Margin, &lv_font_simsun_16_cjk, 0);


        

       //lv_img_set_src(img_picture,p->jpgpath); // 商品图片
        for (int i = 0; i < sizeof(ppath) / sizeof(path); i++) 
        {
        if (strcmp(p->jpgpath, ppath[i].chat) == 0)
        {
            lv_img_set_src(img_picture, ppath[i].image);

            break;
        }
        }
    
        lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
        lv_obj_set_pos(img_picture, 10, 0);

        p = p->next;
        if (p == head)
        {
            printf("info complete\n");
            break;
        }
    }
    search_box(); // 搜索框加键盘
    lv_obj_clear_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE);
    
    
    
}


// 定时器回调函数，
void checkIdleTime(lv_timer_t *timer)
 {
        Advertisement();
}

// 开屏广告
void Advertisement(void)
{
    /*创建一个字体*/
    static lv_ft_info_t info; // 定义一个记录freetype字体信息的结构体
    /*记录字体文件路径(开发板) 字号大小-单位借用  字体风格*/
    info.name = "/tmp/simkai.ttf";     // 字体文件名---华文楷体--文件已经放在开发板中
    info.weight = 24;                  // 字号
    info.style = FT_FONT_STYLE_NORMAL; // 字体风格
    info.mem = NULL;                   // 指向字体数据的指针 一般要显示字体时，就会从上面字体文件中获取对应数据 freetype转换为位图数据 ，而mem指针指向这块数据
    // 初始化
    if (!lv_ft_font_init(&info))
    {
        LV_LOG_ERROR("creat.");
    }
    /*将上面字体添加到下面的lvgl样式对象中*/
    static lv_style_t style1;
    lv_style_init(&style1);
    lv_color_t c = lv_color_hex(0xFF000000);                // 定义颜色值  黑色
    lv_style_set_text_font(&style1, info.font);             // 设置该样式制定的字体--上面的
    lv_style_set_text_align(&style1, LV_TEXT_ALIGN_CENTER); // 设置该样式的文本对齐
    lv_style_set_text_color(&style1, c);                    // 设置该样式文本颜色

    lv_obj_clean(lv_scr_act()); // 清理屏幕
    //lv_obj_t *img_advertisement = lv_img_create(lv_scr_act());
    // lv_img_set_src(img_advertisement, "S:/tmp/pic_1/gg1.jpg");
    // lv_obj_set_size(img_advertisement, 800, 480); // 设置大小
    // lv_obj_set_pos(img_advertisement, 0, 0);// 位置
    LV_IMG_DECLARE(gg1);
    lv_obj_t * img_advertisement = lv_img_create(lv_scr_act());
    lv_img_set_src(img_advertisement, &gg1);
    lv_obj_align(img_advertisement, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_size(img_advertisement, 800, 480);
    
     // 初始化图片源 (在线图标转换：https://lvgl.io/tools/imageconverter)
    LV_IMG_DECLARE(imgbtn_left);
    LV_IMG_DECLARE(imgbtn_right);
    LV_IMG_DECLARE(imgbtn_mid);

    /*设置点击特效*/
    static lv_style_prop_t tr_prop[] = {LV_STYLE_TRANSFORM_WIDTH, LV_STYLE_IMG_RECOLOR_OPA, 0};
    static lv_style_transition_dsc_t tr;
    lv_style_transition_dsc_init(&tr, tr_prop, lv_anim_path_linear, 200, 0, NULL);

    static lv_style_t style_def;
    lv_style_init(&style_def);
    lv_style_set_text_color(&style_def, lv_color_white());
    lv_style_set_transition(&style_def, &tr);

    /*按下的特效*/
    static lv_style_t style_pr;
    lv_style_init(&style_pr);
    lv_style_set_img_recolor_opa(&style_pr, LV_OPA_30);
    lv_style_set_img_recolor(&style_pr, lv_color_black());
    lv_style_set_transform_width(&style_pr, 20);

    /*Create an image button   创建一个图标按钮 */  
    lv_obj_t * imgbtn1 = lv_imgbtn_create(img_advertisement);
     lv_obj_align(imgbtn1, LV_ALIGN_BOTTOM_MID, 0, -20);
    //设置图标按钮的图片源
    lv_imgbtn_set_src(imgbtn1, LV_IMGBTN_STATE_RELEASED, &imgbtn_left, &imgbtn_mid, &imgbtn_right);
    
    //添加特效
    lv_obj_add_style(imgbtn1, &style_def, 0);
    lv_obj_add_style(imgbtn1, &style_pr, LV_STATE_PRESSED);
    
    //放入中间
    //lv_obj_align(imgbtn1, LV_ALIGN_CENTER, 0, 0);

    /*Create a label on the image button  创建一个标签在图片按钮上*/
    lv_obj_t * label1 = lv_label_create(imgbtn1);
    lv_label_set_text(label1, "点击购买");
    lv_obj_add_style(label1, &style1, 0);
    lv_obj_align(label1, LV_ALIGN_CENTER, 0, -4);
    lv_obj_add_event_cb(imgbtn1, lvgl_tab, LV_EVENT_CLICKED, NULL); // 点击广告调出主界
    
  
    //lv_obj_add_flag(img_advertisement, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击

    // // 滚动文字
    // lv_obj_t *label1 = lv_label_create(lv_scr_act());
    // lv_obj_add_style(label1, &style1, 0);
    // lv_label_set_long_mode(label1, LV_LABEL_LONG_SCROLL_CIRCULAR); // 滚动文字
    // lv_obj_set_width(label1, 400);
    // lv_obj_set_height(label1, 80);

    // lv_label_set_text(label1, "点击屏幕开始购买!点击屏幕开始购买!点击屏幕开始购买!"); // 文本

    // lv_obj_set_style_text_color(label1, lv_color_hex(0x00FFFF), 0);                // 字体颜色
    // lv_obj_align(label1, LV_ALIGN_BOTTOM_MID, 0, 0);                               // 位置；参考对象，对齐方式，x轴偏移量，y轴偏移量
    // lv_obj_add_event_cb(img_advertisement, lvgl_tab, LV_EVENT_CLICKED, NULL); // 点击广告调出主界
      //设置定时器，在一段时间无操作后再次显示广告
      //lv_timer_t *timer = lv_timer_create(checkIdleTime, 50000, NULL);

    // unsigned int time_count = 0; // 计算屏幕空闲时间
    // while (1)
    // {
    //     lv_timer_handler(); // 采用轮询的方式，进行各种事件的响应
    //  lv_tick_inc(5);

    //     usleep(5000);       // 5ms

    //     /*屏幕无操作返回广告页面*/
    //     // printf("lv_timer_get_idle() = %d\n", lv_timer_get_idle());
    //     // 屏幕空闲等于100时，开始计数
    //     if (lv_timer_get_idle() >= 100)
    //     {
    //         time_count++;
    //          //printf("time_count = %d\n", time_count);
    //     }

    //     // 不等于100时计数清零
    //     else
    //     {
    //         time_count = 0;
    //     }
    //     if (time_count >= 1000) // 计数达到3000，大约20秒
    //     {
    //           Advertisement();
    //         break;// 跳转广告页面
    //     }
    // }

}


//客户端接受数据
void *recv_data(void *arg)
{
    int newcentfd = *((int*)arg);
    char recv_buff[1024]={0};
    int ret;
    struct link_node *new_node;

    while(1)
    {
        //接收新商品信息
        ret = recv(newcentfd, recv_buff, sizeof(recv_buff), 0);
        if(ret == 0)
        {
            perror("recv id error!");
            return NULL;
        }

        new_node = request_link_node();

        printf("recv:%s\n", recv_buff);

        //按格式拆分到节点中
        sscanf(recv_buff, "%s %s %s %f %d\n", new_node->jpgpath, new_node->cname, new_node->name, &new_node->price, &new_node->number);
        
        
        insert_node_to_list_tail(head, new_node);
        
        FILE *fp;
        fp = fopen("goods.txt", "a");
        if(fp == NULL)
        {
            perror("open fail");
            return NULL;
        }
        fprintf(fp, "%s %s %s %f %d\n", new_node->jpgpath, new_node->cname, new_node->name, new_node->price, new_node->number);
        fclose(fp);
    }   
}
//主函数
 int my_vm(void)
 {
    // lv_init(); // LVGL程序的初始化

    head = request_link_node(); // 头节点初始化
    goods_info();

    // 第一个部分：对液晶屏进行初始化和注册
    //fbdev_init(); // 液晶屏的初始化，就是用open打开液晶屏的驱动，然后ioctl获取了液晶屏的参数信息，mmap映射得到了首地址

    /*A small buffer for LittlevGL to draw the screen's content*/
    // static lv_color_t buf[DISP_BUF_SIZE]; // 定义数组存放要显示的内容 屏幕缓冲区

    // static lv_disp_draw_buf_t disp_buf;
    // lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE); // 把你刚才定义的那个buf注册到disp_buf里面

    // static lv_disp_drv_t disp_drv;   // 是个结构体
    // lv_disp_drv_init(&disp_drv);     // 初始化液晶屏的驱动，注册相关的信息
    // disp_drv.draw_buf = &disp_buf;   // 把液晶屏的缓冲区保存
    // disp_drv.flush_cb = fbdev_flush; // 函数指针，fbdev_flush函数是LVGL画点函数
    // disp_drv.hor_res = 800;          // 分辨率
    // disp_drv.ver_res = 480;
    // //lv_disp_drv_register(&disp_drv); // 把液晶屏注册到LVGL中

    // // 第二个部分：对触摸屏进行初始化和注册
    // evdev_init();                             // open打开触摸屏
    // static lv_indev_drv_t indev_drv_1;        // 结构体变量
    // lv_indev_drv_init(&indev_drv_1);          // 初始化刚才的结构体变量
    // indev_drv_1.type = LV_INDEV_TYPE_POINTER; // 触摸类型

    // indev_drv_1.read_cb = evdev_read; // 函数指针，读取保存触摸屏坐标
    // // lv_indev_t *mouse_indev = lv_indev_drv_register(&indev_drv_1); // 把触摸屏注册到LVGL

    
    
    //主代码
    int ret;
    //建立套接字
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1)
    {
        printf("socket failure\n");
        return -1;
    }

    clientAddr.sin_family = AF_INET; //协议 -- IPV4
    clientAddr.sin_port =   htons (8888)  ;  // 绑定端口号
    clientAddr.sin_addr.s_addr =  inet_addr("192.168.44.160");//绑定开发板的IP地址
    // ret = bind(sockfd, (struct sockaddr *)&clientAddr, sizeof(struct sockaddr_in));
    // if(ret == -1)
    // {
    //     printf("bind fail\n");
    //     return -1;
    // }

    //绑定服务端的IP 宏定义
    serverAddr.sin_family = AF_INET; //协议 -- IPV4
    serverAddr.sin_port =   htons (8888)  ;  // 绑定端口号
    serverAddr.sin_addr.s_addr =  inet_addr("192.168.44.161");//绑定阿里云的IP地址

    //不连上不往下执行程序
    while(1)
    {
        //连接服务端
        ret = connect(sockfd, (struct sockaddr *)&serverAddr, sizeof(struct sockaddr_in));
        if(ret != -1)
        {
            printf("connect success\n");
            break;;
        }
    }

    //设置线程
    pthread_t thread;
    //设置线程分离属性
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    //创建线程,接收数据
    pthread_create(&thread, &attr, recv_data, &sockfd);
       
    Advertisement(); // 开屏广告
   

    // unsigned int time_count = 0; // 计算屏幕空闲时间
    // while (1)
    // {
    //     lv_timer_handler(); // 采用轮询的方式，进行各种事件的响应
    //  lv_tick_inc(5);

    //     usleep(5000);       // 5ms

    //     /*屏幕无操作返回广告页面*/
    //     // printf("lv_timer_get_idle() = %d\n", lv_timer_get_idle());
    //     // 屏幕空闲等于100时，开始计数
    //     if (lv_timer_get_idle() >= 100)
    //     {
    //         time_count++;
    //          //printf("time_count = %d\n", time_count);
    //     }

    //     // 不等于100时计数清零
    //     else
    //     {
    //         time_count = 0;
    //     }
    //     if (time_count >= 3000) // 计数达到3000，大约20秒
    //     {
    //          Advertisement(); // 跳转广告页面
    //     }
    // }
    
    // close(sockfd);
    return 0;
}

/*Set in lv_conf.h as `LV_TICK_CUSTOM_SYS_TIME_EXPR`*/
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if (start_ms == 0)
    {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}
