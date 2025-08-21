#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "member.h"
#include "common.h"


// 定义会员信息目录
#define MEMBER_INFO_FILE "huiyuanxinxi/member_info.dat"
#define MEMBER_ID_BASE   100001
#define ADMIN_PASSWORD "123456"


// 计算会员类型
MemberType calculate_member_type(double total_consumption) {
    if (total_consumption >= 100000) return SUPREME;
    if (total_consumption >= 10000) return DIAMOND;
    if (total_consumption >= 5000) return PLATINUM;
    if (total_consumption >= 1000) return GOLD;
    if (total_consumption >= 500) return SILVER;
    return BRONZE;
}


// 获取折扣率
double get_discount_rate(MemberType type) {
    switch (type) {
        case BRONZE:  return 0.99;   
        case SILVER:  return 0.95;
        case GOLD:    return 0.9;
        case PLATINUM:return 0.85;
        case DIAMOND: return 0.8;
        case SUPREME: return 0.7;
        default:      return 1.0;
    }
}


// 获取会员类型名称
const char* get_member_type_name(MemberType type) {
    switch (type) {
        case BRONZE:   return "黑铁会员";
        case SILVER:   return "白银会员";
        case GOLD:     return "黄金会员";
        case PLATINUM: return "铂金会员";
        case DIAMOND:  return "黑金会员";
        case SUPREME:  return "至尊会员";
        default:       return "未知类型";
    }
}


/*
// 语音播报函数 
void speak_text(const char* text) {
    char command[512];
    // -s 速度 -p 音调 -a 音量 -v 语音
    snprintf(command, sizeof(command), "espeak -v zh \"%s\" --stdout | aplay 2>/dev/null", text);
    system(command);
}
*/


void print_member_info(const member_info* mi);


// 添加会员ID
unsigned int get_new_mid(void)
{
	member_info mi = {0};
	unsigned int mid;

	FILE* fp = fopen(MEMBER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		return MEMBER_ID_BASE;	// 返回初始ID
	}
	
	// 检查文件大小
	fseek(fp, 0, SEEK_END);
	long file_size = ftell(fp);
	rewind(fp);	// 重置文件指针

	if(file_size >= (long)sizeof(mi))
	{
	 // 读取最后一条记录
	 fseek(fp, -sizeof(mi), SEEK_END);
	 if(fread(&mi, sizeof(mi), 1, fp) == 1)
	{
		mid = mi.mid + 1;
	}
	else
	{
		mid = MEMBER_ID_BASE;
	}
}	
else
{
	mid = MEMBER_ID_BASE;
}

	fclose(fp);
	return mid;
}



void member_reg(void)
{
	member_info mi = {0};
	struct tm birthtime = {0};
	char birthday_str[11];

	printf("\n===新会员注册===\n\n");
	printf("卡号(10位数字)：");
	scanf("%10s", mi.card_num);
	getchar();

	printf("姓名：");
	fgets(mi.name, sizeof(mi.name), stdin);
        mi.name[strcspn(mi.name, "\n")] = 0;

	printf("性别（1-女,2-男,0-保密）：");
	int sex_input;
        scanf("%d", &sex_input);
        mi.sex = sex_input;
        getchar();

	printf("生日 (YYYY-MM-DD): ");
        scanf("%10s", birthday_str);
        getchar();
        // 解析生日字符串为tm结构，再转为time_t
        sscanf(birthday_str, "%d-%d-%d", &birthtime.tm_year, &birthtime.tm_mon, &birthtime.tm_mday);
        birthtime.tm_year -= 1900; // tm_year从1900年开始
        birthtime.tm_mon -= 1;     // tm_mon从0开始
        mi.birthday = mktime(&birthtime);

	printf("手机号: ");
        scanf("%19s", mi.phone);
        getchar();
	
	printf("初始余额：");
	scanf("%ld",&mi.balance);
	getchar();

	mi.mid = get_new_mid();
	mi.reg_time = time(NULL); // 设置注册时间为当前时间
        mi.total_consumption = 0.0;
        mi.type = BRONZE;
        mi.discount_rate = get_discount_rate(mi.type);
	mi.delete_state = 0;
	mi.points = 0;

	FILE* fp = fopen(MEMBER_INFO_FILE, "ab");
	
	if(fp == NULL)
	{	
		perror("打开文件失败");
		perror("会员注册失败\n");
		press_any_key();
		return;
	}

	if(fwrite(&mi, sizeof(mi), 1, fp) == 1){
	  printf("\n注册成功！\n");
          printf("会员ID: %u\n", mi.mid);
          printf("会员卡号: %s\n", mi.card_num);
      //  speak_text("会员注册成功"); // 语音提示
        } else {
          printf("\n注册失败！\n");
        }

        fclose(fp);
        press_any_key();
}


void member_show(void) {
    member_info mi;
    char card_num[11];

    system("clear");
    printf("\n会员请刷卡！\n");
    scanf("%10s", card_num);  // 限制输入长度
    getchar();

    system("clear");

    FILE* fp = fopen(MEMBER_INFO_FILE, "rb");
    if(fp == NULL) {
        printf("\n卡片未注册，请联系工作人员处理！\n");
        press_any_key();
        return;
    }

    int found = 0;
    while(fread(&mi, sizeof(mi), 1, fp) == 1) {
        if(strcmp(mi.card_num, card_num) == 0) {
            found = 1;
            break;
        }
    }
    fclose(fp);

    if(!found) {
        printf("\n卡片未注册，请联系工作人员处理！\n");
    } else {
        if(mi.delete_state == 1) {
            printf("\n此卡已注销，请联系工作人员处理！\n");
        } else {
            printf("\n尊贵的会员，您的个人信息如下：\n\n");
            print_member_info(&mi);
        }
    }
    press_any_key();
}


void member_show_by_input(void) {
    char input[50];
    member_info mi;
    int found = 0;

    system("clear");
    printf("\n=== 会员信息查询 ===\n");
    printf("请输入您的会员ID、卡号或手机号: ");
    scanf("%49s", input);
    getchar();

    FILE* fp = fopen(MEMBER_INFO_FILE, "rb");
    if (fp == NULL) {
        printf("系统错误，无法读取会员数据。\n");
        press_any_key();
        return;
    }

    while (fread(&mi, sizeof(mi), 1, fp) == 1) {
        if (mi.delete_state) continue; // 跳过已注销的

        // 检查输入是否匹配ID、卡号或手机号
        if (strcmp(input, mi.card_num) == 0 || 
            strcmp(input, mi.phone) == 0 || 
            (atoi(input) > 0 && (unsigned int)atoi(input) == mi.mid)) {
            found = 1;
            break;
        }
    }
    fclose(fp);

    system("clear");
    if (found) {
        printf("\n尊贵的%s，您的个人信息如下：\n", get_member_type_name(mi.type));
        print_member_info(&mi);
//       speak_text("查询成功"); // 简单语音提示
    } else {
        printf("\n未找到匹配的会员信息，请检查输入或联系工作人员。\n");
    }
    press_any_key();
}


void member_consume(void) {
    char input[50];
    double amount;
    member_info mi;
    int found = 0;
    long file_pos;

    system("clear");
    printf("\n=== 会员消费 ===\n");
    printf("请输入会员ID、卡号或手机号: ");
    scanf("%49s", input);
    getchar();

    FILE* fp = fopen(MEMBER_INFO_FILE, "r+b");
    if (fp == NULL) {
        printf("系统错误，无法读取会员数据。\n");
        press_any_key();
        return;
    }

    while (fread(&mi, sizeof(mi), 1, fp) == 1) {
        if (mi.delete_state) continue;

        if (strcmp(input, mi.card_num) == 0 || 
            strcmp(input, mi.phone) == 0 || 
            (atoi(input) > 0 && (unsigned int)atoi(input) == mi.mid)) {
            found = 1;
            file_pos = ftell(fp) - sizeof(mi); // 记录当前位置
            break;
        }
    }

    if (!found) {
        printf("未找到有效会员！\n");
        fclose(fp);
        press_any_key();
        return;
    }

    printf("当前会员: %s (余额: %.2lf)\n", mi.name, (double)mi.balance / 100.0); // 假设余额以分为单位存储
    printf("请输入消费金额: ");
    scanf("%lf", &amount);
    getchar();

    if (amount <= 0) {
        printf("金额无效！\n");
        fclose(fp);
        press_any_key();
        return;
    }

    // 计算折后价和实际支付金额
    double discounted_amount = amount * mi.discount_rate;
    long amount_in_cents = (long)(discounted_amount * 100); // 转为分

    if (mi.balance < amount_in_cents) {
        printf("余额不足！\n");
        char speech[100];
        snprintf(speech, sizeof(speech), "余额不足，当前余额%.2lf元", (double)mi.balance / 100.0);
 //       speak_text(speech);
        fclose(fp);
        press_any_key();
        return;
    }

    // 更新会员信息
    mi.balance -= amount_in_cents;
    mi.total_consumption += discounted_amount;
    mi.points += (long)(discounted_amount); // 假设1元1积分
    MemberType old_type = mi.type;
    mi.type = calculate_member_type(mi.total_consumption);
    mi.discount_rate = get_discount_rate(mi.type);

    // 写回文件
    fseek(fp, file_pos, SEEK_SET);
    fwrite(&mi, sizeof(mi), 1, fp);
    fclose(fp);

    printf("\n消费成功！\n");
    printf("原价: ¥%.2lf\n", amount);
    printf("折扣: %.1f折\n", mi.discount_rate * 10);
    printf("实付: ¥%.2lf\n", discounted_amount);
    printf("余额: ¥%.2lf\n", (double)mi.balance / 100.0);
    printf("累计消费: ¥%.2lf\n", mi.total_consumption);
    if (old_type != mi.type) {
        printf("恭喜您升级为%s！\n", get_member_type_name(mi.type));
    }

    // 构建语音播报内容
    char speech_text[256];
    snprintf(speech_text, sizeof(speech_text), 
             "消费成功，实付%.2lf元，欢迎下次光临", 
             discounted_amount);
  //  speak_text(speech_text);

    press_any_key();
}
	

// 将time_t格式的时间转换为可读字符串
void format_time(time_t t, char* buffer, size_t buffer_size) {
    if (t == 0) {
        strncpy(buffer, "未知", buffer_size);
        return;
    }
    struct tm* tm_info = localtime(&t);
    strftime(buffer, buffer_size, "%Y-%m-%d", tm_info);
}

// 修改会员信息 (管理员权限)
void member_update(void) {
    char input[50];
    member_info mi;
    int found = 0;
    long file_pos;
    int field_choice;
    char new_name[50];
    int new_sex;
    char new_phone[20];
    char new_birthday_str[11];
    struct tm new_birthtime = {0};
    long new_balance;

    system("clear");
    printf("\n=== 修改会员信息 ===\n");
    printf("请输入要修改的会员的卡号、会员ID或手机号: ");
    scanf("%49s", input);
    getchar();

    FILE* fp = fopen(MEMBER_INFO_FILE, "r+b");
    if (fp == NULL) {
        printf("系统错误，无法读取会员数据。\n");
        press_any_key();
        return;
    }

    // 查找会员
    while (fread(&mi, sizeof(mi), 1, fp) == 1) {
        if (mi.delete_state) continue;

        if (strcmp(input, mi.card_num) == 0 || 
            strcmp(input, mi.phone) == 0 || 
            (atoi(input) > 0 && (unsigned int)atoi(input) == mi.mid)) {
            found = 1;
            file_pos = ftell(fp) - sizeof(mi);
            break;
        }
    }

    if (!found) {
        printf("未找到该会员！\n");
        fclose(fp);
        press_any_key();
        return;
    }

    // 显示当前信息
    printf("\n当前会员信息：\n");
    print_member_info(&mi);

    // 选择要修改的字段
    printf("\n请选择要修改的信息：\n");
    printf("1. 姓名\n");
    printf("2. 性别\n");
    printf("3. 手机号\n");
    printf("4. 生日\n");
    printf("5. 余额\n");
    printf("0. 取消\n");
    printf("请选择: ");
    
    scanf("%d", &field_choice);
    getchar();

    switch (field_choice) {
        case 1:
            printf("请输入新的姓名: ");
            fgets(new_name, sizeof(new_name), stdin);
            new_name[strcspn(new_name, "\n")] = 0;
            strncpy(mi.name, new_name, sizeof(mi.name));
            break;
            
        case 2:
            printf("请输入新的性别 (1-女, 2-男, 0-未知): ");
            scanf("%d", &new_sex);
            getchar();
            mi.sex = (MemberSex)new_sex;
            break;
            
        case 3:
            printf("请输入新的手机号: ");
            scanf("%19s", new_phone);
            getchar();
            strncpy(mi.phone, new_phone, sizeof(mi.phone));
            break;
            
        case 4:
            printf("请输入新的生日 (YYYY-MM-DD): ");
            scanf("%10s", new_birthday_str);
            getchar();
            sscanf(new_birthday_str, "%d-%d-%d", 
                  &new_birthtime.tm_year, &new_birthtime.tm_mon, &new_birthtime.tm_mday);
            new_birthtime.tm_year -= 1900;
            new_birthtime.tm_mon -= 1;
            mi.birthday = mktime(&new_birthtime);
            break;
            
        case 5:
            printf("请输入新的余额: ");
            scanf("%ld", &new_balance);
            getchar();
            mi.balance = new_balance;
            break;
            
        case 0:
            printf("取消修改。\n");
            fclose(fp);
            press_any_key();
            return;
            
        default:
            printf("无效选择！\n");
            fclose(fp);
            press_any_key();
            return;
    }

    // 写回文件
    fseek(fp, file_pos, SEEK_SET);
    if (fwrite(&mi, sizeof(mi), 1, fp) == 1) {
        printf("\n会员信息更新成功！\n");
    } else {
        printf("\n更新失败！\n");
    }

    fclose(fp);
    press_any_key();
}

// 管理员查询所有会员信息
void admin_query_members(void) {
    member_info mi;
    char search_input[50];
    int search_option;
    int found_count = 0;
    char birthday_str[20];
    char reg_time_str[20];

    system("clear");
    printf("\n=== 会员信息查询 ===\n");
    printf("查询方式:\n");
    printf("1. 显示所有会员\n");
    printf("2. 按卡号查询\n");
    printf("3. 按会员ID查询\n");
    printf("4. 按姓名查询\n");
    printf("5. 按手机号查询\n");
    printf("请选择查询方式: ");
    
    scanf("%d", &search_option);
    getchar();

    if (search_option >= 2 && search_option <= 5) {
        printf("请输入查询内容: ");
        scanf("%49s", search_input);
        getchar();
    }

    FILE* fp = fopen(MEMBER_INFO_FILE, "rb");
    if (fp == NULL) {
        printf("暂无会员数据。\n");
        press_any_key();
        return;
    }

    system("clear");
    printf("\n%-12s %-8s %-10s %-20s %-4s %-15s %-8s %-10s %-12s %-10s\n",
           "会员ID", "卡号", "姓名", "手机号", "性别", "生日", "余额", "积分", "会员类型", "状态");
    printf("------------------------------------------------------------------------------------------------------------------------\n");

    while (fread(&mi, sizeof(mi), 1, fp) == 1) {
        // 格式化时间
        format_time(mi.birthday, birthday_str, sizeof(birthday_str));
        format_time(mi.reg_time, reg_time_str, sizeof(reg_time_str));

        // 根据查询条件筛选
        int match = 0;
        switch (search_option) {
            case 1: // 显示所有
                match = 1;
                break;
            case 2: // 按卡号
                match = (strstr(mi.card_num, search_input) != NULL);
                break;
            case 3: // 按会员ID
                match = (atoi(search_input) == mi.mid);
                break;
            case 4: // 按姓名
                match = (strstr(mi.name, search_input) != NULL);
                break;
            case 5: // 按手机号
                match = (strstr(mi.phone, search_input) != NULL);
                break;
            default:
                match = 0;
        }

        if (match && !mi.delete_state) {
            printf("%-12u %-8s %-10s %-20s %-4s %-15s ¥%-7.2f %-10ld %-12s %-10s\n",
                   mi.mid,
                   mi.card_num,
                   mi.name,
                   mi.phone,
                   (mi.sex == female) ? "女" : (mi.sex == male) ? "男" : "未知",
                   birthday_str,
                   (double)mi.balance / 100.0,
                   mi.points,
                   get_member_type_name(mi.type),
                   "正常");
            found_count++;
        } else if (match && mi.delete_state) {
            printf("%-12u %-8s %-10s %-20s %-4s %-15s ¥%-7.2f %-10ld %-12s %-10s\n",
                   mi.mid,
                   mi.card_num,
                   mi.name,
                   mi.phone,
                   (mi.sex == female) ? "女" : (mi.sex == male) ? "男" : "未知",
                   birthday_str,
                   (double)mi.balance / 100.0,
                   mi.points,
                   get_member_type_name(mi.type),
                   "已注销");
            found_count++;
        }
    }

    fclose(fp);

    if (found_count == 0) {
        printf("未找到匹配的会员记录。\n");
    } else {
        printf("\n共找到 %d 条记录。\n", found_count);
    }

    press_any_key();
}

// 修改原有的member_del函数，修复num变量错误
void member_del(void) {
    char num[50];
    member_info mi;
    long file_pos;
    int found = 0;

    system("clear");
    printf("\n=== 会员注销 ===\n");
    printf("请输入要注销的会员的卡号、会员ID或手机号: ");
    scanf("%49s", num); // 修复：使用num变量而不是mi.card_num
    getchar();

    FILE* fp = fopen(MEMBER_INFO_FILE, "r+b");
    if (fp == NULL) {
        printf("系统错误，无法读取会员数据。\n");
        press_any_key();
        return;
    }

    // 查找会员
    while (fread(&mi, sizeof(mi), 1, fp) == 1) {
        if (mi.delete_state) continue;

        if (strcmp(num, mi.card_num) == 0 || 
            strcmp(num, mi.phone) == 0 || 
            (atoi(num) > 0 && (unsigned int)atoi(num) == mi.mid)) {
            found = 1;
            file_pos = ftell(fp) - sizeof(mi);
            break;
        }
    }

    if (!found) {
        printf("\n不存在此会员或会员已注销，操作失败！\n");
        fclose(fp);
        press_any_key();
        return;
    }

    // 显示会员信息并确认
    printf("\n要注销的会员信息如下：\n");
    print_member_info(&mi);
    
    printf("\n是否确定要注销此会员？此操作不可逆转！(Y/N): ");
    
    char select = getchar();
    while(getchar() != '\n'); // 清除缓冲区

    if (select == 'Y' || select == 'y') {
        mi.delete_state = 1;
        
        fseek(fp, file_pos, SEEK_SET);
        if (fwrite(&mi, sizeof(mi), 1, fp) == 1) {
            printf("\n会员已成功注销！\n");
    //        speak_text("会员注销成功");
        } else {
            printf("\n注销失败！\n");
        }
    } else {
        printf("\n已取消注销操作。\n");
    }

    fclose(fp);
    press_any_key();
}

// print_member_info函数
void print_member_info(const member_info* mi) {
    char birthday_str[20];
    char reg_time_str[20];
    
    format_time(mi->birthday, birthday_str, sizeof(birthday_str));
    format_time(mi->reg_time, reg_time_str, sizeof(reg_time_str));
    
    printf("\n尊贵的%s，您的个人信息如下：\n", get_member_type_name(mi->type));
    printf("==================================================\n");
    printf("卡号：%-20s会员ID：%u\n", mi->card_num, mi->mid);
    printf("姓名：%-20s性别：%s\n", mi->name, 
           mi->sex == female ? "女" : (mi->sex == male ? "男" : "未知"));
    printf("手机号：%-18s生日：%s\n", mi->phone, birthday_str);
    printf("注册时间：%-16s余额：¥%.2f\n", reg_time_str, (double)mi->balance / 100.0);
    printf("积分：%-20ld会员类型：%s\n", mi->points, get_member_type_name(mi->type));
    printf("折扣率：%.1f折%-12s累计消费：¥%.2f\n", mi->discount_rate * 10, "", mi->total_consumption);
    printf("状态：%s\n", mi->delete_state ? "已注销" : "正常");
    printf("==================================================\n");
}
