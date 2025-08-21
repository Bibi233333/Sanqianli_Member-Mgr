#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "member.h"
#include "admin.h"


void front_desk_menu(void);
void back_desk_menu(void);



int main() {
    int choice;

    
    while(1) {
        system("clear");
	printf("\n=== 欢迎来到三千里烧烤会员信息管理系统 ===\n");
        printf("\n请选择系统类型:\n");
        printf("1. 前台会员系统\n");
        printf("2. 后台管理系统\n");
        printf("0. 退出系统\n");
        printf("请选择: ");
        
        if (scanf("%d", &choice) != 1) {
            while(getchar() != '\n'); // 清空输入缓冲区
            continue;
        }
        getchar(); // 吃掉回车符

        switch(choice) {
            case 1:
                front_desk_menu();
                break;
            case 2:
                back_desk_menu();
                break;
            case 0:
                printf("感谢使用，再见！\n");
                return 0;
            default:
                printf("无效选择，请重新输入！\n");
                press_any_key();
        }
    }
    return 0;
}

void front_desk_menu(void) {
    int choice;
    do {
        system("clear");
        printf("\n=== 前台会员系统 ===\n");
        printf("1. 刷卡查询\n");
        printf("2. 输入查询\n");
        printf("3. 会员注册\n");
        printf("4. 会员消费\n");
        printf("0. 返回主菜单\n");
        printf("请选择: ");
        
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1:
                member_show(); // 原有的刷卡函数
                break;
            case 2:
                member_show_by_input(); // 新增的输入查询
                break;
            case 3:
                member_reg(); // 注册
                break;
            case 4:
                member_consume(); // 消费
                break;
            case 0:
                break;
            default:
                printf("无效选择！\n");
                press_any_key();
        }
    } while(choice != 0);
}

void back_desk_menu(void) {
    // 首先验证管理员身份
    if (!admin_login()) {
        printf("管理员登录失败！\n");
        press_any_key();
        return;
    }

    int choice;
    do {
        system("clear");
        printf("\n=== 后台管理系统 ===\n");
        printf("1. 查询所有会员\n");
        printf("2. 注销会员\n");
        printf("3. 修改会员信息\n");
        printf("0. 返回主菜单\n");
        printf("请选择: ");
        
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1:
                admin_query_members();
                break;
            case 2:
                member_del();
                break;
            case 3:
                member_update();
                break;
            case 0:
                break;
            default:
                printf("无效选择！\n");
                press_any_key();
        }
    } while(choice != 0);
}

