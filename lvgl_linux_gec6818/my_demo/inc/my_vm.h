#ifndef __MY_VM_H        // 定义以防止递归包含
#define __MY_VM_H


#include <stdio.h>
#include "lvgl/lvgl.h"
#include "lvgl/demos/lv_demos.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>



// //节点结构体
// struct link_node
// {
//     char jpgpath[128];                  //存放图片路径名
//     char cname[64];                     //中文商品名
//     char name[32];                      //英文商品名
//     float price;                        //商品价格
//     int number;                         //商品数量
 
//     struct link_node *next;             //用来存放下一个节点
//     struct link_node *prve;             //用来存放上一个节点
// };
 
// //大结构体存放一个商品信息的节点与购买的数量
// struct buy_info
// {
//     struct link_node *node;//商品节点
//     int sum_goods; //总购买数量
// };


struct link_node *request_link_node(void);
 extern void insert_node_to_list_tail(struct link_node *head, struct link_node *node);
extern int remove_link_node(struct link_node *head_node, struct link_node *del_node);
 extern void goods_info(void);
  static void ta_event_cb(lv_event_t * e);
 extern void delete_goods(lv_event_t * e);
 extern void update_goods(lv_event_t * e);
 extern void enter_change(lv_event_t * e);
 extern void change_price(lv_event_t * e);
 extern void manage_add(lv_event_t *e);
 extern void manage_redu(lv_event_t *e);
 extern void manage_goods(lv_event_t *e);
 extern void root_goods(lv_event_t * e);
  static void login_btn_event_cb( lv_event_t * e);
  static void Root_login(lv_event_t * e);
 extern void goods_add(lv_event_t * e);
 extern void goods_redu(lv_event_t * e);
 extern void decide_buy(lv_event_t * e);
 extern void wechat_success(lv_event_t * e);
 extern void alipay_success(lv_event_t * e);
 extern void goods_Choose(lv_event_t * e);
 extern void goods_search_Choose(struct link_node *node);
 extern void search_box(void);
 extern void chack_search(lv_event_t * e);
 extern void search_goods(lv_event_t * e);
 extern void lvgl_tab(lv_event_t * e);
 extern void Advertisement(void);
 extern void *recv_data(void *arg);
extern int my_vm(void);
extern uint32_t custom_tick_get(void);

#endif

