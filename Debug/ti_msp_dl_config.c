/*
 * Copyright (c) 2023, Texas Instruments Incorporated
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
 *  ============ ti_msp_dl_config.c =============
 *  Configured MSPM0 DriverLib module definitions
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */

#include "ti_msp_dl_config.h"

DL_TimerA_backupConfig gMOTORBackup;
DL_TimerG_backupConfig gMOTOR_encoderBackup;
DL_TimerA_backupConfig gTASKBackup;
DL_UART_Main_backupConfig gVOFA_UART_1_TI3Backup;

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform any initialization needed before using any board APIs
 */
SYSCONFIG_WEAK void SYSCFG_DL_init(void)
{
    SYSCFG_DL_initPower();
    SYSCFG_DL_GPIO_init();
    /* Module-Specific Initializations*/
    SYSCFG_DL_SYSCTL_init();
    SYSCFG_DL_SERVO_0_init();
    SYSCFG_DL_MOTOR_init();
    SYSCFG_DL_MOTOR_encoder_init();
    SYSCFG_DL_TASK_init();
    SYSCFG_DL_gyroscope_init();
    SYSCFG_DL_VOFA_UART_1_TI3_init();
    SYSCFG_DL_UART_2_TI_2_init();
    SYSCFG_DL_UART_3_TI_1_init();
    SYSCFG_DL_UART_4_TI_0_init();
    SYSCFG_DL_GRAY_ADC_init();
    SYSCFG_DL_VREF_init();
    SYSCFG_DL_SYSCTL_CLK_init();
    /* Ensure backup structures have no valid state */
	gMOTORBackup.backupRdy 	= false;
	gMOTOR_encoderBackup.backupRdy 	= false;
	gTASKBackup.backupRdy 	= false;
	gVOFA_UART_1_TI3Backup.backupRdy 	= false;

}
/*
 * User should take care to save and restore register configuration in application.
 * See Retention Configuration section for more details.
 */
SYSCONFIG_WEAK bool SYSCFG_DL_saveConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerA_saveConfiguration(MOTOR_INST, &gMOTORBackup);
	retStatus &= DL_TimerG_saveConfiguration(MOTOR_encoder_INST, &gMOTOR_encoderBackup);
	retStatus &= DL_TimerA_saveConfiguration(TASK_INST, &gTASKBackup);
	retStatus &= DL_UART_Main_saveConfiguration(VOFA_UART_1_TI3_INST, &gVOFA_UART_1_TI3Backup);

    return retStatus;
}


SYSCONFIG_WEAK bool SYSCFG_DL_restoreConfiguration(void)
{
    bool retStatus = true;

	retStatus &= DL_TimerA_restoreConfiguration(MOTOR_INST, &gMOTORBackup, false);
	retStatus &= DL_TimerG_restoreConfiguration(MOTOR_encoder_INST, &gMOTOR_encoderBackup, false);
	retStatus &= DL_TimerA_restoreConfiguration(TASK_INST, &gTASKBackup, false);
	retStatus &= DL_UART_Main_restoreConfiguration(VOFA_UART_1_TI3_INST, &gVOFA_UART_1_TI3Backup);

    return retStatus;
}

SYSCONFIG_WEAK void SYSCFG_DL_initPower(void)
{
    DL_GPIO_reset(GPIOA);
    DL_GPIO_reset(GPIOB);
    DL_TimerG_reset(SERVO_0_INST);
    DL_TimerA_reset(MOTOR_INST);
    DL_TimerG_reset(MOTOR_encoder_INST);
    DL_TimerA_reset(TASK_INST);
    DL_I2C_reset(gyroscope_INST);
    DL_UART_Main_reset(VOFA_UART_1_TI3_INST);
    DL_UART_Main_reset(UART_2_TI_2_INST);
    DL_UART_Main_reset(UART_3_TI_1_INST);
    DL_UART_Main_reset(UART_4_TI_0_INST);
    DL_ADC12_reset(GRAY_ADC_INST);
    DL_VREF_reset(VREF);

    DL_GPIO_enablePower(GPIOA);
    DL_GPIO_enablePower(GPIOB);
    DL_TimerG_enablePower(SERVO_0_INST);
    DL_TimerA_enablePower(MOTOR_INST);
    DL_TimerG_enablePower(MOTOR_encoder_INST);
    DL_TimerA_enablePower(TASK_INST);
    DL_I2C_enablePower(gyroscope_INST);
    DL_UART_Main_enablePower(VOFA_UART_1_TI3_INST);
    DL_UART_Main_enablePower(UART_2_TI_2_INST);
    DL_UART_Main_enablePower(UART_3_TI_1_INST);
    DL_UART_Main_enablePower(UART_4_TI_0_INST);
    DL_ADC12_enablePower(GRAY_ADC_INST);
    DL_VREF_enablePower(VREF);
    delay_cycles(POWER_STARTUP_DELAY);
}

SYSCONFIG_WEAK void SYSCFG_DL_GPIO_init(void)
{

    DL_GPIO_initPeripheralOutputFunction(GPIO_SERVO_0_C0_IOMUX,GPIO_SERVO_0_C0_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_SERVO_0_C0_PORT, GPIO_SERVO_0_C0_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_SERVO_0_C1_IOMUX,GPIO_SERVO_0_C1_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_SERVO_0_C1_PORT, GPIO_SERVO_0_C1_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_MOTOR_C0_IOMUX,GPIO_MOTOR_C0_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_MOTOR_C0_PORT, GPIO_MOTOR_C0_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_MOTOR_C1_IOMUX,GPIO_MOTOR_C1_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_MOTOR_C1_PORT, GPIO_MOTOR_C1_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_MOTOR_C2_IOMUX,GPIO_MOTOR_C2_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_MOTOR_C2_PORT, GPIO_MOTOR_C2_PIN);
    DL_GPIO_initPeripheralOutputFunction(GPIO_MOTOR_C3_IOMUX,GPIO_MOTOR_C3_IOMUX_FUNC);
    DL_GPIO_enableOutput(GPIO_MOTOR_C3_PORT, GPIO_MOTOR_C3_PIN);

    DL_GPIO_initPeripheralInputFunction(GPIO_MOTOR_encoder_PHA_IOMUX,GPIO_MOTOR_encoder_PHA_IOMUX_FUNC);
    DL_GPIO_initPeripheralInputFunction(GPIO_MOTOR_encoder_PHB_IOMUX,GPIO_MOTOR_encoder_PHB_IOMUX_FUNC);

    DL_GPIO_initPeripheralInputFunctionFeatures(GPIO_gyroscope_IOMUX_SDA,
        GPIO_gyroscope_IOMUX_SDA_FUNC, DL_GPIO_INVERSION_DISABLE,
        DL_GPIO_RESISTOR_NONE, DL_GPIO_HYSTERESIS_DISABLE,
        DL_GPIO_WAKEUP_DISABLE);
    DL_GPIO_initPeripheralInputFunctionFeatures(GPIO_gyroscope_IOMUX_SCL,
        GPIO_gyroscope_IOMUX_SCL_FUNC, DL_GPIO_INVERSION_DISABLE,
        DL_GPIO_RESISTOR_NONE, DL_GPIO_HYSTERESIS_DISABLE,
        DL_GPIO_WAKEUP_DISABLE);
    DL_GPIO_enableHiZ(GPIO_gyroscope_IOMUX_SDA);
    DL_GPIO_enableHiZ(GPIO_gyroscope_IOMUX_SCL);

    DL_GPIO_initPeripheralOutputFunction(
        GPIO_VOFA_UART_1_TI3_IOMUX_TX, GPIO_VOFA_UART_1_TI3_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_VOFA_UART_1_TI3_IOMUX_RX, GPIO_VOFA_UART_1_TI3_IOMUX_RX_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_UART_2_TI_2_IOMUX_TX, GPIO_UART_2_TI_2_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_UART_2_TI_2_IOMUX_RX, GPIO_UART_2_TI_2_IOMUX_RX_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_UART_3_TI_1_IOMUX_TX, GPIO_UART_3_TI_1_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_UART_3_TI_1_IOMUX_RX, GPIO_UART_3_TI_1_IOMUX_RX_FUNC);
    DL_GPIO_initPeripheralOutputFunction(
        GPIO_UART_4_TI_0_IOMUX_TX, GPIO_UART_4_TI_0_IOMUX_TX_FUNC);
    DL_GPIO_initPeripheralInputFunction(
        GPIO_UART_4_TI_0_IOMUX_RX, GPIO_UART_4_TI_0_IOMUX_RX_FUNC);

    DL_GPIO_initDigitalOutput(LED_board_LED0_IOMUX);

    DL_GPIO_initDigitalInputFeatures(KEY1_PIN_KEY1_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(KEY2_PIN_KEY2_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_UP,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalOutput(LED_1_PIN_0_IOMUX);

    DL_GPIO_initDigitalOutput(LED_2_PIN_1_IOMUX);

    DL_GPIO_initDigitalOutputFeatures(BUZZER_PIN_BUZZER_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_PULL_DOWN,
		 DL_GPIO_DRIVE_STRENGTH_LOW, DL_GPIO_HIZ_DISABLE);

    DL_GPIO_initDigitalOutput(AD0_PIN_AD0_IOMUX);

    DL_GPIO_initDigitalOutput(AD1_and_AD2_PIN_AD1_IOMUX);

    DL_GPIO_initDigitalOutput(AD1_and_AD2_PIN_AD2_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_0_dir_PIN_M0_dir_1_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_0_dir_PIN_M0_dir_2_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_1_dir_PIN_M1_dir_1_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_1_dir_PIN_M1_dir_2_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_1_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_2_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_3_dir_PIN_M3_dir_1_IOMUX);

    DL_GPIO_initDigitalOutput(MOTOR_3_dir_PIN_M3_dir_2_IOMUX);

    DL_GPIO_initDigitalInputFeatures(MOTOR_0_Encoder_PIN_M0_Encoder_A_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_NONE,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_initDigitalInputFeatures(MOTOR_0_Encoder_PIN_M0_Encoder_B_IOMUX,
		 DL_GPIO_INVERSION_DISABLE, DL_GPIO_RESISTOR_NONE,
		 DL_GPIO_HYSTERESIS_DISABLE, DL_GPIO_WAKEUP_DISABLE);

    DL_GPIO_clearPins(GPIOA, LED_board_LED0_PIN |
		LED_1_PIN_0_PIN |
		AD1_and_AD2_PIN_AD1_PIN |
		AD1_and_AD2_PIN_AD2_PIN |
		MOTOR_0_dir_PIN_M0_dir_1_PIN |
		MOTOR_0_dir_PIN_M0_dir_2_PIN |
		MOTOR_1_dir_PIN_M1_dir_1_PIN |
		MOTOR_1_dir_PIN_M1_dir_2_PIN |
		MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_1_PIN |
		MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_2_PIN |
		MOTOR_3_dir_PIN_M3_dir_1_PIN);
    DL_GPIO_enableOutput(GPIOA, LED_board_LED0_PIN |
		LED_1_PIN_0_PIN |
		AD1_and_AD2_PIN_AD1_PIN |
		AD1_and_AD2_PIN_AD2_PIN |
		MOTOR_0_dir_PIN_M0_dir_1_PIN |
		MOTOR_0_dir_PIN_M0_dir_2_PIN |
		MOTOR_1_dir_PIN_M1_dir_1_PIN |
		MOTOR_1_dir_PIN_M1_dir_2_PIN |
		MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_1_PIN |
		MOTOR_2_dir_VREFFORBBIDEN_PIN_M2_dir_2_PIN |
		MOTOR_3_dir_PIN_M3_dir_1_PIN);
    DL_GPIO_setLowerPinsPolarity(GPIOA, DL_GPIO_PIN_12_EDGE_FALL);
    DL_GPIO_clearPins(GPIOB, LED_2_PIN_1_PIN |
		BUZZER_PIN_BUZZER_PIN |
		AD0_PIN_AD0_PIN |
		MOTOR_3_dir_PIN_M3_dir_2_PIN);
    DL_GPIO_enableOutput(GPIOB, LED_2_PIN_1_PIN |
		BUZZER_PIN_BUZZER_PIN |
		AD0_PIN_AD0_PIN |
		MOTOR_3_dir_PIN_M3_dir_2_PIN);
    DL_GPIO_setUpperPinsPolarity(GPIOB, DL_GPIO_PIN_18_EDGE_RISE_FALL |
		DL_GPIO_PIN_17_EDGE_RISE_FALL);
    DL_GPIO_clearInterruptStatus(GPIOB, MOTOR_0_Encoder_PIN_M0_Encoder_A_PIN |
		MOTOR_0_Encoder_PIN_M0_Encoder_B_PIN);
    DL_GPIO_enableInterrupt(GPIOB, MOTOR_0_Encoder_PIN_M0_Encoder_A_PIN |
		MOTOR_0_Encoder_PIN_M0_Encoder_B_PIN);

}


static const DL_SYSCTL_SYSPLLConfig gSYSPLLConfig = {
    .inputFreq              = DL_SYSCTL_SYSPLL_INPUT_FREQ_32_48_MHZ,
	.rDivClk2x              = 1,
	.rDivClk1               = 0,
	.rDivClk0               = 0,
	.enableCLK2x            = DL_SYSCTL_SYSPLL_CLK2X_DISABLE,
	.enableCLK1             = DL_SYSCTL_SYSPLL_CLK1_DISABLE,
	.enableCLK0             = DL_SYSCTL_SYSPLL_CLK0_ENABLE,
	.sysPLLMCLK             = DL_SYSCTL_SYSPLL_MCLK_CLK0,
	.sysPLLRef              = DL_SYSCTL_SYSPLL_REF_SYSOSC,
	.qDiv                   = 4,
	.pDiv                   = DL_SYSCTL_SYSPLL_PDIV_1
};

SYSCONFIG_WEAK bool SYSCFG_DL_SYSCTL_SYSPLL_init(void)
{
    bool fFCCRatioStatus = false;
    uint32_t fFCCSysoscCount;
    uint32_t fFCCPllCount;
    uint32_t fFCCRatio;
    uint32_t fccTimeOutCounter;

    DL_SYSCTL_setFCCPeriods( DL_SYSCTL_FCC_TRIG_CNT_01 );

    /* Measuring PLL. */
    DL_SYSCTL_configFCC(DL_SYSCTL_FCC_TRIG_TYPE_RISE_RISE,
                        DL_SYSCTL_FCC_TRIG_SOURCE_LFCLK,
                        DL_SYSCTL_FCC_CLOCK_SOURCE_SYSPLLCLK0);
    /* Get SYSPLL frequency using FCC */
    fccTimeOutCounter = 0;
    DL_SYSCTL_startFCC();
    while (DL_SYSCTL_isFCCDone() == 0) {
        delay_cycles(977);  /* 1x LFCLK cycle = 32MHz/32.768kHz = 977, 30.5us */
        fccTimeOutCounter++;
        if(fccTimeOutCounter > 65){
            /* Timeout set to approximately 2ms (user-customizable) */
            break;
        }
    }

    /* get measA= SYSPLLCLK0 freq wrt LFOSC*/
    fFCCPllCount = DL_SYSCTL_readFCC();

    /* Measuring SYSPLL Source */
    DL_SYSCTL_configFCC(DL_SYSCTL_FCC_TRIG_TYPE_RISE_RISE,
                        DL_SYSCTL_FCC_TRIG_SOURCE_LFCLK,
                        DL_SYSCTL_FCC_CLOCK_SOURCE_SYSOSC);
    /* Get SYSPLL frequency using FCC */
    fccTimeOutCounter = 0;
    DL_SYSCTL_startFCC();
    while (DL_SYSCTL_isFCCDone() == 0) {
        delay_cycles(977);  /* 1x LFCLK cycle = 32MHz/32.768kHz = 977, 30.5us */
        fccTimeOutCounter++;
        if(fccTimeOutCounter > 65){
            /* Timeout set to approximately 2ms (user-customizable) */
            break;
        }
    }

    /* get measB= SYSOSC freq wrt LFOSC*/
    fFCCSysoscCount = DL_SYSCTL_readFCC();

    /* Get ratio of both measurements*/
    fFCCRatio = (fFCCPllCount * FLOAT_TO_INT_SCALE) / fFCCSysoscCount;
    /* Check ratio is within bounds*/
    if ((FCC_LOWER_BOUND <  fFCCRatio) && (fFCCRatio < FCC_UPPER_BOUND))
    {
        /* ratio is good for proceeding into application code. */
        fFCCRatioStatus = true;
    }

    return fFCCRatioStatus;
}
SYSCONFIG_WEAK void SYSCFG_DL_SYSCTL_init(void)
{

	//Low Power Mode is configured to be SLEEP0
    DL_SYSCTL_setBORThreshold(DL_SYSCTL_BOR_THRESHOLD_LEVEL_0);
    DL_SYSCTL_setFlashWaitState(DL_SYSCTL_FLASH_WAIT_STATE_2);

    
	DL_SYSCTL_setSYSOSCFreq(DL_SYSCTL_SYSOSC_FREQ_BASE);
    DL_SYSCTL_configSYSPLL((DL_SYSCTL_SYSPLLConfig *) &gSYSPLLConfig);

    /*
     * [SYSPLL_ERR_01]
     * PLL Incorrect locking WA start.
     * Insert after every PLL enable.
     * This can lead an infinite loop if the condition persists
     * and can block entry to the application code.
     */

    while (SYSCFG_DL_SYSCTL_SYSPLL_init() == false)
    {
        /* Toggle SYSPLL enable to re-enable SYSPLL and re-check incorrect locking */
        DL_SYSCTL_disableSYSPLL();
        DL_SYSCTL_enableSYSPLL();

        /* Wait until SYSPLL startup is stabilized*/
        while ((DL_SYSCTL_getClockStatus() & SYSCTL_CLKSTATUS_SYSPLLGOOD_MASK) != DL_SYSCTL_CLK_STATUS_SYSPLL_GOOD){}
    }
    DL_SYSCTL_setULPCLKDivider(DL_SYSCTL_ULPCLK_DIV_2);
    DL_SYSCTL_setMCLKSource(SYSOSC, HSCLK, DL_SYSCTL_HSCLK_SOURCE_SYSPLL);

}
SYSCONFIG_WEAK void SYSCFG_DL_SYSCTL_CLK_init(void) {
    while ((DL_SYSCTL_getClockStatus() & (DL_SYSCTL_CLK_STATUS_SYSPLL_GOOD
		 | DL_SYSCTL_CLK_STATUS_HSCLK_GOOD
		 | DL_SYSCTL_CLK_STATUS_LFOSC_GOOD))
	       != (DL_SYSCTL_CLK_STATUS_SYSPLL_GOOD
		 | DL_SYSCTL_CLK_STATUS_HSCLK_GOOD
		 | DL_SYSCTL_CLK_STATUS_LFOSC_GOOD))
	{
		/* Ensure that clocks are in default POR configuration before initialization.
		* Additionally once LFXT is enabled, the internal LFOSC is disabled, and cannot
		* be re-enabled other than by executing a BOOTRST. */
		;
	}
}



/*
 * Timer clock configuration to be sourced by  / 8 (5000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   500000 Hz = 5000000 Hz / (8 * (9 + 1))
 */
static const DL_TimerG_ClockConfig gSERVO_0ClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_8,
    .prescale = 9U
};

static const DL_TimerG_PWMConfig gSERVO_0Config = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN,
    .period = 20000,
    .isTimerWithFourCC = true,
    .startTimer = DL_TIMER_STOP,
};

SYSCONFIG_WEAK void SYSCFG_DL_SERVO_0_init(void) {

    DL_TimerG_setClockConfig(
        SERVO_0_INST, (DL_TimerG_ClockConfig *) &gSERVO_0ClockConfig);

    DL_TimerG_initPWMMode(
        SERVO_0_INST, (DL_TimerG_PWMConfig *) &gSERVO_0Config);

    // Set Counter control to the smallest CC index being used
    DL_TimerG_setCounterControl(SERVO_0_INST,DL_TIMER_CZC_CCCTL0_ZCOND,DL_TIMER_CAC_CCCTL0_ACOND,DL_TIMER_CLC_CCCTL0_LCOND);

    DL_TimerG_setCaptureCompareOutCtl(SERVO_0_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERG_CAPTURE_COMPARE_0_INDEX);

    DL_TimerG_setCaptCompUpdateMethod(SERVO_0_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERG_CAPTURE_COMPARE_0_INDEX);
    DL_TimerG_setCaptureCompareValue(SERVO_0_INST, 18500, DL_TIMER_CC_0_INDEX);

    DL_TimerG_setCaptureCompareOutCtl(SERVO_0_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERG_CAPTURE_COMPARE_1_INDEX);

    DL_TimerG_setCaptCompUpdateMethod(SERVO_0_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERG_CAPTURE_COMPARE_1_INDEX);
    DL_TimerG_setCaptureCompareValue(SERVO_0_INST, 18492, DL_TIMER_CC_1_INDEX);

    DL_TimerG_enableClock(SERVO_0_INST);


    
    DL_TimerG_setCCPDirection(SERVO_0_INST , DL_TIMER_CC0_OUTPUT | DL_TIMER_CC1_OUTPUT );


}
/*
 * Timer clock configuration to be sourced by  / 1 (80000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   80000000 Hz = 80000000 Hz / (1 * (0 + 1))
 */
static const DL_TimerA_ClockConfig gMOTORClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_1,
    .prescale = 0U
};

static const DL_TimerA_PWMConfig gMOTORConfig = {
    .pwmMode = DL_TIMER_PWM_MODE_EDGE_ALIGN_UP,
    .period = 8000,
    .isTimerWithFourCC = true,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_MOTOR_init(void) {

    DL_TimerA_setClockConfig(
        MOTOR_INST, (DL_TimerA_ClockConfig *) &gMOTORClockConfig);

    DL_TimerA_initPWMMode(
        MOTOR_INST, (DL_TimerA_PWMConfig *) &gMOTORConfig);

    // Set Counter control to the smallest CC index being used
    DL_TimerA_setCounterControl(MOTOR_INST,DL_TIMER_CZC_CCCTL0_ZCOND,DL_TIMER_CAC_CCCTL0_ACOND,DL_TIMER_CLC_CCCTL0_LCOND);

    DL_TimerA_setCaptureCompareOutCtl(MOTOR_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERA_CAPTURE_COMPARE_0_INDEX);

    DL_TimerA_setCaptCompUpdateMethod(MOTOR_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_0_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_0_INDEX);

    DL_TimerA_setCaptureCompareOutCtl(MOTOR_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERA_CAPTURE_COMPARE_1_INDEX);

    DL_TimerA_setCaptCompUpdateMethod(MOTOR_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_1_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_1_INDEX);

    DL_TimerA_setCaptureCompareOutCtl(MOTOR_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERA_CAPTURE_COMPARE_2_INDEX);

    DL_TimerA_setCaptCompUpdateMethod(MOTOR_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_2_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_2_INDEX);

    DL_TimerA_setCaptureCompareOutCtl(MOTOR_INST, DL_TIMER_CC_OCTL_INIT_VAL_LOW,
		DL_TIMER_CC_OCTL_INV_OUT_DISABLED, DL_TIMER_CC_OCTL_SRC_FUNCVAL,
		DL_TIMERA_CAPTURE_COMPARE_3_INDEX);

    DL_TimerA_setCaptCompUpdateMethod(MOTOR_INST, DL_TIMER_CC_UPDATE_METHOD_IMMEDIATE, DL_TIMERA_CAPTURE_COMPARE_3_INDEX);
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_3_INDEX);

    DL_TimerA_enableClock(MOTOR_INST);


    
    DL_TimerA_setCCPDirection(MOTOR_INST , DL_TIMER_CC0_OUTPUT | DL_TIMER_CC1_OUTPUT | DL_TIMER_CC2_OUTPUT | DL_TIMER_CC3_OUTPUT );


}


static const DL_TimerG_ClockConfig gMOTOR_encoderClockConfig = {
    .clockSel = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_1,
    .prescale = 0U
};


SYSCONFIG_WEAK void SYSCFG_DL_MOTOR_encoder_init(void) {

    DL_TimerG_setClockConfig(
        MOTOR_encoder_INST, (DL_TimerG_ClockConfig *) &gMOTOR_encoderClockConfig);

    DL_TimerG_configQEI(MOTOR_encoder_INST, DL_TIMER_QEI_MODE_2_INPUT,
        DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_0_INDEX);
    DL_TimerG_configQEI(MOTOR_encoder_INST, DL_TIMER_QEI_MODE_2_INPUT,
        DL_TIMER_CC_INPUT_INV_NOINVERT, DL_TIMER_CC_1_INDEX);
    DL_TimerG_setLoadValue(MOTOR_encoder_INST, 65535);
    DL_TimerG_enableClock(MOTOR_encoder_INST);
    DL_TimerG_startCounter(MOTOR_encoder_INST);
}



/*
 * Timer clock configuration to be sourced by BUSCLK /  (10000000 Hz)
 * timerClkFreq = (timerClkSrc / (timerClkDivRatio * (timerClkPrescale + 1)))
 *   1000000 Hz = 10000000 Hz / (8 * (9 + 1))
 */
static const DL_TimerA_ClockConfig gTASKClockConfig = {
    .clockSel    = DL_TIMER_CLOCK_BUSCLK,
    .divideRatio = DL_TIMER_CLOCK_DIVIDE_8,
    .prescale    = 9U,
};

/*
 * Timer load value (where the counter starts from) is calculated as (timerPeriod * timerClockFreq) - 1
 * TASK_INST_LOAD_VALUE = (1 ms * 1000000 Hz) - 1
 */
static const DL_TimerA_TimerConfig gTASKTimerConfig = {
    .period     = TASK_INST_LOAD_VALUE,
    .timerMode  = DL_TIMER_TIMER_MODE_PERIODIC_UP,
    .startTimer = DL_TIMER_START,
};

SYSCONFIG_WEAK void SYSCFG_DL_TASK_init(void) {

    DL_TimerA_setClockConfig(TASK_INST,
        (DL_TimerA_ClockConfig *) &gTASKClockConfig);

    DL_TimerA_initTimerMode(TASK_INST,
        (DL_TimerA_TimerConfig *) &gTASKTimerConfig);
    DL_TimerA_enableInterrupt(TASK_INST , DL_TIMERA_INTERRUPT_ZERO_EVENT);
    DL_TimerA_enableClock(TASK_INST);





}


static const DL_I2C_ClockConfig ggyroscopeClockConfig = {
    .clockSel = DL_I2C_CLOCK_BUSCLK,
    .divideRatio = DL_I2C_CLOCK_DIVIDE_1,
};

SYSCONFIG_WEAK void SYSCFG_DL_gyroscope_init(void) {

    DL_I2C_setClockConfig(gyroscope_INST,
        (DL_I2C_ClockConfig *) &ggyroscopeClockConfig);
    DL_I2C_setAnalogGlitchFilterPulseWidth(gyroscope_INST,
        DL_I2C_ANALOG_GLITCH_FILTER_WIDTH_50NS);
    DL_I2C_enableAnalogGlitchFilter(gyroscope_INST);

    /* Configure Controller Mode */
    DL_I2C_resetControllerTransfer(gyroscope_INST);
    /* Set frequency to 100000 Hz*/
    DL_I2C_setTimerPeriod(gyroscope_INST, 39);
    DL_I2C_setControllerTXFIFOThreshold(gyroscope_INST, DL_I2C_TX_FIFO_LEVEL_EMPTY);
    DL_I2C_setControllerRXFIFOThreshold(gyroscope_INST, DL_I2C_RX_FIFO_LEVEL_BYTES_1);
    DL_I2C_enableControllerClockStretching(gyroscope_INST);


    /* Enable module */
    DL_I2C_enableController(gyroscope_INST);


}

static const DL_UART_Main_ClockConfig gVOFA_UART_1_TI3ClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_BUSCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gVOFA_UART_1_TI3Config = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_VOFA_UART_1_TI3_init(void)
{
    DL_UART_Main_setClockConfig(VOFA_UART_1_TI3_INST, (DL_UART_Main_ClockConfig *) &gVOFA_UART_1_TI3ClockConfig);

    DL_UART_Main_init(VOFA_UART_1_TI3_INST, (DL_UART_Main_Config *) &gVOFA_UART_1_TI3Config);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 115200
     *  Actual baud rate: 115190.78
     */
    DL_UART_Main_setOversampling(VOFA_UART_1_TI3_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(VOFA_UART_1_TI3_INST, VOFA_UART_1_TI3_IBRD_80_MHZ_115200_BAUD, VOFA_UART_1_TI3_FBRD_80_MHZ_115200_BAUD);


    /* Configure Interrupts */
    DL_UART_Main_enableInterrupt(VOFA_UART_1_TI3_INST,
                                 DL_UART_MAIN_INTERRUPT_RX);

    /* Configure FIFOs */
    DL_UART_Main_enableFIFOs(VOFA_UART_1_TI3_INST);
    DL_UART_Main_setRXFIFOThreshold(VOFA_UART_1_TI3_INST, DL_UART_RX_FIFO_LEVEL_1_2_FULL);
    DL_UART_Main_setTXFIFOThreshold(VOFA_UART_1_TI3_INST, DL_UART_TX_FIFO_LEVEL_1_2_EMPTY);

    DL_UART_Main_enable(VOFA_UART_1_TI3_INST);
}
static const DL_UART_Main_ClockConfig gUART_2_TI_2ClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_BUSCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gUART_2_TI_2Config = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_UART_2_TI_2_init(void)
{
    DL_UART_Main_setClockConfig(UART_2_TI_2_INST, (DL_UART_Main_ClockConfig *) &gUART_2_TI_2ClockConfig);

    DL_UART_Main_init(UART_2_TI_2_INST, (DL_UART_Main_Config *) &gUART_2_TI_2Config);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 230400
     *  Actual baud rate: 230547.55
     */
    DL_UART_Main_setOversampling(UART_2_TI_2_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(UART_2_TI_2_INST, UART_2_TI_2_IBRD_40_MHZ_230400_BAUD, UART_2_TI_2_FBRD_40_MHZ_230400_BAUD);


    /* Configure Interrupts */
    DL_UART_Main_enableInterrupt(UART_2_TI_2_INST,
                                 DL_UART_MAIN_INTERRUPT_RX);


    DL_UART_Main_enable(UART_2_TI_2_INST);
}
static const DL_UART_Main_ClockConfig gUART_3_TI_1ClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_BUSCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gUART_3_TI_1Config = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_UART_3_TI_1_init(void)
{
    DL_UART_Main_setClockConfig(UART_3_TI_1_INST, (DL_UART_Main_ClockConfig *) &gUART_3_TI_1ClockConfig);

    DL_UART_Main_init(UART_3_TI_1_INST, (DL_UART_Main_Config *) &gUART_3_TI_1Config);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 115200
     *  Actual baud rate: 115190.78
     */
    DL_UART_Main_setOversampling(UART_3_TI_1_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(UART_3_TI_1_INST, UART_3_TI_1_IBRD_40_MHZ_115200_BAUD, UART_3_TI_1_FBRD_40_MHZ_115200_BAUD);



    DL_UART_Main_enable(UART_3_TI_1_INST);
}
static const DL_UART_Main_ClockConfig gUART_4_TI_0ClockConfig = {
    .clockSel    = DL_UART_MAIN_CLOCK_BUSCLK,
    .divideRatio = DL_UART_MAIN_CLOCK_DIVIDE_RATIO_1
};

static const DL_UART_Main_Config gUART_4_TI_0Config = {
    .mode        = DL_UART_MAIN_MODE_NORMAL,
    .direction   = DL_UART_MAIN_DIRECTION_TX_RX,
    .flowControl = DL_UART_MAIN_FLOW_CONTROL_NONE,
    .parity      = DL_UART_MAIN_PARITY_NONE,
    .wordLength  = DL_UART_MAIN_WORD_LENGTH_8_BITS,
    .stopBits    = DL_UART_MAIN_STOP_BITS_ONE
};

SYSCONFIG_WEAK void SYSCFG_DL_UART_4_TI_0_init(void)
{
    DL_UART_Main_setClockConfig(UART_4_TI_0_INST, (DL_UART_Main_ClockConfig *) &gUART_4_TI_0ClockConfig);

    DL_UART_Main_init(UART_4_TI_0_INST, (DL_UART_Main_Config *) &gUART_4_TI_0Config);
    /*
     * Configure baud rate by setting oversampling and baud rate divisors.
     *  Target baud rate: 115200
     *  Actual baud rate: 115190.78
     */
    DL_UART_Main_setOversampling(UART_4_TI_0_INST, DL_UART_OVERSAMPLING_RATE_16X);
    DL_UART_Main_setBaudRateDivisor(UART_4_TI_0_INST, UART_4_TI_0_IBRD_40_MHZ_115200_BAUD, UART_4_TI_0_FBRD_40_MHZ_115200_BAUD);



    DL_UART_Main_enable(UART_4_TI_0_INST);
}

/* GRAY_ADC Initialization */
static const DL_ADC12_ClockConfig gGRAY_ADCClockConfig = {
    .clockSel       = DL_ADC12_CLOCK_SYSOSC,
    .divideRatio    = DL_ADC12_CLOCK_DIVIDE_1,
    .freqRange      = DL_ADC12_CLOCK_FREQ_RANGE_24_TO_32,
};
SYSCONFIG_WEAK void SYSCFG_DL_GRAY_ADC_init(void)
{
    DL_ADC12_setClockConfig(GRAY_ADC_INST, (DL_ADC12_ClockConfig *) &gGRAY_ADCClockConfig);
    DL_ADC12_configConversionMem(GRAY_ADC_INST, GRAY_ADC_ADCMEM_0,
        DL_ADC12_INPUT_CHAN_7, DL_ADC12_REFERENCE_VOLTAGE_VDDA, DL_ADC12_SAMPLE_TIMER_SOURCE_SCOMP0, DL_ADC12_AVERAGING_MODE_DISABLED,
        DL_ADC12_BURN_OUT_SOURCE_DISABLED, DL_ADC12_TRIGGER_MODE_AUTO_NEXT, DL_ADC12_WINDOWS_COMP_MODE_DISABLED);
    DL_ADC12_setSampleTime0(GRAY_ADC_INST,16);
    DL_ADC12_setSampleTime1(GRAY_ADC_INST,0);
    DL_ADC12_enableConversions(GRAY_ADC_INST);
}


static const DL_VREF_Config gVREFConfig = {
    .vrefEnable     = DL_VREF_ENABLE_ENABLE,
    .bufConfig      = DL_VREF_BUFCONFIG_OUTPUT_2_5V,
    .shModeEnable   = DL_VREF_SHMODE_DISABLE,
    .holdCycleCount = DL_VREF_HOLD_MIN,
    .shCycleCount   = DL_VREF_SH_MIN,
};

SYSCONFIG_WEAK void SYSCFG_DL_VREF_init(void) {
    DL_VREF_configReference(VREF,
        (DL_VREF_Config *) &gVREFConfig);
}


