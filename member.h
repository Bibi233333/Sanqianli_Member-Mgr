#ifndef MEMBER_H
#define MEMBER_H


#include <time.h>


typedef enum
{
        female = 1,
        male = 2,
        unknown = 0
} MemberSex;


// 会员类型
typedef enum {
    BRONZE = 1,     // 黑铁
    SILVER,         // 白银
    GOLD,           // 黄金
    PLATINUM,       // 铂金
    DIAMOND,        // 黑金
    SUPREME         // 至尊
} MemberType;


// 声明会员信息结构体类型
typedef struct
{
        char card_num[11];          // 卡号
        unsigned int mid;        // 会员ID
        char name[50];          // 姓名
        MemberSex sex;                  // 性别
        time_t birthday;      // 生日
        char phone[20];         // 电话号码
        long balance;           // 余额
        long points;            // 积分
	int delete_state;	// 删除状态
	time_t reg_time;            // 注册时间
        MemberType type;            // 会员类型
        double total_consumption;   // 累计消费金额
        double discount_rate;       // 折扣率 (根据会员类型计算)
} member_info;


unsigned int get_new_mid(void);
void member_reg(void);
void member_show(void);
void member_show_by_input(void); // 通过输入查询
void member_del(void);
void member_update(void);        // 修改会员信息
void member_consume(void);       // 会员消费
void admin_query_members(void);  // 管理员查询会员


MemberType calculate_member_type(double total_consumption);
double get_discount_rate(MemberType type);
const char* get_member_type_name(MemberType type);
// void speak_text(const char* text); // 语音播报


#endif
