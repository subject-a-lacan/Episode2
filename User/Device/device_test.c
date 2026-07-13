#include "device_test.h"
#include "../../Debug/ti_msp_dl_config.h"
#include "../../delay.h"
#include "../../uart.h"
#include "../Tool/task.h"
#include "../Status/status.h"

// 软件编码器计数，定义于 User/Motor/wheel.c
extern volatile int32_t sw_encoder_count;

/*
 * @brief LED轮流闪烁测试：三灯依次点亮 500ms，循环往复
 *        板载LED(PA28) → LED1(PA31) → LED2(PB1) → ...
 * @param 无
 * @return 无
 */
void LED_ALL_TEST(void)
{
    // 板载LED亮，其余灭
    DL_GPIO_setPins(LED_board_PORT, LED_board_LED0_PIN);
    DL_GPIO_clearPins(LED_1_PORT, LED_1_PIN_0_PIN);
    DL_GPIO_clearPins(LED_2_PORT, LED_2_PIN_1_PIN);
    delay_ms(500);

    // LED1亮，其余灭
    DL_GPIO_clearPins(LED_board_PORT, LED_board_LED0_PIN);
    DL_GPIO_setPins(LED_1_PORT, LED_1_PIN_0_PIN);
    DL_GPIO_clearPins(LED_2_PORT, LED_2_PIN_1_PIN);
    delay_ms(500);

    // LED2亮，其余灭
    DL_GPIO_clearPins(LED_board_PORT, LED_board_LED0_PIN);
    DL_GPIO_clearPins(LED_1_PORT, LED_1_PIN_0_PIN);
    DL_GPIO_setPins(LED_2_PORT, LED_2_PIN_1_PIN);
    delay_ms(500);
}

/*
 * @brief 蜂鸣器测试：响 1s 后停 1s
 * @param 无
 * @return 无
 */
void BUZZER_1_TEST(void)
{
    DL_GPIO_setPins(BUZZER_PORT, BUZZER_PIN_BUZZER_PIN);
    delay_ms(1000);
    DL_GPIO_clearPins(BUZZER_PORT, BUZZER_PIN_BUZZER_PIN);
    delay_ms(1000);
}

/*
 * @brief 按键测试：轮询 KEY1/KEY2，按下时切换对应 LED
 *        KEY2(PA29) 按下 → LED1(PA31) 切换亮灭
 *        KEY1(PA12) 按下 → LED2(PB1)  切换亮灭
 * @param 无
 * @return 无
 */
void KEY_BUTTON_TEST(void)
{
    static uint8_t led1_state = 0;
    static uint8_t led2_state = 0;
    static uint8_t key1_last = 1;
    static uint8_t key2_last = 1;

    uint8_t key1_now = DL_GPIO_readPins(KEY1_PORT, KEY1_PIN_KEY1_PIN) ? 1 : 0;
    uint8_t key2_now = DL_GPIO_readPins(KEY2_PORT, KEY2_PIN_KEY2_PIN) ? 1 : 0;

    // KEY1(PA12) 按下 → 切换 LED2
    if (key1_last == 1 && key1_now == 0) {
        led2_state = !led2_state;
        if (led2_state) {
            DL_GPIO_setPins(LED_2_PORT, LED_2_PIN_1_PIN);
        } else {
            DL_GPIO_clearPins(LED_2_PORT, LED_2_PIN_1_PIN);
        }
    }
    key1_last = key1_now;

    // KEY2(PA29) 按下 → 切换 LED1
    if (key2_last == 1 && key2_now == 0) {
        led1_state = !led1_state;
        if (led1_state) {
            DL_GPIO_setPins(LED_1_PORT, LED_1_PIN_0_PIN);
        } else {
            DL_GPIO_clearPins(LED_1_PORT, LED_1_PIN_0_PIN);
        }
    }
    key2_last = key2_now;
}

/*
 * @brief 灰度传感器测试：每 200ms 读取 8 路 ADC 原始值，
 *        通过 UART3 以 JustFloat 格式发送（小端浮点数组 + 帧尾）
 *        MUX 选通: AD0(PB24)=bit0  AD1(PA30)=bit1  AD2(PA7)=bit2
 *        阻塞版本，不依赖定时中断
 * @param 无
 * @return 无
 */
void GRAY_ADC_TEST(void)
{
    float ch_data[8];
    for (uint8_t ch = 0; ch < 8; ch++) {
        // 设置 MUX 地址
        if (ch & 0x01) {
            DL_GPIO_setPins(AD0_PORT, AD0_PIN_AD0_PIN);
        } else {
            DL_GPIO_clearPins(AD0_PORT, AD0_PIN_AD0_PIN);
        }
        if (ch & 0x02) {
            DL_GPIO_setPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD1_PIN);
        } else {
            DL_GPIO_clearPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD1_PIN);
        }
        if (ch & 0x04) {
            DL_GPIO_setPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD2_PIN);
        } else {
            DL_GPIO_clearPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD2_PIN);
        }

        // 等待 MUX 切换和 ADC 稳定后读取
        delay_cycles(100);
        ch_data[ch] = (float)DL_ADC12_getMemResult(GRAY_ADC_INST, GRAY_ADC_ADCMEM_0);
    }

    // JustFloat 格式：小端浮点数组 + 帧尾 {0x00, 0x00, 0x80, 0x7f}
    UART_send_bytes(UART_3_TI_1_INST, (uint8_t *)ch_data, sizeof(float) * 8);
    uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7f};
    UART_send_bytes(UART_3_TI_1_INST, tail, 4);

    delay_ms(200);
}

/*
 * @brief UART1(TI)测试：每隔 500ms 发送 FireWater 格式 "1,2,3\r\n"
 *        TX=PB6 RX=PB7
 * @param 无
 * @return 无
 */
void PCB_UART1_TEST(void)
{
    UART_send_string(VOFA_UART_1_TI3_INST, "1,2,3\r\n");
    delay_ms(500);
}

/*
 * @brief PCB_UART2(PCB)测试：每隔 500ms 发送 FireWater 格式 "1,2,3\r\n"
 *        TX=PB15 RX=PB16
 * @param 无
 * @return 无
 */
void PCB_UART2_TEST(void)
{
    UART_send_string(UART_2_TI_2_INST, "1,2,3\r\n");
    delay_ms(500);
}

/*
 * @brief PCB_UART3(PCB)测试：每隔 500ms 发送 FireWater 格式 "1,2,3\r\n"
 *        TX=PB6 RX=PB7
 * @param 无
 * @return 无
 */
void PCB_UART3_TEST(void)
{
    UART_send_string(UART_3_TI_1_INST, "1,2,3\r\n");
    delay_ms(500);
}

/*
 * @brief PCB_UART4(PCB)测试：每隔 500ms 发送 FireWater 格式 "1,2,3\r\n"
 *        TX=PA10 RX=PA11
 * @param 无
 * @return 无
 */
void PCB_UART4_TEST(void)
{
    UART_send_string(UART_4_TI_0_INST, "1,2,3\r\n");
    delay_ms(500);
}

/*
 * @brief LED status 链路测试：每 500ms 翻转三路 LED 的 on 字段，
 *        由 update_status 中断中的 driver_LED 写硬件
 * @param 无
 * @return 无
 */
void LED_STATUS_TOGGLE_TEST(void)
{
    status.device.led_on_board.on = !status.device.led_on_board.on;
    status.device.led1.on = !status.device.led1.on;
    status.device.led2.on = !status.device.led2.on;
    delay_ms(500);
}

/*
 * @brief 蜂鸣器 status 链路测试：每 500ms 翻转 buzzer.on 字段，
 *        on=1 时设 200ms 后自动关闭，由 update_status 中断中的 driver_BUZZER 写硬件
 * @param 无
 * @return 无
 */
void BUZZER_STATUS_TOGGLE_TEST(void)
{
    status.device.buzzer.on = !status.device.buzzer.on;
    if (status.device.buzzer.on) {
        status.device.buzzer.off_time = status.state.time + 200;
    }
    delay_ms(500);
}

/*
 * @brief 电机测试：独立于 status 树，直接驱动 motor0/motor3 的 PWM 和方向，
 *        每隔 100ms 通过指定 PCB 串口 JustFloat 发送两轮编码器值
 * @param speed0  motor0 PWM 占空比值 (0~8000)，正=正转 负=反转
 * @param speed3  motor3 PWM 占空比值
 * @param uart_pcb PCB 串口编号 1~4
 * @return 无
 */
void MOTOR_test(int16_t speed0, int16_t speed3, uint8_t uart_pcb)
{
    static uint8_t inited = 0;

    // 首次调用：设置方向和 PWM
    if (!inited) {
        inited = 1;

        // motor0 方向: PA15(D1) PA16(D2)
        if (speed0 >= 0) {
            DL_GPIO_setPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_1_PIN);
            DL_GPIO_clearPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_2_PIN);
        } else {
            DL_GPIO_clearPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_1_PIN);
            DL_GPIO_setPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_2_PIN);
        }

        // motor3 方向: PA25(D1) PB25(D2)
        if (speed3 >= 0) {
            DL_GPIO_setPins(MOTOR_3_dir_PIN_M3_dir_1_PORT, MOTOR_3_dir_PIN_M3_dir_1_PIN);
            DL_GPIO_clearPins(MOTOR_3_dir_PIN_M3_dir_2_PORT, MOTOR_3_dir_PIN_M3_dir_2_PIN);
        } else {
            DL_GPIO_clearPins(MOTOR_3_dir_PIN_M3_dir_1_PORT, MOTOR_3_dir_PIN_M3_dir_1_PIN);
            DL_GPIO_setPins(MOTOR_3_dir_PIN_M3_dir_2_PORT, MOTOR_3_dir_PIN_M3_dir_2_PIN);
        }

        // PWM: motor0 TIMA0 ch2 PB12 / motor3 TIMA0 ch1 PB9
        DL_TimerA_setCaptureCompareValue(MOTOR_INST,
            (uint16_t)(speed0 >= 0 ? speed0 : -speed0), DL_TIMER_CC_2_INDEX);
        DL_TimerA_setCaptureCompareValue(MOTOR_INST,
            (uint16_t)(speed3 >= 0 ? speed3 : -speed3), DL_TIMER_CC_1_INDEX);
    }

    // 每 100ms 发送编码器值
    PERIODIC_START(motor_send, 100)
        // 选择 PCB 串口
        UART_Regs *uart;
        switch (uart_pcb) {
        case 1:  uart = VOFA_UART_1_TI3_INST; break;
        case 2:  uart = UART_2_TI_2_INST;     break;
        case 3:  uart = UART_3_TI_1_INST;     break;
        case 4:  uart = UART_4_TI_0_INST;     break;
        default: uart = VOFA_UART_1_TI3_INST; break;
        }

        float ch[2] = {
            (float)sw_encoder_count,
            (float)(MOTOR_encoder_INST->COUNTERREGS.CTR)
        };
        UART_send_bytes(uart, (uint8_t *)ch, sizeof(ch));
        uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7f};
        UART_send_bytes(uart, tail, 4);
    }
    PERIODIC_END
