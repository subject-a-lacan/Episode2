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

    ESP8266_Init("F521F520","f521f520","192.168.112.73","8080", 1);
    while (1) {
        // 每 100ms 打印调试数据 → UART1 JustFloat
        // fmt: follow_in, follow_out, follow_target, tar0, cur0, trust0, tar3, cur3, trust3
        // PERIODIC_START(motor_dbg, 100)
        // {
        //     float dbg[9] = {
        //         (float)status.sensor.gw_analogue.diff,                     // 0: 循迹环 actual(偏差)
        //         status.state.status_pid.follow_line_pid.out,                 // 1: 循迹环 output(差速修正)
        //         0.0f,                                                       // 2: 循迹环 target(目标=0,在线上)
        //         (float)status.motor.wheel[0].tar_speed,                    // 3: wheel0 目标速度
        //         (float)status.motor.wheel[0].cur_speed,                    // 4: wheel0 当前速度
        //         (float)status.motor.wheel[0].trust,                        // 5: wheel0 trust
        //         (float)status.motor.wheel[3].tar_speed,                    // 6: wheel3 目标速度
        //         (float)status.motor.wheel[3].cur_speed,                    // 7: wheel3 当前速度
        //         (float)status.motor.wheel[3].trust,                        // 8: wheel3 trust
        //     };
        //     UART_send_justfloat(9, 1,
        //         (double)dbg[0], (double)dbg[1], (double)dbg[2],
        //         (double)dbg[3], (double)dbg[4], (double)dbg[5],
        //         (double)dbg[6], (double)dbg[7], (double)dbg[8]);
        // }
        // PERIODIC_END
    }
}
