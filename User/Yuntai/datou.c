#include "datou.h"
#include "../Tool/math_tool.h"
#include <stdio.h>

void init_datou(DATOU *datou, uint8_t addr, uint8_t mode, uint16_t speed, uint8_t acc, uint8_t dir)
{
    datou->addr  = addr;
    datou->mode  = mode;
    datou->speed = speed;
    datou->acc   = acc;
    datou->dir   = dir;
    datou->sta   = 0;
    datou->clk   = 0;
    datou->angle = 0;
}

void driver_datou(DATOU *datou)
{
    if (datou->mode == 0) {
        Emm_V5_Vel_Control(datou->addr, datou->dir, datou->speed, datou->acc, false);
    } else {
        if (datou->angle < 0) {
            datou->clk = (uint32_t)((ABS(datou->angle) * 25600.0f) / 6.28f);
            datou->dir = 1;
        } else {
            datou->clk = (uint32_t)((ABS(datou->angle) * 25600.0f) / 6.28f);
            datou->dir = 0;
        }
        Emm_V5_Pos_Control(datou->addr, datou->dir, datou->speed, datou->acc, datou->clk, true, false);
    }
}

void driver_datou_Multiple_laps(DATOU *datou, uint8_t laps)
{
    if (datou->mode == 0) {
        Emm_V5_Vel_Control(datou->addr, datou->dir, datou->speed, datou->acc, false);
    } else {
        if (datou->angle < 0) {
            datou->clk = (uint32_t)((ABS(datou->angle) * 3200.0f) / 6.28f) * laps;
            datou->dir = 1;
        } else {
            datou->clk = (uint32_t)((ABS(datou->angle) * 3200.0f) / 6.28f) * laps;
            datou->dir = 0;
        }
        Emm_V5_Pos_Control(datou->addr, datou->dir, datou->speed, datou->acc, datou->clk, true, false);
    }
}

void datou_set_zero(DATOU *datou)
{
    if (datou->sta == 0) {
        Emm_V5_En_Control(datou->addr, false, false);
        datou->sta = 1;
    } else if (datou->sta == 1) {
        Emm_V5_En_Control(datou->addr, true, false);
        datou->sta = 2;
    } else if (datou->sta == 2) {
        Emm_V5_Origin_Set_O(datou->addr, true);
        datou->sta = 0;
    }
}

void datou_return_zero(DATOU *datou, uint8_t o_mode)
{
    Emm_V5_Origin_Trigger_Return(datou->addr, o_mode, false);
}

void datou_enable(void *para)
{
    Emm_V5_En_Control((uint8_t)(uintptr_t)para, true, false);
}

void datou_disable(void *para)
{
    Emm_V5_En_Control((uint8_t)(uintptr_t)para, false, false);
}
