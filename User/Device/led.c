#include "led.h"
#include "ti_msp_dl_config.h"

void driver_LED(LED *led) {
  if (led->which == 1) {
    if (1 ^ ((bool)(led->on) ^ (bool)(led->High_level_is_on))) {
      DL_GPIO_setPins(LED_board_PORT, LED_board_LED0_PIN);
    } else {
      DL_GPIO_clearPins(LED_board_PORT, LED_board_LED0_PIN);
    }
  }//异或：恰有一个为真时为真 反之为假 符号为 ^
  if (led->which == 2) {
    if (1 ^ ((bool)(led->on) ^ (bool)(led->High_level_is_on))) {
      DL_GPIO_setPins(LED_1_PORT, LED_1_PIN_0_PIN);
    } else {
      DL_GPIO_clearPins(LED_1_PORT, LED_1_PIN_0_PIN);
    }
  }
  if (led->which == 3) {
    if (1 ^ ((bool)(led->on) ^ (bool)(led->High_level_is_on))) {
      DL_GPIO_setPins(LED_2_PORT, LED_2_PIN_1_PIN);
    } else {
      DL_GPIO_clearPins(LED_2_PORT, LED_2_PIN_1_PIN);
    }
  }

  return;
}
/*
 * @brief 初始化LED 写入结构体元素
 * @param led LED结构体指针
 * @param which LED编号
 * @param High_level_is_on 高电平是否点亮LED
 * @return 无
 */
void init_LED(LED *led, uint8_t which, uint8_t High_level_is_on) {
  led->High_level_is_on = High_level_is_on;
  led->on = 0;
  led->which = which;
  return;
}
