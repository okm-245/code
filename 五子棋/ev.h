#ifndef __EV_H__
#define __EV_H__
 
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/input.h>
 
int Get_ev(int *x,int *y);
void local_init();
void judge();
 
 
#endif