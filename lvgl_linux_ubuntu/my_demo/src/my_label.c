#include "../inc/my_label.h"


/**
  * @brief  显示标签
  * @note   None
  * @param  None
  * @retval None
  */
void MY_LABEL_Show1(void)
{   
    // 一、第一个标签对象
    // 1、创建标签对象     
    lv_obj_t * label1 = lv_label_create(lv_scr_act());
    
    // 2、设置长文本的模式  直接正常显示(会换行)       
    lv_label_set_long_mode(label1,  LV_LABEL_LONG_WRAP);   
    
    // 3、设置文本颜色是否生效 #0000ff Re-color#  文本会变成 蓝色 
    lv_label_set_recolor(label1, true);                     
    
    // 4、设置标签的文字  
    lv_label_set_text(label1, "#0000ff Re-color# #ff00ff words# #ff0000 of a# label, align the lines to the center "
                              "and wrap long text automatically.");
    // 5、设置标签的宽度                                                                                      
    lv_obj_set_width(label1, 150);  /*Set smaller width to make the lines wrap*/
    
    // 6、设置央样式文本的对齐规则 
    lv_obj_set_style_text_align(label1, LV_TEXT_ALIGN_CENTER, 0);
    
    // 7、设置对象的对齐规则  
    lv_obj_align(label1, LV_ALIGN_CENTER, 0, -40);

 
     // 二、第二个标签对象
    // 1、创建一个标签对象 
    lv_obj_t * label2 = lv_label_create(lv_scr_act());
    
    // 2、设置长文本，为滚动显示模式(不会换行，一行显示)  
    lv_label_set_long_mode(label2, LV_LABEL_LONG_SCROLL_CIRCULAR);     /*Circular scroll*/
    
    // 3、设置宽度 
    lv_obj_set_width(label2, 150);
    
    // 4、设置标签的内容 
    lv_label_set_text(label2, "It is a circularly scrolling text. ");
    
    // 5、设置标签对齐规则 
    lv_obj_align(label2, LV_ALIGN_CENTER, 0, 40);
}


