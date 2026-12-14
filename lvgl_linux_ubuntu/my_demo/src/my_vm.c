#include "../inc/my_vm.h"
void root_goods(lv_event_t *e);//管理员商品管理页面
void manage_goods(lv_event_t *e);//管理员商品加减页面
void manage_add(lv_event_t *e);//管理员加商品
void manage_redu(lv_event_t *e);//管理员减商品
void enter_change(lv_event_t *e);//确认修改价格
void change_price(lv_event_t *e);//修改商品价格
void update_goods(lv_event_t *e);//更新商品信息，将信息存入文件
void delete_goods(lv_event_t *e);//删除商品
int remove_link_node(struct link_node *head_node, struct link_node *del_node);
// char *path[] = {
//     "S:/tmp/pic_1/fenda.jpg",
//     "S:/tmp/pic_1/xuebi.jpg",
//     "S:/tmp/pic_1/kele.jpg",
//     "S:/tmp/pic_1/shupian.jpg",
//     "S:/tmp/pic_1/mozhua.jpg",
//     "S:/tmp/pic_1/chapai.jpg",
//     "S:/tmp/pic_1/maidong.jpg",

 struct link_node *head;
 static const char *btns[] = {"关闭", ""}; 
 lv_obj_t *change_price_textarea;
 LV_FONT_DECLARE(lv_font_montserrat_14);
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

//删除商品
void delete_goods(lv_event_t * e)
{
   
    

    struct link_node *del_node, *p;
    del_node = e->user_data;

    remove_link_node(head, del_node);

    FILE *fp;
    fp = fopen("goods.txt", "w+");
    if(fp == NULL)
    {
        perror("open fail");
        return;
    }

    p = head->next;

    for(p; p != head; p = p->next)
    {
        fprintf(fp, "%s %s %s %f %d\n", p->jpgpath, p->cname, p->name, p->price, p->number);
    }

    fclose(fp);

    //删除成功消息框
    lv_obj_t * deletebox = lv_msgbox_create(lv_scr_act(), "下架", "下架成功", btns, false);
    lv_obj_set_style_text_font(deletebox, &&lv_font_montserrat_14, 0);
    lv_obj_add_event_cb(deletebox, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(deletebox);

}

//更新商品信息，将信息存入文件
void update_goods(lv_event_t * e)
{

    FILE *fp;
    fp = fopen("goods.txt", "w+");
    if(fp == NULL)
    {
        perror("open fail");
        return;
    }

    struct link_node *p;
    p = head->next;

    //遍历链表，将数据存入文件
    for(p; p != head; p = p->next)
    {
        fprintf(fp, "%s %s %s %f %d\n", p->jpgpath, p->cname, p->name, p->price, p->number);
    }

    printf("update success\n");

    fclose(fp);
    
    //消息弹窗
    lv_obj_t * updatebox2 = lv_msgbox_create(lv_scr_act(), "更新商品", "更新商品信息成功", btns, false);
    lv_obj_add_style(updatebox2,&lv_font_montserrat_14, 0);
    lv_obj_add_event_cb(updatebox2, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(updatebox2);

}

//确认修改价格
void enter_change(lv_event_t * e)
{
    

    struct link_node *p;
    p = e->user_data;
    float new;
    char *pEnd;
    const char * new_price = lv_textarea_get_text(change_price_textarea);//获取价格

    new = strtod(new_price, pEnd);
    p->price = new;
    lv_obj_t * changebox1 = lv_msgbox_create(lv_scr_act(), "更改价格", "更改商品价格成功", btns, false);
    lv_obj_add_style(changebox1,&lv_font_montserrat_14, 0);
    lv_obj_add_event_cb(changebox1, root_goods, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(changebox1);

}

//修改商品价格
void change_price(lv_event_t * e)
{
    struct link_node *p;
    p = e->user_data;
    
    lv_obj_clean(lv_scr_act()); // 清理屏幕

    lv_obj_t * srg = lv_obj_create(lv_scr_act());
    lv_obj_set_style_bg_color(srg, lv_color_hex(0xFFFFFF), 0);//白色
    lv_obj_set_size(srg, 800, 480);
    lv_obj_set_pos(srg, 0, 0);

    //键盘
    lv_obj_t * changekb = lv_keyboard_create(lv_scr_act());
    lv_keyboard_set_mode(changekb, LV_KEYBOARD_MODE_NUMBER);//设为数字模式
    //创建修改文本框
    change_price_textarea = lv_textarea_create(lv_scr_act());
    lv_obj_align(change_price_textarea, LV_ALIGN_CENTER, 0, -90);
    lv_obj_add_event_cb(change_price_textarea, lv_event_cb_t, LV_EVENT_ALL, changekb);
    lv_textarea_set_placeholder_text(change_price_textarea, "price");
    lv_textarea_set_one_line(change_price_textarea, true);//设置单行模式
    lv_obj_set_size(change_price_textarea, 200, 50);

    //确认按钮
    lv_obj_t * change_price_btn =  lv_btn_create(lv_scr_act());
    lv_obj_set_size(change_price_btn, 80, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_CENTER, 150, -90);
    lv_obj_t * change_price_label = lv_label_create(change_price_btn);
    lv_label_set_text(change_price_label, "enter");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);

    //返回按钮
    lv_obj_t * btn_back = lv_btn_create(lv_scr_act());//返回
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t * back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    //回调函数
    lv_obj_add_event_cb(btn_back, manage_goods, LV_EVENT_SHORT_CLICKED, p);//返回
    lv_obj_add_event_cb(change_price_btn, enter_change, LV_EVENT_SHORT_CLICKED, p);//确认购买
}

//管理员加商品
void manage_add(lv_event_t *e)
{
    struct link_node *p;
    p = e->user_data;
    p->number++;

    

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    /*选项卡列表*/
    lv_obj_t * tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);//创建选项卡并规定标签方向（为顶部）
    lv_obj_set_size(tabview, 800, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); //背景颜色

    //加一个选项卡标签Tab1,不显示
    lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "Welcome!");

    //定义一个部件，在部件里显示图片，按钮等
    lv_obj_t * temp = lv_obj_create(tab1);
    lv_obj_set_size(temp, 350, 350);
    lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
    lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

    //修改商品价格按钮
    lv_obj_t * change_price_btn =  lv_btn_create(tab1);
    lv_obj_set_size(change_price_btn, 100, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
    lv_obj_t * change_price_label = lv_label_create(change_price_btn);
    lv_obj_add_style(change_price_label,&lv_font_montserrat_14, 0);
    lv_label_set_text(change_price_label, "修改价格");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

    //删除商品按钮
    lv_obj_t * delete_btn =  lv_btn_create(tab1);
    lv_obj_set_size(delete_btn, 100, 80);
    lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t * delete_label = lv_label_create(delete_btn);
    lv_obj_add_style(delete_label,&lv_font_montserrat_14, 0);
    lv_label_set_text(delete_label, "删除商品");
    lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_goods, LV_EVENT_SHORT_CLICKED, p);

    lv_obj_t * add_num = lv_btn_create(temp);//加按钮
    lv_obj_t * sub_num = lv_btn_create(temp);//减按钮
    lv_obj_t * btn_back = lv_btn_create(temp);//返回
    lv_obj_t * img_picture  = lv_img_create(temp);//商品图片
    lv_obj_t * label_price  = lv_label_create(temp); //商品价格
    lv_obj_t * label_name   = lv_label_create(temp); //商品名
    lv_obj_t * label_Margin = lv_label_create(temp); //余量

    lv_img_set_src(img_picture, p->jpgpath); // 商品图片
    lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    char buf[128] = {"\0"};
    sprintf(buf, "%d", p->number); // 商品余量
    lv_label_set_text(label_Margin, buf);
    lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);

    // 显示标签--商品信息
    lv_obj_add_style(label_name,&lv_font_montserrat_14, 0);
    lv_label_set_text(label_name, p->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    sprintf(buf, "￥%.1f", p->price); // 商品价格
    lv_label_set_text(label_price, buf);
    lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 50);

    //加按钮
    lv_obj_set_size(add_num, 50, 50);
    lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t * add_label = lv_label_create(add_num);//按钮标签
    lv_label_set_text(add_label, LV_SYMBOL_PLUS);
    lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

    //减按钮
    lv_obj_set_size(sub_num, 50, 50);
    lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    lv_obj_t * sub_label = lv_label_create(sub_num);//按钮标签
    lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
    lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

    //返回按钮
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t * back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);//加商品
    lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);//减商品
    lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL);//返回

    lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);

}

//管理员减商品
void manage_redu(lv_event_t *e)
{
    struct link_node *p;
    p = e->user_data;
    if(p->number == 0)
    {
        return;
    }
    p->number--;

    

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    /*选项卡列表*/
    lv_obj_t * tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);
    lv_obj_set_size(tabview, 800, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); // 颜色

    //加一个标签选项卡Tab1,不显示
    lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "Welcome!");

    lv_obj_t * temp = lv_obj_create(tab1);
    lv_obj_set_size(temp, 350, 350);
    lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
    lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

    //修改商品价格按钮
    lv_obj_t * change_price_btn =  lv_btn_create(tab1);
    lv_obj_set_size(change_price_btn, 100, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
    lv_obj_t * change_price_label = lv_label_create(change_price_btn);
    lv_obj_add_style(change_price_label,&lv_font_montserrat_14, 0);
    lv_label_set_text(change_price_label, "修改价格");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

    //删除商品按钮
    lv_obj_t * delete_btn =  lv_btn_create(tab1);
    lv_obj_set_size(delete_btn, 100, 80);
    lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t * delete_label = lv_label_create(delete_btn);
    lv_obj_add_style(delete_label,&lv_font_montserrat_14, 0);
    lv_label_set_text(delete_label, "删除商品");
    lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_goods, LV_EVENT_SHORT_CLICKED, p);

    lv_obj_t * add_num = lv_btn_create(temp);//加按钮
    lv_obj_t * sub_num = lv_btn_create(temp);//减按钮
    lv_obj_t * btn_back = lv_btn_create(temp);//返回
    lv_obj_t * img_picture  = lv_img_create(temp);//商品图片
    lv_obj_t * label_price  = lv_label_create(temp); //商品价格
    lv_obj_t * label_name   = lv_label_create(temp); //商品名
    lv_obj_t * label_Margin = lv_label_create(temp); //余量

    lv_img_set_src(img_picture, p->jpgpath); // 商品图片
    lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    char buf[128] = {"\0"};
    sprintf(buf, "%d", p->number); // 商品余量
    lv_label_set_text(label_Margin, buf);
    lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);

    // 显示标签--商品信息
    lv_obj_add_style(label_name,&lv_font_montserrat_14, 0);
    lv_label_set_text(label_name, p->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    sprintf(buf, "￥%.1f", p->price); // 商品价格
    lv_label_set_text(label_price, buf);
    lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 50);

    //加按钮
    lv_obj_set_size(add_num, 50, 50);
    lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    
    lv_obj_t * add_label = lv_label_create(add_num);
    lv_label_set_text(add_label, LV_SYMBOL_PLUS);
    lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

    //减按钮
    lv_obj_set_size(sub_num, 50, 50);
    lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    
    lv_obj_t * sub_label = lv_label_create(sub_num);
    lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
    lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

    //返回按钮
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t * back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);//加商品
    lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);//减商品
    lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL);//减商品

    lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);

}

//管理员商品加减页面
void manage_goods(lv_event_t *e)
{
   

    struct link_node *p;
    p = e->user_data;

    lv_obj_clean(lv_scr_act()); // 清理屏幕

    /*选项卡列表*/
    lv_obj_t * tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_TOP, 0);
    lv_obj_set_size(tabview, 800, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFFFFFF), 0); // 颜色

    //加一个标签选项卡Tab1,不显示
    lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "Welcome!");
    //lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP); // 布局

    lv_obj_t * temp = lv_obj_create(tab1);
    lv_obj_set_size(temp, 350, 350);
    lv_obj_set_style_bg_color(temp, lv_color_hex(0xFFAC2B), 0);
    lv_obj_align(temp, LV_ALIGN_CENTER, 0, 0);

    //修改商品价格按钮
    lv_obj_t * change_price_btn =  lv_btn_create(tab1);
    lv_obj_set_size(change_price_btn, 100, 80);
    lv_obj_align(change_price_btn, LV_ALIGN_RIGHT_MID, -100, 0);
    lv_obj_t * change_price_label = lv_label_create(change_price_btn);
    lv_obj_add_style(change_price_label,&lv_font_montserrat_14, 0);
    lv_label_set_text(change_price_label, "修改价格");
    lv_obj_align(change_price_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(change_price_btn, change_price, LV_EVENT_SHORT_CLICKED, p);

    //删除商品按钮
    lv_obj_t * delete_btn =  lv_btn_create(tab1);
    lv_obj_set_size(delete_btn, 100, 80);
    lv_obj_align(delete_btn, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
    lv_obj_t * delete_label = lv_label_create(delete_btn);
    lv_obj_add_style(delete_label,&lv_font_montserrat_14, 0);
    lv_label_set_text(delete_label, "删除商品");
    lv_obj_align(delete_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(delete_btn, delete_goods, LV_EVENT_SHORT_CLICKED, p);

    lv_obj_t * add_num = lv_btn_create(temp);//加按钮
    lv_obj_t * sub_num = lv_btn_create(temp);//减按钮
    lv_obj_t * btn_back = lv_btn_create(temp);//返回
    lv_obj_t * img_picture  = lv_img_create(temp);//商品图片
    lv_obj_t * label_price  = lv_label_create(temp); //商品价格
    lv_obj_t * label_name   = lv_label_create(temp); //商品名
    lv_obj_t * label_Margin = lv_label_create(temp); //余量

    lv_img_set_src(img_picture, p->jpgpath); // 商品图片
    lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
    lv_obj_align(img_picture, LV_ALIGN_TOP_MID, 0, 0);

    char buf[128] = {"\0"};
    sprintf(buf, "%d", p->number); // 商品余量
    lv_label_set_text(label_Margin, buf);
    lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);

    // 显示标签--商品信息
    lv_obj_add_style(label_name,&lv_font_montserrat_14, 0);
    lv_label_set_text(label_name, p->cname); // 商品名
    lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

    sprintf(buf, "￥%.1f", p->price); // 商品价格
    lv_label_set_text(label_price, buf);
    lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 50);

    //加按钮
    lv_obj_set_size(add_num, 50, 50);
    lv_obj_align(add_num, LV_ALIGN_BOTTOM_RIGHT, 0, 0);

    lv_obj_t * add_label = lv_label_create(add_num);
    lv_label_set_text(add_label, LV_SYMBOL_PLUS);
    lv_obj_align(add_label, LV_ALIGN_CENTER, 0, 0);

    //减按钮
    lv_obj_set_size(sub_num, 50, 50);
    lv_obj_align(sub_num, LV_ALIGN_BOTTOM_LEFT, 0, 0);
    
    lv_obj_t * sub_label = lv_label_create(sub_num);
    lv_label_set_text(sub_label, LV_SYMBOL_MINUS);
    lv_obj_align(sub_label, LV_ALIGN_CENTER, 0, 0);

    //返回按钮
    lv_obj_set_size(btn_back, 60, 50);
    lv_obj_align(btn_back, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_t * back_label = lv_label_create(btn_back);
    lv_obj_align(back_label, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(back_label, "back");

    lv_obj_add_event_cb(add_num, manage_add, LV_EVENT_SHORT_CLICKED, p);//加商品
    lv_obj_add_event_cb(sub_num, manage_redu, LV_EVENT_SHORT_CLICKED, p);//减商品
    lv_obj_add_event_cb(btn_back, root_goods, LV_EVENT_SHORT_CLICKED, NULL);//返回
    
    lv_obj_clear_flag(temp, LV_OBJ_FLAG_SCROLLABLE);
}

//管理员商品管理页面
void root_goods(lv_event_t * e)
{
    

    lv_obj_clean(lv_scr_act()); // 清理屏幕
    
    //设置返回按钮
    lv_obj_t * back_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(back_btn, 50, 50);
    lv_obj_set_pos(back_btn, 750, 0);
    lv_obj_t * btn_label = lv_label_create(back_btn);
    lv_label_set_text(btn_label, "back");
    lv_obj_align(btn_label, LV_ALIGN_CENTER, 0, 0);
   

    //更新商品信息按钮
    lv_obj_t * update_btn = lv_btn_create(lv_scr_act());
    lv_obj_set_size(update_btn, 50, 50);
    lv_obj_set_pos(update_btn, 750, 215);
    lv_obj_t * update_label = lv_label_create(update_btn);
    lv_label_set_text(update_label, "update");
    lv_obj_align(update_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(update_btn, update_goods, LV_EVENT_SHORT_CLICKED, NULL);//商品信息更新到文件

    /*选项卡列表*/
    lv_obj_t * tabview;
    tabview = lv_tabview_create(lv_scr_act(), LV_DIR_LEFT, 0);
    lv_obj_set_size(tabview, 750, 480); // 设置选项卡列表的大小
    lv_obj_set_pos(tabview, 0, 0);
    lv_obj_set_style_bg_color(tabview, lv_color_hex(0xFF7F27), 0); // 颜色

    //选项卡Tab1
    lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "Welcome!");
    lv_obj_set_flex_flow(tab1, LV_FLEX_FLOW_ROW_WRAP); //弹性布局，自动帮你布局

    struct link_node *p = head->next;
    while(1)
    {   
        //先进行一次判断，没有商品就退出
        if(p == head)
        {
            printf("manage info complete\n");
            break;
        }
        lv_obj_t * temp = lv_obj_create(tab1);   
        lv_obj_set_size(temp, 160, 260); // 设置商品对象的大小
        lv_obj_t * label_name   = lv_label_create(temp); // 创建标签对象--商品名
        lv_obj_t * label_price  = lv_label_create(temp); // 创建标签对象--商品价格
        lv_obj_t * label_Margin = lv_label_create(temp); // 创建标签对象--商品余量
        lv_obj_t * img_picture  = lv_img_create(temp);   // 创建标签对象--商品照片

        // 显示标签--商品信息
        lv_obj_add_style(label_name,&lv_font_montserrat_14, 0);
        lv_label_set_text(label_name, p->cname); // 商品名
        lv_obj_align(label_name, LV_ALIGN_CENTER, 0, 30);

        char buf[128] = {"\0"};
        sprintf(buf, "%d", p->number); // 商品余量
        lv_label_set_text(label_Margin, buf);
        lv_obj_align(label_Margin, LV_ALIGN_CENTER, 0, 70);

        sprintf(buf, "￥%.1f", p->price); // 商品价格
        lv_label_set_text(label_price, buf);
        lv_obj_align(label_price, LV_ALIGN_CENTER, 0, 50);

        lv_img_set_src(img_picture, p->jpgpath); // 商品图片
        lv_obj_set_size(img_picture, 100, 128);  // 设置图片大小
        lv_obj_set_pos(img_picture, 10, 0);

        lv_obj_add_flag(img_picture, LV_OBJ_FLAG_CLICKABLE); // 使图片可点击
        lv_obj_add_event_cb(img_picture, manage_goods, LV_EVENT_SHORT_CLICKED, p);

        p = p->next;
        if(p == head)
        {
            printf("manage info complete\n");
            break;
        }
    }
    
    lv_obj_clear_flag(lv_tabview_get_content(tabview), LV_OBJ_FLAG_SCROLLABLE);
}

int main_mv(void)
{
//主代码
    time_t time;
    int sockfd;
    int ret;
    char recv_buff[256] = {0}; 
 
    //获取时间结构体
    struct timeval tv;
    struct tm* ptm;
    char time_string[40];
 
    //定义获取全部信息结构体
    struct all_info *goods_info;
    goods_info = malloc(sizeof(struct all_info));
 
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd == -1)
    {
        printf("sockfd fail\n");
        return -1;
    }
 
    //所以设置端口号可以复用,这两条语句放在 绑定bind 之前
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR,&optval, sizeof(optval));
 
    //服务端信息设置
    struct sockaddr_in serverAddr;//服务端
    serverAddr.sin_family = AF_INET;//地址族 IPV4协议
    serverAddr.sin_port = htons(8888);//主机端口号转成网络端口号
    serverAddr.sin_addr.s_addr = inet_addr("192.168.44.161");//主机ip转换为网络ip
 
    ret = bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(struct sockaddr_in));//绑定自己的ip与端口
    if(ret == -1)
    {
        printf("bind fail\n");
        return -1;
    }
    ret = listen(sockfd, 5);//监听,设置最多连接的客户端总数
    if(ret == -1)
    {
        printf("listen fail\n");
        return -1;
    }
 
    //客户端信息设置
    struct sockaddr_in clientAddr;//客户端
 
    int len = sizeof(struct sockaddr_in);
 
    int newCentfd = accept(sockfd, (struct sockaddr *)&clientAddr, &len);//等待客户端连接
    if(newCentfd == -1)
    {
        printf("accept fail\n");
        return -1;
    }
    
    //设置线程
    pthread_t thread;
    //设置线程分离属性
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    //创建线程,接受数据
    pthread_create(&thread, &attr, send_data, &newCentfd);
 
    //打印客户端ip与端口号
    printf("客户端ip:%s,端口号:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));
 
    while(1)
    {
        //接收客户端的数据
        ret = recv(newCentfd, recv_buff, sizeof(recv_buff), 0);
        if(ret == -1)
        {
            printf("recv fail\n");
            return -1;
        }
        if(ret == 0)
        {
            printf("客户端已经断开\n");
            break;
        }
 
        //读取一个字节，实际读取的是消息类型
        strncpy(&goods_info->type, recv_buff, 1);
        
 
        //如何消息类型为1时，为购买信息，将购买信息存到文件中
        if(strcmp(&goods_info->type, "1") == 0)
        {
            //将接收的数据进行拆分
            sscanf(recv_buff, "%c %s %d %f %s", &goods_info->type, goods_info->cname, &goods_info->number, &goods_info->price, goods_info->payment);
            
            memset(recv_buff, 0, sizeof(recv_buff));
 
            sprintf(recv_buff, "购买%s,总数%d,总金额%.1f元,%s", goods_info->cname, goods_info->number, goods_info->price, goods_info->payment);
            
 
            //获取时间
            gettimeofday(&tv, NULL);
            ptm = localtime (&(tv.tv_sec));
            strftime (time_string, sizeof(time_string), "%Y-%m-%d", ptm);//输出格式为: 2003-03-03
 
            //将购买信息存到文件中
            FILE *fp;
            fp = fopen("payment.txt", "a");
            if(fp == NULL)
            {
                perror("open fail");
                return -1;
            }
            fprintf(fp, "%s %s\n", time_string, recv_buff);
            fclose(fp);
            memset(goods_info, 0, sizeof(struct all_info));
            memset(time_string, 0, sizeof(time_string));
        }
 
        //如何消息类型为2时，为商品缺货信息
        if(strcmp(&goods_info->type, "2") == 0)
        {   
            sscanf(recv_buff, "%c %s", &goods_info->type, goods_info->cname);
            memset(recv_buff, 0, sizeof(recv_buff));
            sprintf(recv_buff, "%s已售完,请进行补货", goods_info->cname);
            printf("sell:%s\n", recv_buff);
            memset(goods_info, 0, sizeof(struct all_info));
        }
 
        usleep(100);
        memset(recv_buff, 0, sizeof(recv_buff));
    }
 
    close(newCentfd);
    close(sockfd);
    return 0;
}
       