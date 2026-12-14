#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define FIFO1_FILE "/home/okm/fifo1"   // 写
#define FIFO2_FILE "/home/okm/fifo2"   // 读

int main(int argc, char const *argv[])
{
    pid_t pid = fork();
    if (pid > 0)
    {
        // 如果 FIFO1_FILE 不存在
        if (access(FIFO1_FILE, F_OK) == -1)
        {
            // 创建名为 FIFO1_FILE 的具名管道
            if (mkfifo(FIFO1_FILE, 0777) == -1)
            {
                // 打印创建具名管道错误信息
                printf("PROBLEM: mkfifo fifo1 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
                return -1;
            }
        }

        // 打开 FIFO1_FILE 具名管道用于读写
        int fifo1_fd = open(FIFO1_FILE, O_RDWR);
        if (fifo1_fd == -1)
        {
            // 打印打开具名管道错误信息
            printf("PROBLEM: open fifo1 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
            return -2;
        }

        while (1)
        {
            // 提示用户输入要发送的数据
            printf("请输入要发送的数据:\n");
            char send_buf[1024] = {0};
            scanf("%s", send_buf);
            while (getchar()!= '\n');

            // 如果输入为“send_file:”，表示要发送文件
            if (strcmp(send_buf, "send_file:") == 0)
            {
                char filename[1024];
                // 提示用户输入要发送的文件名
                printf("请输入要发送的文件名：\n");
                scanf("%s", filename);

                FILE *file = fopen(filename, "r");
                if (file)
                {
                    // 移动文件指针到文件末尾，获取文件大小
                    fseek(file, 0, SEEK_END);
                    long file_size = ftell(file);
                    // 将文件指针移回文件开头
                    fseek(file, 0, SEEK_SET);

                    char file_content[file_size + 1];
                    // 读取文件内容到 file_content
                    fread(file_content, 1, file_size, file);
                    file_content[file_size] = '\0';

                    char message[1024 + file_size];
                    // 构造包含文件名和文件内容的消息
                    sprintf(message, "file:%s:%s", filename, file_content);

                    // 将消息写入具名管道
                    write(fifo1_fd, message, strlen(message));
                    fclose(file);
                }
                else
                {
                    // 打印打开文件失败的错误信息
                    perror("打开文件失败");
                }
            }
            else
            {
                // 将普通消息写入具名管道
                write(fifo1_fd, send_buf, strlen(send_buf));
                if (strcmp(send_buf, "exit") == 0)
                    break;
            }
        }

        // 关闭具名管道
        close(fifo1_fd);
    }
    else if (pid == 0)
    {
        // 如果 FIFO2_FILE 不存在
        if (access(FIFO2_FILE, F_OK) == -1)
        {
            // 创建名为 FIFO2_FILE 的具名管道
            if (mkfifo(FIFO2_FILE, 0777) == -1)
            {
                // 打印创建具名管道错误信息
                printf("PROBLEM: mkfifo fifo2 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
                return -3;
            }
        }

        // 打开 FIFO2_FILE 具名管道用于读写
        int fifo2_fd = open(FIFO2_FILE, O_RDWR);
        if (fifo2_fd == -1)
        {
            // 打印打开具名管道错误信息
            printf("PROBLEM: open fifo2 error; REASON: %s; LINE: %d;\n", strerror(errno), __LINE__);
            return -4;
        }

        while (1)
        {
            char recv_buf[1024] = {0};
            // 从具名管道读取数据
            read(fifo2_fd, recv_buf, sizeof(recv_buf));
            if (strncmp(recv_buf, "file:", 5) == 0)
            {
                // 解析接收到的消息，提取文件名和文件内容
                char *filename = strtok(recv_buf + 5, ":");
                char *content = strtok(NULL, ":");

                FILE *file = fopen(filename, "w");
                if (file)
                {
                    // 将接收到的文件内容写入新文件
                    fputs(content, file);
                    fclose(file);
                    // 打印文件保存完成的信息
                    printf("接收到并保存文件 %s 完成。\n", filename);
                }
                else
                {
                    // 打印打开文件失败的错误信息
                    perror("打开文件失败");
                }
            }
            else
            {
                // 打印接收到的普通消息
                printf("从 fifo2 具名管道文件接收到的数据为: %s\n", recv_buf);
                if (strcmp(recv_buf, "exit") == 0)
                    break;
            }
        }

        // 关闭具名管道
        close(fifo2_fd);
    }

    return 0;
}