#ifndef __LCD_H__
#define __LCD_H__

#define LCD_WIDTH 	800
#define LCD_HEIGHT 	480
#define RGB(r, g, b) ((r << 16) | (g << 8) | b)
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof(arr[0]))

typedef short WORD;
typedef int DWORD;
typedef long LONG;



extern int lcd_draw_pokemon(const char *pathname, int x, int y);

extern void lcd_fill(int x, int y, int width, int height, unsigned int color);
extern void lcd_clear(unsigned int color);
extern void lcd_draw_point(int x, int y, unsigned int color);
extern unsigned int lcd_read_point(int x, int y);
extern int lcd_font_select(const char *pathname);
extern int lcd_draw_string(const char *str,int x,int y,unsigned int color,unsigned int font_size);
int lcd_draw_bmp_scale(int x, int y, const char *path_name);


extern unsigned int *g_fb;

int utf8_strlen(const char* str,unsigned int *cn_total,unsigned int *en_total) ;


#endif