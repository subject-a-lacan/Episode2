#include "wheel.h"
#include "ti_msp_dl_config.h"
#include "../Tool/math_tool.h"
#include "../Status/status.h"

static float wheel_ff_offset[4] = {200.68f, 107.12f, 200.68f, 107.12f};
static float wheel_ff_k[4] = {47.24f, 46.27f, 47.24f, 46.27f};
static float wheel_ff_min[4] = {250.0f, 260.0f, 250.0f, 260.0f};

static uint16_t prev_encoder_cnt = 0;  // 仅 motor3 使用

static uint8_t wheel_ff_index(uint8_t which) {
  if (which < 1 || which > 4) return 0;
  return which - 1;
}

void set_wheel_ff_param(float offset, float k, float min_pwm) {
  for (uint8_t i = 0; i < 4; i++) {
    wheel_ff_offset[i] = offset;
    wheel_ff_k[i] = k;
    wheel_ff_min[i] = min_pwm;
  }
}

void set_wheel_ff_param_by_which(uint8_t which, float offset, float k, float min_pwm) {
  uint8_t index = wheel_ff_index(which);
  wheel_ff_offset[index] = offset;
  wheel_ff_k[index] = k;
  wheel_ff_min[index] = min_pwm;
}

void set_wheel_ff_offset_by_which(uint8_t which, float offset) {
  wheel_ff_offset[wheel_ff_index(which)] = offset;
}

void set_wheel_ff_k_by_which(uint8_t which, float k) {
  wheel_ff_k[wheel_ff_index(which)] = k;
}

void set_wheel_ff_min_by_which(uint8_t which, float min_pwm) {
  wheel_ff_min[wheel_ff_index(which)] = min_pwm;
}

int16_t get_wheel_speed(WHEEL *wheel) {
  if (wheel->which == 4) {  // motor3 硬件 QEI TIMG8
    uint16_t cur = DL_TimerG_getCaptureCompareCount(MOTOR_encoder_INST,
        DL_TIMER_CC_0_INDEX);
    int16_t delta = (int16_t)(cur - prev_encoder_cnt);
    prev_encoder_cnt = cur;
    return delta * wheel->dir;
  }
  // motor0 无硬件编码器
  return 0;
}

/*
 * @brief 设置方向
 * @param wheel 轮子结构体指针
 * @param trust 推力值
 * @return 无
 * @note TB6612
 */
void set_wheel_dir(WHEEL *wheel, int16_t trust) {
  if (wheel->which == 1) {  // motor0: PA15(D1) PA16(D2)
    if (wheel->trust * wheel->dir > 0) {
      DL_GPIO_setPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_1_PIN);
      DL_GPIO_clearPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_2_PIN);
    } else {
      DL_GPIO_clearPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_1_PIN);
      DL_GPIO_setPins(MOTOR_0_dir_PORT, MOTOR_0_dir_PIN_M0_dir_2_PIN);
    }
  } else if (wheel->which == 4) {  // motor3: PA25(D1) PB25(D2)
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
    } else if (wheel->which == 4) {
      DL_TimerA_setCaptureCompareValue(MOTOR_INST, 0, DL_TIMER_CC_1_INDEX);
    }
    return;
  }

  // Feedforward
  uint8_t ff_index = wheel_ff_index(wheel->which);
  float ff_abs = wheel_ff_offset[ff_index] + wheel_ff_k[ff_index] * ABS(wheel->tar_speed);
  if (ff_abs < wheel_ff_min[ff_index]) ff_abs = wheel_ff_min[ff_index];
  float ff;
  if (wheel->tar_speed > 0)      ff = ff_abs;
  else if (wheel->tar_speed < 0) ff = -ff_abs;
  else                           ff = 0;

  float pid_out = compute_pid(&wheel->wheel_pid, wheel->tar_speed - wheel->cur_speed);
  wheel->trust = (int16_t)(ff + pid_out);
  wheel->trust = CONFINE(wheel->trust, -TRUST_CONFINE, TRUST_CONFINE);

  if (wheel->tar_speed == 0 && ABS(wheel->cur_speed) < 2) {
    wheel->trust = 0;
  }

  if (ABS(wheel->cur_speed) < 4 && status.state.motion != KEEP_ANGLE) {
    wheel->trust = CONFINE(wheel->trust, -1500, 1500);
  }

  set_wheel_dir(wheel, wheel->trust);
  // 输出PWM
  if (wheel->which == 1) {
    DL_TimerA_setCaptureCompareValue(MOTOR_INST, ABS(wheel->trust), DL_TIMER_CC_2_INDEX);
  } else if (wheel->which == 4) {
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

  if (wheel->which == 4) {
    prev_encoder_cnt = DL_TimerG_getCaptureCompareCount(MOTOR_encoder_INST,
        DL_TIMER_CC_0_INDEX);
  }

  return;
}
