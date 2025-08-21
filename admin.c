#include <stdio.h>
#include <string.h>
#include <termios.h> // 用于密码隐藏
#include <unistd.h>
#include "admin.h"
#include "common.h"
#include "member.h"

#define PASSWORD_FILE "system/admin_passwd" 

// 简单的密码输入函数，不回显
void get_password(char *password, int max_length) {
    struct termios oldt, newt;
    int i = 0;
    char ch;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    while (i < max_length - 1 && (ch = getchar()) != '\n' && ch != EOF) {
        password[i++] = ch;
    }
    password[i] = '\0';

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    printf("\n");
}

int admin_login(void) {
    char username[50];
    char password[50];
    char stored_password[50] = ADMIN_PASSWORD; // 从文件读取更好

    printf("\n=== 管理员登录 ===\n");
    printf("用户名: ");
    scanf("%49s", username);
    getchar(); // 清除缓冲区

    printf("密码: ");
    get_password(password, sizeof(password));

    // 简单的验证
    if (strcmp(username, "admin") == 0 && strcmp(password, stored_password) == 0) {
        printf("登录成功！\n");
   //   speak_text("管理员登录成功");
        return 1;
    } else {
        printf("用户名或密码错误！\n");
        return 0;
    }
}
