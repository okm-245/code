#ifndef __TEST_H__
#define __TEST_H__
 
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
 
extern unsigned int *plcd;
void Display(int color, int x, int y);
int Lcd_Init();
void Dis_wh();
int Dis_pic(char *pic);
 
void lineation();
void background();
void black(int a, int b);
void white(int a, int b);
 
 
 
#endif