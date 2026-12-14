#include <sys/stat.h> // 包含sys/stat.h以使用stat函数
#include <dirent.h>   // 包含dirent.h以使用目录操作函数
#include <fcntl.h>    // 包含fcntl.h以使用文件控制选项
#include <stdio.h>    // 包含stdio.h以使用标准输入输出函数
#include <unistd.h>   // 包含unistd.h以使用POSIX标准函数
#include <string.h>   // 包含string.h以使用字符串处理函数

int remove_dir(const char *dir)
{
    char dir_name[128];   // 定义一个足够大的字符数组来存储路径名
    DIR *dirp;            // 定义一个DIR类型的变量来打开目录
    struct dirent *dp;    // 定义一个dirent类型的变量来读取目录内容
    struct stat dir_stat; // 定义一个stat结构体来获取目录状态信息

    if (access(dir, F_OK) != 0)
    {
        return 0; // 如果目录不存在，则直接返回0
    }

    if (stat(dir, &dir_stat) < 0)
    {
        perror("无法获取目录状态信息！"); // 如果无法获取目录状态信息，则打印错误信息并返回-1
        return -1;
    }

    if (S_ISREG(dir_stat.st_mode))
    {
        // 如果目录是普通文件，则直接删除
        if (remove(dir) != 0)
        {
            perror("删除文件失败！"); // 如果删除失败，则打印错误信息并返回-1
            return -1;
        }
    }
    else if (S_ISDIR(dir_stat.st_mode))
    {
        dirp = opendir(dir); // 打开目录
        if (dirp == NULL)
        {
            perror("无法打开目录！"); // 如果无法打开目录，则打印错误信息并返回-1
            return -1;
        }

        while ((dp = readdir(dirp)) != NULL)
        {
            if (strcmp(dp->d_name, ".") == 0 || strcmp(dp->d_name, "..") == 0)
            {
                continue; // 忽略当前目录和上级目录的链接
            }
            printf(dir_name, sizeof(dir_name), "%s/%s", dir, dp->d_name); // 构造完整的路径名
            if (remove_dir(dir_name) != 0)
            {
                perror("删除目录时出错！"); // 如果递归删除失败，则打印错误信息并关闭目录句柄
                closedir(dirp);
                return -1;
            }
        }

        closedir(dirp); // 关闭目录句柄
        if (rmdir(dir) != 0)
        {
            perror("删除目录时出错！"); // 如果删除空目录失败，则打印错误信息并返回-1
            return -1;
        }
    }
    else
    {
        perror("目录类型未知!"); // 如果目录类型未知，则打印错误信息并返回-1
        return -1;
    }

    return 0; // 如果一切顺利，则返回0
}

int main(int argc, char const *argv[])
{
    // 示例：创建和删除目录
    printf("Creating directories...\n");
    mkdir("/home/okm/a", 0755);   // 创建目录a，并设置权限为0755
    mkdir("/home/okm/a/b", 0755); // 创建目录a/b，并设置权限为0755

    sleep(5); // 等待文件系统更新

    printf("删除目录 /home/gec/a...\n");
    if (remove_dir("/home/gec/a") != 0)
    {
        fprintf(stderr, "删除目录失败\n"); // 如果删除目录失败，则打印错误信息
    }

    return 0; // 如果一切顺利，则返回0
}