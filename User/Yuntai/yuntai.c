#include "yuntai.h"
#include "datou.h"
#include "math.h"

/*
 * 模式说明：
 * - mode == 0: 速度模式。driver_datou() 直接调用 Emm_V5_Vel_Control()。
 *   speed 是电机转速命令，单位按驱动协议约定为 RPM，acc 是加速度档位参数。
 * - mode != 0: 位置模式。driver_datou() 把 angle 换算成脉冲数 clk，
 *   再调用 Emm_V5_Pos_Control()。speed 和 acc 仍然有效，但它们只决定怎么走到目标位置，
 *   不是最终位置本身。
 * - yuntai_speed 不是目标位置，它只是云台动作时的基础速度标尺。
 */

void init_yuntai(YUNTAI *yuntai,
    uint8_t yaw_addr, uint8_t pitch_addr,
    uint16_t yaw_speed, uint16_t pitch_speed, uint16_t yuntai_speed,
    uint8_t yaw_acc, uint8_t pitch_acc,
    uint8_t yaw_dir, uint8_t pitch_dir,
    uint8_t yaw_mode, uint8_t pitch_mode)
{
    init_datou(&yuntai->yaw_datou, yaw_addr, yaw_mode, yaw_speed, yaw_acc, yaw_dir);
    init_datou(&yuntai->pitch_datou, pitch_addr, pitch_mode, pitch_speed, pitch_acc, pitch_dir);
    yuntai->yuntai_sta = 0;
    yuntai->temp_x = 0.0f;
    yuntai->temp_y = 0.0f;
    yuntai->yuntai_speed = yuntai_speed;
}

/*
 * 输入点位偏差 point_x / point_y，把它换算成 yaw / pitch 的目标角度。
 * 这里的 point_x / point_y 不是电机角度，而是视觉模块给出的目标偏移量或平面坐标。
 */
void point_calculation(YUNTAI *yuntai, float point_x, float point_y)
{
    yuntai->yaw_datou.angle = atanf(point_x / (sqrtf(BASE_LINE * BASE_LINE + point_y * point_y)));
    yuntai->pitch_datou.angle = atanf(point_y / (sqrtf(BASE_LINE * BASE_LINE + point_x * point_x)));
}

/*
 * 普通云台驱动：
 * 1. 先把视觉点位换算成目标角度；
 * 2. 再根据本次点位相对上次点位的变化量分配 yaw / pitch 的运动速度；
 * 3. 最后下发给两个步进电机。
 *
 * temp_x / temp_y 是上一帧目标点缓存，用来估计这次动作的方向和幅度。
 */
void driver_yuntai(YUNTAI *yuntai, float point_x, float point_y)
{
    point_calculation(yuntai, point_x, point_y);

    float dx = point_x - yuntai->temp_x;
    float dy = point_y - yuntai->temp_y;
    float dist = sqrtf(dx * dx + dy * dy);
    if (dist > 0.001f) {
        yuntai->yaw_datou.speed = (uint16_t)(yuntai->yuntai_speed * (dx >= 0 ? dx : -dx) / dist);
        yuntai->pitch_datou.speed = (uint16_t)(yuntai->yuntai_speed * (dy >= 0 ? dy : -dy) / dist);
    }

    driver_datou(&yuntai->yaw_datou);
    driver_datou(&yuntai->pitch_datou);

    yuntai->temp_x = point_x;
    yuntai->temp_y = point_y;
}

/*
 * 多圈驱动版本：
 * 先算目标角度，再用固定圈数倍率把角度转换成更大的脉冲数。
 * 这个函数更像粗调 / 大范围转动的接口，不像 driver_yuntai() 那样按位移变化动态分速。
 */
void driver_yuntai_Multiple_laps(YUNTAI *yuntai, float point_x, float point_y)
{
    point_calculation(yuntai, point_x, point_y);
    driver_datou_Multiple_laps(&yuntai->yaw_datou, 8);
    driver_datou_Multiple_laps(&yuntai->pitch_datou, 4);
    
}

/*
 * 云台上电/调试状态机，不是正常运行控制。
 * 状态含义：
 * 0 -> 先关闭使能
 * 1 -> 再打开使能
 * 2 -> 把当前位置设成原点，并清零当前计数
 * 3 -> 触发回零，让电机回到已定义的零位
 */
void yuntai_test(YUNTAI *yuntai)
{
    if (yuntai->yuntai_sta == 0) {
        Emm_V5_En_Control(yuntai->yaw_datou.addr, false, false);
        Emm_V5_En_Control(yuntai->pitch_datou.addr, false, false);
        yuntai->yuntai_sta = 1;
    } else if (yuntai->yuntai_sta == 1) {
        Emm_V5_En_Control(yuntai->yaw_datou.addr, true, false);
        Emm_V5_En_Control(yuntai->pitch_datou.addr, true, false);
        yuntai->yuntai_sta = 2;
    } else if (yuntai->yuntai_sta == 2) {
        Emm_V5_Origin_Set_O(yuntai->yaw_datou.addr, true);
        Emm_V5_Origin_Set_O(yuntai->pitch_datou.addr, true);
        Emm_V5_Reset_CurPos_To_Zero(yuntai->yaw_datou.addr);
        Emm_V5_Reset_CurPos_To_Zero(yuntai->pitch_datou.addr);
        yuntai->yuntai_sta = 3;
    } else if (yuntai->yuntai_sta == 3) {
        datou_return_zero(&yuntai->yaw_datou, 0);
        datou_return_zero(&yuntai->pitch_datou, 0);
        yuntai->yuntai_sta = 0;
    }
}

void yuntai_set_zero(YUNTAI *yuntai)
{
    datou_set_zero(&yuntai->yaw_datou);
    datou_set_zero(&yuntai->pitch_datou);
}