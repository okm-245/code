#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#define FIFO_NAME "/tmp/1.mp4"

// 打开具名管道
int open_fifo() {
    int fd;
    if (access(FIFO_NAME, F_OK) == -1) {
        if (mkfifo(FIFO_NAME, 0666) == -1) {
            perror("mkfifo error");
            return -1;
        }
    }
    fd = open(FIFO_NAME, O_WRONLY);
    if (fd == -1) {
        perror("open fifo error");
        return -1;
    }
    return fd;
}

// 关闭具名管道
void close_fifo(int fd) {
    close(fd);
}

// 播放视频
void start_movie(const char *movie_path) {
    int fifo_fd = open_fifo();
    if (fifo_fd == -1) {
        return;
    }
    char command[256];
    snprintf(command, sizeof(command), "mplayer -slave -quiet -input file=%s %s &", FIFO_NAME, movie_path);
    system(command);
    close_fifo(fifo_fd);
}

// 调整音量
void adjust_volume(int volume) {
    int fifo_fd = open_fifo();
    if (fifo_fd == -1) {
        return;
    }
    char command[256];
    snprintf(command, sizeof(command), "volume %d\n", volume);
    write(fifo_fd, command, strlen(command));
    close_fifo(fifo_fd);
}

// 暂停/继续播放
void pause_play() {
    int fifo_fd = open_fifo();
    if (fifo_fd == -1) {
        return;
    }
    char command[] = "pause\n";
    write(fifo_fd, command, strlen(command));
    close_fifo(fifo_fd);
}

// 快进/快退
void seek_video(int seconds) {
    int fifo_fd = open_fifo();
    if (fifo_fd == -1) {
        return;
    }
    char command[256];
    snprintf(command, sizeof(command), "seek %d\n", seconds);
    write(fifo_fd, command, strlen(command));
    close_fifo(fifo_fd);
}

// 退出播放
void quit_play() {
    int fifo_fd = open_fifo();
    if (fifo_fd == -1) {
        return;
    }
    char command[] = "quit\n";
    write(fifo_fd, command, strlen(command));
    close_fifo(fifo_fd);
}

int main() {
    // 播放一个视频
    start_movie("/path/to/your/movie.mp4");

    // 调整音量为 50
    adjust_volume(50);

    // 暂停播放
    pause_play();

    // 快进 10 秒
    seek_video(10);

    // 继续播放
    pause_play();

    // 退出播放
    quit_play();

    return 0;
}