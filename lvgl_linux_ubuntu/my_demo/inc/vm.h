#ifndef __VM_H        // 定义以防止递归包含
#define __VM_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

extern int main_vm(void);

#endif