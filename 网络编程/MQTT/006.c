#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/select.h>

int main() {
    // 创建 UDP 套接字
    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket < 0) {
        perror("创建 UDP 套接字失败");
        return -1;
    }

    // 设置本地地址信息并绑定
    struct sockaddr_in local_addr;
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(8888);
    local_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(udp_socket, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0) {
        perror("绑定 UDP 套接字失败");
        close(udp_socket);
        return -2;
    }

    fd_set readfds;
    int max_fd = udp_socket;

    while (1) {
        // 清空监听集合
        FD_ZERO(&readfds);

        // 将标准输入和 UDP 套接字加入监听集合
        FD_SET(0, &readfds);
        FD_SET(udp_socket, &readfds);

        printf("正在监听中.........\n");
        int ret = select(max_fd + 1, &readfds, NULL, NULL, NULL);
        if (ret > 0) {
            printf("有活跃描述符！赶紧处理\n");

            // 判断标准输入是否活跃
            if (FD_ISSET(0, &readfds)) {
                char buf[1024] = {0};
                fgets(buf, 1024, stdin);

                // 去除换行符
                buf[strcspn(buf, "\n")] = '\0';

                // 设置目标地址信息（调试助手地址，这里假设目标 IP 为 127.0.0.1）
                struct sockaddr_in dest_addr;
                dest_addr.sin_family = AF_INET;
                dest_addr.sin_port = htons(8888);
                dest_addr.sin_addr.s_addr = inet_addr("192.168.44.159");

                // 发送数据到调试助手
                sendto(udp_socket, buf, strlen(buf), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
                printf("标准输入数据: %s\n", buf);
            }

            // 判断 UDP 套接字是否活跃
            if (FD_ISSET(udp_socket, &readfds)) {
                char buf[1024] = {0};
                socklen_t addr_len = sizeof(struct sockaddr_in);
                int n = recvfrom(udp_socket, buf, 1024, 0, NULL, NULL);
                if (n > 0) {
                    printf("UDP 客户端网络数据: %s\n", buf);
                }
            }
        }
    }

    // 关闭 UDP 套接字
    close(udp_socket);

    return 0;
}