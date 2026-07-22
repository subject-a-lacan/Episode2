/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ti_msp_dl_config.h"
#include "delay.h"
#include "uart.h"
#include <stdio.h>
#include "lora.h"
#include "User/Status/status.h"
#include "User/Device/device_test.h"
#include "User/Tool/task.h"

int main(void)
{
    SYSCFG_DL_init();
    NVIC_EnableIRQ(VOFA_UART_1_TI3_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_2_TI_2_INST_INT_IRQN);  // 陀螺仪 UART2

    init_status(&status, 20);
    after_init_state();
    NVIC_EnableIRQ(TASK_INST_INT_IRQN);
    NVIC_EnableIRQ(MOTOR_0_Encoder_INT_IRQN);
    DL_GPIO_enableInterrupt(GPIOB, DL_GPIO_PIN_17 | DL_GPIO_PIN_18);

    // 状态树控制电机：motor0 正转 motor3 反转

    // ESP8266_Init("F521F520","f521f520","192.168.112.73","8080", 1);  // 前馈测量不需要
    esp8266_ready = 1;  // 跳过 ESP8266 初始化，直接启用串口命令
    while (1) {
        PERIODIC_START(ff_print, 100)
        {
            int16_t spd0 = get_wheel_speed(&status.motor.wheel[0]);
            int16_t spd3 = get_wheel_speed(&status.motor.wheel[3]);
            printf("%d %d\r\n", spd0, spd3);

            driver_wheel_raw(&status.motor.wheel[0]);
            driver_wheel_raw(&status.motor.wheel[3]);
        }
        PERIODIC_END
    }
}
