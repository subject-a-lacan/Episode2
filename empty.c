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

int main(void)
{
    SYSCFG_DL_init();
    NVIC_EnableIRQ(VOFA_UART_1_TI3_INST_INT_IRQN);

    init_status(&status, 20);
    after_init_state();
    NVIC_EnableIRQ(TASK_INST_INT_IRQN);

    ESP8266_Init("F521F520","f521f520","192.168.112.73","8080", 4);
    while (1) {
        // LED_ALL_TEST();       // 三灯轮流闪烁 500ms
        // BUZZER_1_TEST();      // 蜂鸣器每隔 1s 响一次
        // KEY_BUTTON_TEST();    // KEY1→LED2  KEY2→LED1
        // GRAY_ADC_TEST();      // 灰度 8 路 JustFloat → UART3
        // PCB_UART1_TEST();     // FireWater → PCB串口1(PA14/PA13)
        // PCB_UART2_TEST();     // FireWater → PCB串口2(PB15/PB16)
        // PCB_UART3_TEST();     // FireWater → PCB串口3(PB6/PB7)  ← ESP8266
        // PCB_UART4_TEST();     // FireWater → PCB串口4(PA10/PA11)
        // LED_STATUS_TOGGLE_TEST(); // 板载LED状态切换测试
    }
}
