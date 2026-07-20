#include "Emm_v5.h"
#include "../../delay.h"

static void gimbal_send(uint8_t *cmd, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++) {
        DL_UART_Main_transmitDataBlocking(GIMBAL_UART, cmd[i]);
    }
    delay_ms(1);
}

void Emm_V5_Reset_CurPos_To_Zero(uint8_t addr)
{
    uint8_t cmd[4];
    cmd[0] = addr; cmd[1] = 0x0A; cmd[2] = 0x6D; cmd[3] = 0x6B;
    gimbal_send(cmd, 4);
}

void Emm_V5_Reset_Clog_Pro(uint8_t addr)
{
    uint8_t cmd[4];
    cmd[0] = addr; cmd[1] = 0x0E; cmd[2] = 0x52; cmd[3] = 0x6B;
    gimbal_send(cmd, 4);
}

void Emm_V5_Read_Sys_Params(uint8_t addr, SysParams_t s)
{
    uint8_t cmd[4];
    cmd[0] = addr;
    switch(s) {
        case S_VER:  cmd[1] = 0x1F; break;
        case S_RL:   cmd[1] = 0x20; break;
        case S_PID:  cmd[1] = 0x21; break;
        case S_VBUS: cmd[1] = 0x24; break;
        case S_CPHA: cmd[1] = 0x27; break;
        case S_ENCL: cmd[1] = 0x31; break;
        case S_TPOS: cmd[1] = 0x33; break;
        case S_VEL:  cmd[1] = 0x35; break;
        case S_CPOS: cmd[1] = 0x36; break;
        case S_PERR: cmd[1] = 0x37; break;
        case S_FLAG: cmd[1] = 0x3A; break;
        case S_ORG:  cmd[1] = 0x3B; break;
        case S_Conf: cmd[1] = 0x42; cmd[2] = 0x6C; cmd[3] = 0x6B; gimbal_send(cmd, 4); return;
        case S_State:cmd[1] = 0x43; cmd[2] = 0x7A; cmd[3] = 0x6B; gimbal_send(cmd, 4); return;
        default: return;
    }
    cmd[2] = 0x6B;
    gimbal_send(cmd, 3);
}

void Emm_V5_Modify_Ctrl_Mode(uint8_t addr, bool svF, uint8_t ctrl_mode)
{
    uint8_t cmd[6];
    cmd[0] = addr; cmd[1] = 0x46; cmd[2] = 0x69;
    cmd[3] = svF; cmd[4] = ctrl_mode; cmd[5] = 0x6B;
    gimbal_send(cmd, 6);
}

void Emm_V5_En_Control(uint8_t addr, bool state, bool snF)
{
    uint8_t cmd[6];
    cmd[0] = addr; cmd[1] = 0xF3; cmd[2] = 0xAB;
    cmd[3] = (uint8_t)state; cmd[4] = snF; cmd[5] = 0x6B;
    gimbal_send(cmd, 6);
}

void Emm_V5_Vel_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, bool snF)
{
    uint8_t cmd[8];
    cmd[0] = addr; cmd[1] = 0xF6; cmd[2] = dir;
    cmd[3] = (uint8_t)(vel >> 8); cmd[4] = (uint8_t)(vel);
    cmd[5] = acc; cmd[6] = snF; cmd[7] = 0x6B;
    gimbal_send(cmd, 8);
}

void Emm_V5_Pos_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF)
{
    uint8_t cmd[13];
    cmd[0] = addr; cmd[1] = 0xFD; cmd[2] = dir;
    cmd[3] = (uint8_t)(vel >> 8); cmd[4] = (uint8_t)(vel);
    cmd[5] = acc;
    cmd[6] = (uint8_t)(clk >> 24); cmd[7] = (uint8_t)(clk >> 16);
    cmd[8] = (uint8_t)(clk >> 8);  cmd[9] = (uint8_t)(clk);
    cmd[10] = raF; cmd[11] = snF; cmd[12] = 0x6B;
    gimbal_send(cmd, 13);
}

void Emm_V5_Stop_Now(uint8_t addr, bool snF)
{
    uint8_t cmd[5];
    cmd[0] = addr; cmd[1] = 0xFE; cmd[2] = 0x98;
    cmd[3] = snF; cmd[4] = 0x6B;
    gimbal_send(cmd, 5);
}

void Emm_V5_Synchronous_motion(uint8_t addr)
{
    uint8_t cmd[4];
    cmd[0] = addr; cmd[1] = 0xFF; cmd[2] = 0x66; cmd[3] = 0x6B;
    gimbal_send(cmd, 4);
}

void Emm_V5_Origin_Set_O(uint8_t addr, bool svF)
{
    uint8_t cmd[5];
    cmd[0] = addr; cmd[1] = 0x93; cmd[2] = 0x88;
    cmd[3] = svF; cmd[4] = 0x6B;
    gimbal_send(cmd, 5);
}

void Emm_V5_Origin_Modify_Params(uint8_t addr, bool svF, uint8_t o_mode, uint8_t o_dir, uint16_t o_vel, uint32_t o_tm, uint16_t sl_vel, uint16_t sl_ma, uint16_t sl_ms, bool potF)
{
    uint8_t cmd[20];
    cmd[0] = addr; cmd[1] = 0x4C; cmd[2] = 0xAE;
    cmd[3] = svF; cmd[4] = o_mode; cmd[5] = o_dir;
    cmd[6] = (uint8_t)(o_vel >> 8); cmd[7] = (uint8_t)(o_vel);
    cmd[8] = (uint8_t)(o_tm >> 24); cmd[9] = (uint8_t)(o_tm >> 16);
    cmd[10] = (uint8_t)(o_tm >> 8); cmd[11] = (uint8_t)(o_tm);
    cmd[12] = (uint8_t)(sl_vel >> 8); cmd[13] = (uint8_t)(sl_vel);
    cmd[14] = (uint8_t)(sl_ma >> 8); cmd[15] = (uint8_t)(sl_ma);
    cmd[16] = (uint8_t)(sl_ms >> 8); cmd[17] = (uint8_t)(sl_ms);
    cmd[18] = potF; cmd[19] = 0x6B;
    gimbal_send(cmd, 20);
}

void Emm_V5_Origin_Trigger_Return(uint8_t addr, uint8_t o_mode, bool snF)
{
    uint8_t cmd[5];
    cmd[0] = addr; cmd[1] = 0x9A; cmd[2] = o_mode;
    cmd[3] = snF; cmd[4] = 0x6B;
    gimbal_send(cmd, 5);
}

void Emm_V5_Origin_Interrupt(uint8_t addr)
{
    uint8_t cmd[4];
    cmd[0] = addr; cmd[1] = 0x9C; cmd[2] = 0x48; cmd[3] = 0x6B;
    gimbal_send(cmd, 4);
}
