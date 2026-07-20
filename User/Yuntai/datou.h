#ifndef __DATOU_H
#define __DATOU_H
#include "Emm_v5.h"
#include <stdint.h>
#include <stdbool.h>

#define ONE_CIRCLE_CLK 3200  // 一圈的脉冲数（直驱），减速比由调用方乘

typedef struct DATOU {
    uint8_t addr;              // 电机地址
    uint8_t mode;              // 0=速度模式, 非0=位置模式
    uint16_t speed;            // 速度 RPM
    uint8_t acc;               // 加速度
    uint8_t dir;               // 方向
    volatile float angle;      // 当前目标角度 (rad)
    int8_t sta;                // 校准状态机
    uint32_t clk;              // 计算出的脉冲数
} DATOU;

void init_datou(DATOU *datou, uint8_t addr, uint8_t mode, uint16_t speed, uint8_t acc, uint8_t dir);
void driver_datou(DATOU *datou);
void datou_set_zero(DATOU *datou);
void datou_return_zero(DATOU *datou, uint8_t o_mode);
void driver_datou_Multiple_laps(DATOU *datou, uint8_t laps);
void datou_test(DATOU *datou);
void datou_enable(void *para);
void datou_disable(void *para);

#endif
