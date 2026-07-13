#include "wheel.h"
#include "ti_msp_dl_config.h"
#include "../Tool/math_tool.h"
#include "../Status/status.h"

#define ENCODER_MIDPOINT 30000

/* ── 软件编码器 (motor0: PB18=A PB17=B) ── */
volatile int32_t sw_encoder_count = 0;
static volatile uint8_t sw_last_state = 0;
static volatile uint32_t sw_error_count = 0;
static int32_t sw_last_count = 0;

static const int8_t encoder_table[16] = {
     0,-1, 1, 0,
     1, 0, 0,-1,
    -1, 0, 0, 1,
     0, 1,-1, 0
};

void GROUP1_IRQHandler(void)
{
    DL_GPIO_IIDX iidx = DL_GPIO_getPendingInterrupt(GPIOB);
    if (iidx == MOTOR_0_Encoder_PIN_M0_Encoder_A_IIDX
        || iidx == MOTOR_0_Encoder_PIN_M0_Encoder_B_IIDX) {
        uint8_t A = DL_GPIO_readPins(MOTOR_0_Encoder_PORT,
            MOTOR_0_Encoder_PIN_M0_Encoder_A_PIN) ? 1 : 0;
        uint8_t B = DL_GPIO_readPins(MOTOR_0_Encoder_PORT,
            MOTOR_0_Encoder_PIN_M0_Encoder_B_PIN) ? 1 : 0;
        uint8_t current = (A << 1) | B;
        int8_t delta = encoder_table[(sw_last_state << 2) | current];
        sw_encoder_count += delta;
        if (delta == 0 && current != sw_last_state) {
            sw_error_count++;
        }
        sw_last_state = current;
    }
    DL_GPIO_clearInterruptStatus(GPIOB,
        DL_GPIO_PIN_18 | DL_GPIO_PIN_17);
}

static void init_sw_encoder(void)
{
    // syscfg 生成的 initDigitalInputFeatures 用了 WAKEUP_DISABLE，需手动开
    DL_GPIO_enableWakeUp(MOTOR_0_Encoder_PIN_M0_Encoder_A_IOMUX);
    DL_GPIO_enableWakeUp(MOTOR_0_Encoder_PIN_M0_Encoder_B_IOMUX);
    // PB17/PB18 引脚号 16-31，中断极性走 Upper 寄存器
    DL_GPIO_setUpperPinsPolarity(GPIOB,
        DL_GPIO_PIN_17_EDGE_RISE_FALL | DL_GPIO_PIN_18_EDGE_RISE_FALL);

    uint8_t A = DL_GPIO_readPins(MOTOR_0_Encoder_PORT,
        MOTOR_0_Encoder_PIN_M0_Encoder_A_PIN) ? 1 : 0;
    uint8_t B = DL_GPIO_readPins(MOTOR_0_Encoder_PORT,
        MOTOR_0_Encoder_PIN_M0_Encoder_B_PIN) ? 1 : 0;
    sw_last_state = (A << 1) | B;
    sw_encoder_count = 0;
    sw_last_count = 0;
    sw_error_count = 0;
}

/* ── 轮速读取 ── */

int16_t get_wheel_speed(WHEEL *wheel) {
  if (wheel->which == 1) {  // motor0 软件编码器
    int32_t cur = sw_encoder_count;
    int16_t speed = (int16_t)(cur - sw_last_count);
    sw_last_count = cur;
    return speed * wheel->dir;
  }
  // motor3 硬件 QEI TIMG8 — 中点复位法
  int16_t speed = (int16_t)(MOTOR_encoder_INST->COUNTERREGS.CTR - ENCODER_MIDPOINT);
  MOTOR_encoder_INST->COUNTERREGS.CTR = ENCODER_MIDPOINT;
  return speed * wheel->dir;
}

/*
 * @brief 设置方向
 * @param wheel 轮子结构体指针
 * @param trust 推力值
 * @return 无
 * @note TB6612
 */
static void set_wheel_dir(WHEEL *wheel, int16_t trust) {
  if (wheel->which == 1) {  // motor0: PA15(D1) PA16(D2)
    if (wheel->trust * wheel->dir > 0) {
      DL_GPIO_setPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_1_PIN);
      DL_GPIO_clearPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_2_PIN);
    } else {
      DL_GPIO_clearPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_1_PIN);
      DL_GPIO_setPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_2_PIN);
    }
  } else {  // motor3: PA25(D1) PB25(D2)
    if (wheel->trust * wheel->dir > 0) {
      DL_GPIO_setPins(MOTOR_3_dir_PIN_M3_dir_1_PORT, MOTOR_3_dir_PIN_M3_dir_1_PIN);
      DL_GPIO_clearPins(MOTOR_3_dir_PIN_M3_dir_2_PORT, MOTOR_3_dir_PIN_M3_dir_2_PIN);
    } else {
      DL_GPIO_clearPins(MOTOR_3_dir_PIN_M3_dir_1_PORT, MOTOR_3_dir_PIN_M3_dir_1_PIN);
      DL_GPIO_setPins(MOTOR_3_dir_PIN_M3_dir_2_PORT, MOTOR_3_dir_PIN_M3_dir_2_PIN);
    }
  }
}

/*
 * @brief 轮子驱动函数
 * @param wheel 轮子结构体指针
 * @return 无
 * @note 通过PID计算得到推力，并设置电机方向和PWM占空比
 */
void driver_wheel(WHEEL *wheel) {
  if (status.task.stop_cmd) {
    wheel->trust = 0;
    if (wheel->which == 1) {
      DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_2_INDEX);
    } else {
      DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_1_INDEX);
    }
    return;
  }

  float pid_out = compute_pid(&wheel->wheel_pid, wheel->tar_speed - wheel->cur_speed);
  wheel->trust = (int16_t)pid_out;
  wheel->trust = CONFINE(wheel->trust, -TRUST_CONFINE, TRUST_CONFINE);

  if (wheel->tar_speed == 0 && ABS(wheel->cur_speed) < 2) {
    wheel->trust = 0;
  }

  set_wheel_dir(wheel, wheel->trust);
  // 输出PWM: motor0 TIMA0 ch2 PB12 / motor3 TIMA0 ch1 PB9
  if (wheel->which == 1) {
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, ABS(wheel->trust), DL_TIMER_CC_2_INDEX);
  } else {
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, ABS(wheel->trust), DL_TIMER_CC_1_INDEX);
  }

  return;
}

/*
 * @brief 初始化轮子
 * @param wheel 轮子结构体指针
 * @param which 轮子编号
 * @param dir 方向
 * @return 无
 */
void init_wheel(WHEEL *wheel, uint8_t which, int8_t dir) {
  wheel->which = which;
  wheel->trust = 0;
  wheel->cur_speed = 0;
  wheel->tar_speed = 0;
  wheel->dir = dir;
  wheel->wheel_pid = init_pid(8, 0, 0, 8, 100, 0.50f);

  if (wheel->which == 1) {
    init_sw_encoder();
  } else {
    MOTOR_encoder_INST->COUNTERREGS.CTR = ENCODER_MIDPOINT;
  }

  return;
}
