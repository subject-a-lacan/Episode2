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

    init_status(&status, 20);
    after_init_state();
    NVIC_EnableIRQ(TASK_INST_INT_IRQN);
    NVIC_EnableIRQ(MOTOR_0_Encoder_INT_IRQN);
    DL_GPIO_enableInterrupt(GPIOB, DL_GPIO_PIN_17 | DL_GPIO_PIN_18);

    // 状态树控制电机：motor0 正转 motor3 反转
    status.state.motion = FIND_LINE;
    status.state.base_speed =4000;

    ESP8266_Init("F521F520","f521f520","192.168.112.73","8080", 4);
    while (1) {
        // 每 200ms 发送两轮编码器值 JustFloat → UART4
        PERIODIC_START(enc_send, 200)
        {
            float ch[2] = {
                (float)status.motor.wheel[0].cur_speed,
                (float)status.motor.wheel[3].cur_speed
            };
            UART_send_bytes(UART_4_TI_0_INST, (uint8_t *)ch, sizeof(ch));
            uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7f};
            UART_send_bytes(UART_4_TI_0_INST, tail, 4);
        }
        PERIODIC_END
    }
}
