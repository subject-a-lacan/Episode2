/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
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

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     80000000
/* Defines for SYSPLL_ERR_01 Workaround */
/* Represent 1.000 as 1000 */
#define FLOAT_TO_INT_SCALE                                               (1000U)
#define FCC_EXPECTED_RATIO                                                  2500
#define FCC_UPPER_BOUND                       (FCC_EXPECTED_RATIO * (1 + 0.003))
#define FCC_LOWER_BOUND                       (FCC_EXPECTED_RATIO * (1 - 0.003))

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);


/* Defines for SERVO_0 */
#define SERVO_0_INST                                                       TIMG0
#define SERVO_0_INST_IRQHandler                                 TIMG0_IRQHandler
#define SERVO_0_INST_INT_IRQN                                   (TIMG0_INT_IRQn)
#define SERVO_0_INST_CLK_FREQ                                             500000
/* GPIO defines for channel 0 */
#define GPIO_SERVO_0_C0_PORT                                               GPIOB
#define GPIO_SERVO_0_C0_PIN                                       DL_GPIO_PIN_10
#define GPIO_SERVO_0_C0_IOMUX                                    (IOMUX_PINCM27)
#define GPIO_SERVO_0_C0_IOMUX_FUNC                   IOMUX_PINCM27_PF_TIMG0_CCP0
#define GPIO_SERVO_0_C0_IDX                                  DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_SERVO_0_C1_PORT                                               GPIOB
#define GPIO_SERVO_0_C1_PIN                                       DL_GPIO_PIN_11
#define GPIO_SERVO_0_C1_IOMUX                                    (IOMUX_PINCM28)
#define GPIO_SERVO_0_C1_IOMUX_FUNC                   IOMUX_PINCM28_PF_TIMG0_CCP1
#define GPIO_SERVO_0_C1_IDX                                  DL_TIMER_CC_1_INDEX

/* Defines for MOTOR */
#define MOTOR_INST                                                         TIMA0
#define MOTOR_INST_IRQHandler                                   TIMA0_IRQHandler
#define MOTOR_INST_INT_IRQN                                     (TIMA0_INT_IRQn)
#define MOTOR_INST_CLK_FREQ                                             80000000
/* GPIO defines for channel 0 */
#define GPIO_MOTOR_C0_PORT                                                 GPIOB
#define GPIO_MOTOR_C0_PIN                                          DL_GPIO_PIN_8
#define GPIO_MOTOR_C0_IOMUX                                      (IOMUX_PINCM25)
#define GPIO_MOTOR_C0_IOMUX_FUNC                     IOMUX_PINCM25_PF_TIMA0_CCP0
#define GPIO_MOTOR_C0_IDX                                    DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_MOTOR_C1_PORT                                                 GPIOB
#define GPIO_MOTOR_C1_PIN                                          DL_GPIO_PIN_9
#define GPIO_MOTOR_C1_IOMUX                                      (IOMUX_PINCM26)
#define GPIO_MOTOR_C1_IOMUX_FUNC                     IOMUX_PINCM26_PF_TIMA0_CCP1
#define GPIO_MOTOR_C1_IDX                                    DL_TIMER_CC_1_INDEX
/* GPIO defines for channel 2 */
#define GPIO_MOTOR_C2_PORT                                                 GPIOB
#define GPIO_MOTOR_C2_PIN                                         DL_GPIO_PIN_12
#define GPIO_MOTOR_C2_IOMUX                                      (IOMUX_PINCM29)
#define GPIO_MOTOR_C2_IOMUX_FUNC                     IOMUX_PINCM29_PF_TIMA0_CCP2
#define GPIO_MOTOR_C2_IDX                                    DL_TIMER_CC_2_INDEX
/* GPIO defines for channel 3 */
#define GPIO_MOTOR_C3_PORT                                                 GPIOB
#define GPIO_MOTOR_C3_PIN                                         DL_GPIO_PIN_13
#define GPIO_MOTOR_C3_IOMUX                                      (IOMUX_PINCM30)
#define GPIO_MOTOR_C3_IOMUX_FUNC                     IOMUX_PINCM30_PF_TIMA0_CCP3
#define GPIO_MOTOR_C3_IDX                                    DL_TIMER_CC_3_INDEX




/* Defines for MOTOR_encoder */
#define MOTOR_encoder_INST                                                 TIMG8
#define MOTOR_encoder_INST_IRQHandler                           TIMG8_IRQHandler
#define MOTOR_encoder_INST_INT_IRQN                             (TIMG8_INT_IRQn)
/* Pin configuration defines for MOTOR_encoder PHA Pin */
#define GPIO_MOTOR_encoder_PHA_PORT                                        GPIOA
#define GPIO_MOTOR_encoder_PHA_PIN                                DL_GPIO_PIN_26
#define GPIO_MOTOR_encoder_PHA_IOMUX                             (IOMUX_PINCM59)
#define GPIO_MOTOR_encoder_PHA_IOMUX_FUNC             IOMUX_PINCM59_PF_TIMG8_CCP0
/* Pin configuration defines for MOTOR_encoder PHB Pin */
#define GPIO_MOTOR_encoder_PHB_PORT                                        GPIOA
#define GPIO_MOTOR_encoder_PHB_PIN                                DL_GPIO_PIN_27
#define GPIO_MOTOR_encoder_PHB_IOMUX                             (IOMUX_PINCM60)
#define GPIO_MOTOR_encoder_PHB_IOMUX_FUNC             IOMUX_PINCM60_PF_TIMG8_CCP1


/* Defines for TASK */
#define TASK_INST                                                        (TIMA1)
#define TASK_INST_IRQHandler                                    TIMA1_IRQHandler
#define TASK_INST_INT_IRQN                                      (TIMA1_INT_IRQn)
#define TASK_INST_LOAD_VALUE                                              (999U)




/* Defines for gyroscope */
#define gyroscope_INST                                                      I2C0
#define gyroscope_INST_IRQHandler                                I2C0_IRQHandler
#define gyroscope_INST_INT_IRQN                                    I2C0_INT_IRQn
#define gyroscope_BUS_SPEED_HZ                                            100000
#define GPIO_gyroscope_SDA_PORT                                            GPIOA
#define GPIO_gyroscope_SDA_PIN                                     DL_GPIO_PIN_0
#define GPIO_gyroscope_IOMUX_SDA                                  (IOMUX_PINCM1)
#define GPIO_gyroscope_IOMUX_SDA_FUNC                   IOMUX_PINCM1_PF_I2C0_SDA
#define GPIO_gyroscope_SCL_PORT                                            GPIOA
#define GPIO_gyroscope_SCL_PIN                                     DL_GPIO_PIN_1
#define GPIO_gyroscope_IOMUX_SCL                                  (IOMUX_PINCM2)
#define GPIO_gyroscope_IOMUX_SCL_FUNC                   IOMUX_PINCM2_PF_I2C0_SCL


/* Defines for VOFA_UART_1_TI3 */
#define VOFA_UART_1_TI3_INST                                               UART3
#define VOFA_UART_1_TI3_INST_FREQUENCY                                  80000000
#define VOFA_UART_1_TI3_INST_IRQHandler                         UART3_IRQHandler
#define VOFA_UART_1_TI3_INST_INT_IRQN                             UART3_INT_IRQn
#define GPIO_VOFA_UART_1_TI3_RX_PORT                                       GPIOA
#define GPIO_VOFA_UART_1_TI3_TX_PORT                                       GPIOA
#define GPIO_VOFA_UART_1_TI3_RX_PIN                               DL_GPIO_PIN_13
#define GPIO_VOFA_UART_1_TI3_TX_PIN                               DL_GPIO_PIN_14
#define GPIO_VOFA_UART_1_TI3_IOMUX_RX                            (IOMUX_PINCM35)
#define GPIO_VOFA_UART_1_TI3_IOMUX_TX                            (IOMUX_PINCM36)
#define GPIO_VOFA_UART_1_TI3_IOMUX_RX_FUNC               IOMUX_PINCM35_PF_UART3_RX
#define GPIO_VOFA_UART_1_TI3_IOMUX_TX_FUNC               IOMUX_PINCM36_PF_UART3_TX
#define VOFA_UART_1_TI3_BAUD_RATE                                       (115200)
#define VOFA_UART_1_TI3_IBRD_80_MHZ_115200_BAUD                             (43)
#define VOFA_UART_1_TI3_FBRD_80_MHZ_115200_BAUD                             (26)
/* Defines for UART_2_TI_2 */
#define UART_2_TI_2_INST                                                   UART2
#define UART_2_TI_2_INST_FREQUENCY                                      40000000
#define UART_2_TI_2_INST_IRQHandler                             UART2_IRQHandler
#define UART_2_TI_2_INST_INT_IRQN                                 UART2_INT_IRQn
#define GPIO_UART_2_TI_2_RX_PORT                                           GPIOB
#define GPIO_UART_2_TI_2_TX_PORT                                           GPIOB
#define GPIO_UART_2_TI_2_RX_PIN                                   DL_GPIO_PIN_16
#define GPIO_UART_2_TI_2_TX_PIN                                   DL_GPIO_PIN_15
#define GPIO_UART_2_TI_2_IOMUX_RX                                (IOMUX_PINCM33)
#define GPIO_UART_2_TI_2_IOMUX_TX                                (IOMUX_PINCM32)
#define GPIO_UART_2_TI_2_IOMUX_RX_FUNC                 IOMUX_PINCM33_PF_UART2_RX
#define GPIO_UART_2_TI_2_IOMUX_TX_FUNC                 IOMUX_PINCM32_PF_UART2_TX
#define UART_2_TI_2_BAUD_RATE                                           (230400)
#define UART_2_TI_2_IBRD_40_MHZ_230400_BAUD                                 (10)
#define UART_2_TI_2_FBRD_40_MHZ_230400_BAUD                                 (54)
/* Defines for UART_3_TI_1 */
#define UART_3_TI_1_INST                                                   UART1
#define UART_3_TI_1_INST_FREQUENCY                                      40000000
#define UART_3_TI_1_INST_IRQHandler                             UART1_IRQHandler
#define UART_3_TI_1_INST_INT_IRQN                                 UART1_INT_IRQn
#define GPIO_UART_3_TI_1_RX_PORT                                           GPIOB
#define GPIO_UART_3_TI_1_TX_PORT                                           GPIOB
#define GPIO_UART_3_TI_1_RX_PIN                                    DL_GPIO_PIN_7
#define GPIO_UART_3_TI_1_TX_PIN                                    DL_GPIO_PIN_6
#define GPIO_UART_3_TI_1_IOMUX_RX                                (IOMUX_PINCM24)
#define GPIO_UART_3_TI_1_IOMUX_TX                                (IOMUX_PINCM23)
#define GPIO_UART_3_TI_1_IOMUX_RX_FUNC                 IOMUX_PINCM24_PF_UART1_RX
#define GPIO_UART_3_TI_1_IOMUX_TX_FUNC                 IOMUX_PINCM23_PF_UART1_TX
#define UART_3_TI_1_BAUD_RATE                                           (115200)
#define UART_3_TI_1_IBRD_40_MHZ_115200_BAUD                                 (21)
#define UART_3_TI_1_FBRD_40_MHZ_115200_BAUD                                 (45)
/* Defines for UART_4_TI_0 */
#define UART_4_TI_0_INST                                                   UART0
#define UART_4_TI_0_INST_FREQUENCY                                      40000000
#define UART_4_TI_0_INST_IRQHandler                             UART0_IRQHandler
#define UART_4_TI_0_INST_INT_IRQN                                 UART0_INT_IRQn
#define GPIO_UART_4_TI_0_RX_PORT                                           GPIOA
#define GPIO_UART_4_TI_0_TX_PORT                                           GPIOA
#define GPIO_UART_4_TI_0_RX_PIN                                   DL_GPIO_PIN_11
#define GPIO_UART_4_TI_0_TX_PIN                                   DL_GPIO_PIN_10
#define GPIO_UART_4_TI_0_IOMUX_RX                                (IOMUX_PINCM22)
#define GPIO_UART_4_TI_0_IOMUX_TX                                (IOMUX_PINCM21)
#define GPIO_UART_4_TI_0_IOMUX_RX_FUNC                 IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_4_TI_0_IOMUX_TX_FUNC                 IOMUX_PINCM21_PF_UART0_TX
#define UART_4_TI_0_BAUD_RATE                                           (115200)
#define UART_4_TI_0_IBRD_40_MHZ_115200_BAUD                                 (21)
#define UART_4_TI_0_FBRD_40_MHZ_115200_BAUD                                 (45)





/* Defines for GRAY_ADC */
#define GRAY_ADC_INST                                                       ADC0
#define GRAY_ADC_INST_IRQHandler                                 ADC0_IRQHandler
#define GRAY_ADC_INST_INT_IRQN                                   (ADC0_INT_IRQn)
#define GRAY_ADC_ADCMEM_0                                     DL_ADC12_MEM_IDX_0
#define GRAY_ADC_ADCMEM_0_REF                    DL_ADC12_REFERENCE_VOLTAGE_VDDA
#define GRAY_ADC_ADCMEM_0_REF_VOLTAGE_V                                      3.3
#define GPIO_GRAY_ADC_C7_PORT                                              GPIOA
#define GPIO_GRAY_ADC_C7_PIN                                      DL_GPIO_PIN_22
#define GPIO_GRAY_ADC_IOMUX_C7                                   (IOMUX_PINCM47)
#define GPIO_GRAY_ADC_IOMUX_C7_FUNC               (IOMUX_PINCM47_PF_UNCONNECTED)


/* Defines for VREF */
#define VREF_VOLTAGE_MV                                                     2500




/* Port definition for Pin Group LED_board */
#define LED_board_PORT                                                   (GPIOA)

/* Defines for LED0: GPIOA.28 with pinCMx 3 on package pin 35 */
#define LED_board_LED0_PIN                                      (DL_GPIO_PIN_28)
#define LED_board_LED0_IOMUX                                      (IOMUX_PINCM3)
/* Port definition for Pin Group KEY1 */
#define KEY1_PORT                                                        (GPIOA)

/* Defines for PIN_KEY1: GPIOA.12 with pinCMx 34 on package pin 5 */
#define KEY1_PIN_KEY1_PIN                                       (DL_GPIO_PIN_12)
#define KEY1_PIN_KEY1_IOMUX                                      (IOMUX_PINCM34)
/* Port definition for Pin Group KEY2 */
#define KEY2_PORT                                                        (GPIOA)

/* Defines for PIN_KEY2: GPIOA.29 with pinCMx 4 on package pin 36 */
#define KEY2_PIN_KEY2_PIN                                       (DL_GPIO_PIN_29)
#define KEY2_PIN_KEY2_IOMUX                                       (IOMUX_PINCM4)
/* Port definition for Pin Group LED_1 */
#define LED_1_PORT                                                       (GPIOA)

/* Defines for PIN_0: GPIOA.31 with pinCMx 6 on package pin 39 */
#define LED_1_PIN_0_PIN                                         (DL_GPIO_PIN_31)
#define LED_1_PIN_0_IOMUX                                         (IOMUX_PINCM6)
/* Port definition for Pin Group LED_2 */
#define LED_2_PORT                                                       (GPIOB)

/* Defines for PIN_1: GPIOB.1 with pinCMx 13 on package pin 48 */
#define LED_2_PIN_1_PIN                                          (DL_GPIO_PIN_1)
#define LED_2_PIN_1_IOMUX                                        (IOMUX_PINCM13)
/* Port definition for Pin Group BUZZER */
#define BUZZER_PORT                                                      (GPIOB)

/* Defines for PIN_BUZZER: GPIOB.0 with pinCMx 12 on package pin 47 */
#define BUZZER_PIN_BUZZER_PIN                                    (DL_GPIO_PIN_0)
#define BUZZER_PIN_BUZZER_IOMUX                                  (IOMUX_PINCM12)
/* Port definition for Pin Group AD0 */
#define AD0_PORT                                                         (GPIOB)

/* Defines for PIN_AD0: GPIOB.24 with pinCMx 52 on package pin 23 */
#define AD0_PIN_AD0_PIN                                         (DL_GPIO_PIN_24)
#define AD0_PIN_AD0_IOMUX                                        (IOMUX_PINCM52)
/* Port definition for Pin Group AD1_and_AD2 */
#define AD1_and_AD2_PORT                                                 (GPIOA)

/* Defines for PIN_AD1: GPIOA.30 with pinCMx 5 on package pin 37 */
#define AD1_and_AD2_PIN_AD1_PIN                                 (DL_GPIO_PIN_30)
#define AD1_and_AD2_PIN_AD1_IOMUX                                 (IOMUX_PINCM5)
/* Defines for PIN_AD2: GPIOA.7 with pinCMx 14 on package pin 49 */
#define AD1_and_AD2_PIN_AD2_PIN                                  (DL_GPIO_PIN_7)
#define AD1_and_AD2_PIN_AD2_IOMUX                                (IOMUX_PINCM14)
/* Port definition for Pin Group MOTOR_0_dir */
#define MOTOR_0_dir_PORT                                                 (GPIOA)

/* Defines for PIN_M0_dir_1: GPIOA.15 with pinCMx 37 on package pin 8 */
#define MOTOR_0_dir_PIN_M0_dir_1_PIN                            (DL_GPIO_PIN_15)
#define MOTOR_0_dir_PIN_M0_dir_1_IOMUX                           (IOMUX_PINCM37)
/* Defines for PIN_M0_dir_2: GPIOA.16 with pinCMx 38 on package pin 9 */
#define MOTOR_0_dir_PIN_M0_dir_2_PIN                            (DL_GPIO_PIN_16)
#define MOTOR_0_dir_PIN_M0_dir_2_IOMUX                           (IOMUX_PINCM38)
/* Port definition for Pin Group MOTOR_1_dir */
#define MOTOR_1_dir_PORT                                                 (GPIOA)

/* Defines for PIN_M1_dir_1: GPIOA.17 with pinCMx 39 on package pin 10 */
#define MOTOR_1_dir_PIN_M1_dir_1_PIN                            (DL_GPIO_PIN_17)
#define MOTOR_1_dir_PIN_M1_dir_1_IOMUX                           (IOMUX_PINCM39)
/* Defines for PIN_M1_dir_2: GPIOA.18 with pinCMx 40 on package pin 11 */
#define MOTOR_1_dir_PIN_M1_dir_2_PIN                            (DL_GPIO_PIN_18)
#define MOTOR_1_dir_PIN_M1_dir_2_IOMUX                           (IOMUX_PINCM40)
/* Port definition for Pin Group MOTOR_2_dir_VREFFORBBIDEN */
#define MOTOR_2_dir_VREFFORBBIDEN_PORT                                   (GPIOA)

/* Defines for PIN_M2_dir_1: GPIOA.4 with pinCMx 9 on package pin 44 */
#define MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_1_PIN               (DL_GPIO_PIN_4)
#define MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_1_IOMUX              (IOMUX_PINCM9)
/* Defines for PIN_M2_dir_2: GPIOA.24 with pinCMx 54 on package pin 25 */
#define MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_2_PIN              (DL_GPIO_PIN_24)
#define MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_2_IOMUX             (IOMUX_PINCM54)
/* Defines for PIN_M3_dir_1: GPIOA.25 with pinCMx 55 on package pin 26 */
#define MOTOR_3_dir_PIN_M3_dir_1_PORT                                    (GPIOA)
#define MOTOR_3_dir_PIN_M3_dir_1_PIN                            (DL_GPIO_PIN_25)
#define MOTOR_3_dir_PIN_M3_dir_1_IOMUX                           (IOMUX_PINCM55)
/* Defines for PIN_M3_dir_2: GPIOB.25 with pinCMx 56 on package pin 27 */
#define MOTOR_3_dir_PIN_M3_dir_2_PORT                                    (GPIOB)
#define MOTOR_3_dir_PIN_M3_dir_2_PIN                            (DL_GPIO_PIN_25)
#define MOTOR_3_dir_PIN_M3_dir_2_IOMUX                           (IOMUX_PINCM56)
/* Port definition for Pin Group MOTOR_0_Encoder */
#define MOTOR_0_Encoder_PORT                                             (GPIOB)

/* Defines for PIN_M0_Encoder_A: GPIOB.18 with pinCMx 44 on package pin 15 */
// pins affected by this interrupt request:["PIN_M0_Encoder_A","PIN_M0_Encoder_B"]
#define MOTOR_0_Encoder_INT_IRQN                                (GPIOB_INT_IRQn)
#define MOTOR_0_Encoder_INT_IIDX                (DL_INTERRUPT_GROUP1_IIDX_GPIOB)
#define MOTOR_0_Encoder_PIN_M0_Encoder_A_IIDX               (DL_GPIO_IIDX_DIO18)
#define MOTOR_0_Encoder_PIN_M0_Encoder_A_PIN                    (DL_GPIO_PIN_18)
#define MOTOR_0_Encoder_PIN_M0_Encoder_A_IOMUX                   (IOMUX_PINCM44)
/* Defines for PIN_M0_Encoder_B: GPIOB.17 with pinCMx 43 on package pin 14 */
#define MOTOR_0_Encoder_PIN_M0_Encoder_B_IIDX               (DL_GPIO_IIDX_DIO17)
#define MOTOR_0_Encoder_PIN_M0_Encoder_B_PIN                    (DL_GPIO_PIN_17)
#define MOTOR_0_Encoder_PIN_M0_Encoder_B_IOMUX                   (IOMUX_PINCM43)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_SYSCTL_CLK_init(void);

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);
void SYSCFG_DL_SERVO_0_init(void);
void SYSCFG_DL_MOTOR_init(void);
void SYSCFG_DL_MOTOR_encoder_init(void);
void SYSCFG_DL_TASK_init(void);
void SYSCFG_DL_gyroscope_init(void);
void SYSCFG_DL_VOFA_UART_1_TI3_init(void);
void SYSCFG_DL_UART_2_TI_2_init(void);
void SYSCFG_DL_UART_3_TI_1_init(void);
void SYSCFG_DL_UART_4_TI_0_init(void);
void SYSCFG_DL_GRAY_ADC_init(void);
void SYSCFG_DL_VREF_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
