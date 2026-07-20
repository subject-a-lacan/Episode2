#ifndef __YUNTAI_H
#define __YUNTAI_H
#include "datou.h"

typedef struct YUNTAI {
    DATOU yaw_datou;
    DATOU pitch_datou;
    uint8_t yuntai_sta;
    float temp_x;
    float temp_y;
    float yuntai_speed;   // 云台基础速度 RPM
} YUNTAI;

#define BASE_LINE 1.2f    // 视觉模块到屏幕的距离参数

void init_yuntai(YUNTAI *yuntai,
    uint8_t yaw_addr, uint8_t pitch_addr,
    uint16_t yaw_speed, uint16_t pitch_speed, uint16_t yuntai_speed,
    uint8_t yaw_acc, uint8_t pitch_acc,
    uint8_t yaw_dir, uint8_t pitch_dir,
    uint8_t yaw_mode, uint8_t pitch_mode);
void point_calculation(YUNTAI *yuntai, float point_x, float point_y);
void driver_yuntai(YUNTAI *yuntai, float point_x, float point_y);
void yuntai_test(YUNTAI *yuntai);
void yuntai_set_zero(YUNTAI *yuntai);
void driver_yuntai_Multiple_laps(YUNTAI *yuntai, float point_x, float point_y);

#endif
