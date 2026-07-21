// 单轴陀螺仪模块驱动 — 串口通讯（PCB2 = UART_2_TI_2, PB15/PB16）
// 模块内部解算，主动上报 5 字节帧：0x5A 0xAA(角速度) 或 0x5A 0xBB(角度)

#include "gy901.h"
#include "ti_msp_dl_config.h"

/* ── 陀螺仪返回数据 ── */
static struct {
    float Yaw;        // Z 轴角度，°，-180~180
} stcAngle;

static struct {
    float wz;         // Z 轴角速度，°/s
} stcGyro;

/* ── 指令包（5 字节，0x55 0xAA 前缀） ── */
static const uint8_t Key[5]      = {0x55, 0xAA, 0x13, 0x8E, 0x5F};
static const uint8_t Yaw_Zero[5] = {0x55, 0xAA, 0x15, 0x00, 0x00};
static const uint8_t Save[5]     = {0x55, 0xAA, 0x00, 0x00, 0x00};
static const uint8_t BIAS_CAL[5] = {0x55, 0xAA, 0x0A, 0x01, 0x00};

#define GYRO_UART UART_2_TI_2_INST  // PCB2 = TI UART2, PB15/PB16

/* ── 发送 5 字节指令 ── */
static void gyro_send_cmd(const uint8_t *cmd)
{
    for (int i = 0; i < 5; i++) {
        while (DL_UART_Main_isBusy(GYRO_UART)) {}
        DL_UART_Main_transmitDataBlocking(GYRO_UART, cmd[i]);
    }
}

/*
 * Z 轴归零：解锁 → 归零 → 保存
 */
void sendCaliYawCommand(void)
{    gyro_send_cmd(Key);
    delay_ms(100);
    gyro_send_cmd(Yaw_Zero);
    delay_ms(100);
    gyro_send_cmd(Save);
}

/*
 * 零偏校准（校准中勿动）：解锁 → 发送校准指令 → 等待 21s → 保存
 */
void performCaliBias(void)
{
    gyro_send_cmd(Key);
    delay_ms(100);
    gyro_send_cmd(BIAS_CAL);
    delay_ms(21000);
    gyro_send_cmd(Save);
}

/* ── 数据帧解析：5 字节帧，帧头 0x5A ── */
static void gyro_parse_byte(uint8_t byte)
{
    static uint8_t buf[5];
    static uint8_t cnt = 0;

    buf[cnt++] = byte;

    if (buf[0] != 0x5A) {
        cnt = 0;
        return;
    }

    if (cnt < 5) return;

    uint8_t sum = buf[0] + buf[1] + buf[2] + buf[3];
    if (buf[1] == 0xAA && sum == buf[4]) {
        int16_t raw = (int16_t)((buf[3] << 8) | buf[2]);
        stcGyro.wz = (float)raw / 32768.0f * 2000.0f;
    } else if (buf[1] == 0xBB && sum == buf[4]) {
        int16_t raw = (int16_t)((buf[3] << 8) | buf[2]);
        stcAngle.Yaw = (float)raw / 32768.0f * 180.0f;
    }
    cnt = 0;
}

/* ── UART2 RX ISR ── */
void UART_2_TI_2_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(GYRO_UART))
    {
    case DL_UART_IIDX_RX:
        gyro_parse_byte(DL_UART_Main_receiveData(GYRO_UART));
        break;
    default:
        break;
    }
}

float GyroZ(void)
{
    return stcGyro.wz;
}

float Yaw(void)
{
    return stcAngle.Yaw;
}

void update_gyr(GYR *gyr)
{
    gyr->yaw    = stcAngle.Yaw;
    gyr->gyro_z = stcGyro.wz;
}

/*
 * 兼容状态树旧接口
 */
float get_gyr_value(GYR *gyr, enum gyroscope key)
{
    (void)gyr;
    if (key == gyr_z_yaw) return stcAngle.Yaw;
    if (key == gyr_w_z)   return stcGyro.wz;
    return 0.0f;
}

// int32_t get_gyr_raw_data_dma(void *i2c, GYR *gyr)
// {
//     (void)i2c; (void)gyr;
//     return 0;
// }

void init_gyr(GYR *gyr)
{
    gyr->yaw    = 0.0f;
    gyr->gyro_z = 0.0f;
    stcAngle.Yaw = 0.0f;
    stcGyro.wz   = 0.0f;
}
