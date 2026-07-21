// @551
#include "gw_anagloge.h"
#include "ti_msp_dl_config.h"
#include "../Tool/math_tool.h"
#include "../Status/status.h"

float distance[8] = {-30, -20, -15, -10, 10, 15, 20, 30};

uint8_t cross_cnt = 0;
uint8_t left_cnt = 0;

/*
 * 初始化路口判定缓存。
 * 将 integral / data_buf / maybe / cross / cross_cnt 置为安全初值，
 * integral_times 设为 4，表示需要连续 4 帧确认一次路口。
 */
void init_road_determine(Cross *cross) {
  cross->integral = 0;
  cross->data_buf = 0;
  cross->maybe = 0;
  cross->cross = Straight;
  cross->cross_cnt = 0;
  cross->integral_times = 4;

  return;
}

/*
 * 清零路口调试计数器。
 * 这些计数器只用于调试打印，不替代 TASK 层的有效路口计数。
 */
void init_road_cnt(Cross *cross) {
  cross->CrossRoad_cnt = 0;
  cross->LeftRoad_cnt = 0;
  cross->RightRoad_cnt = 0;
  cross->Straight_cnt = 0;
  cross->TBRoad_cnt = 0;
  cross->TLRoad_cnt = 0;
  cross->TRRoad_cnt = 0;
  cross->UnknowRoad_cnt = 0;
  return;
}

/*
 * 灰度传感器上电初始化。
 * 1. 初始化路口缓存和调试计数器
 * 2. 清零通道与校准缓存
 * 3. 写入默认高低阈值
 * 4. 根据默认阈值计算校准公式参数
 * 5. 清零 sta / digital_8bit / diff
 * 6. 选中初始 ADC 通道 0
 */
void init_gw_analogue(GW_ANALOGUE *gw_analogue) {
  init_road_determine(&gw_analogue->cross);
  init_road_cnt(&gw_analogue->cross);

  for (int i = 0; i < 8; i++) {
    gw_analogue->channel[i] = 0;
  }
  for (int i = 0; i < 8; i++) {
    gw_analogue->correction_data_w[i] = 0;
    gw_analogue->correction_data_b[i] = 0;
  }

  gw_analogue->digital_high_threshold[0] = 736;
  gw_analogue->digital_high_threshold[1] = 736;
  gw_analogue->digital_high_threshold[2] = 752;
  gw_analogue->digital_high_threshold[3] = 752;
  gw_analogue->digital_high_threshold[4] = 752;
  gw_analogue->digital_high_threshold[5] = 752;
  gw_analogue->digital_high_threshold[6] = 736;
  gw_analogue->digital_high_threshold[7] = 736;

  gw_analogue->digital_low_threshold[0] = 384;
  gw_analogue->digital_low_threshold[1] = 384;
  gw_analogue->digital_low_threshold[2] = 384;
  gw_analogue->digital_low_threshold[3] = 400;
  gw_analogue->digital_low_threshold[4] = 400;
  gw_analogue->digital_low_threshold[5] = 400;
  gw_analogue->digital_low_threshold[6] = 400;
  gw_analogue->digital_low_threshold[7] = 384;

  for (int i = 0; i < 8; i++) {
    gw_analogue->correction_data_w[i] = 2 * gw_analogue->digital_high_threshold[i] - gw_analogue->digital_low_threshold[i];
    gw_analogue->correction_data_b[i] = 2 * gw_analogue->digital_low_threshold[i] - gw_analogue->digital_high_threshold[i];
  }

  gw_analogue->sta = 0;
  gw_analogue->digital_8bit = 0;
  gw_analogue->diff = 0.0f;

  select_channel(0);
}

/*
 * 通过 AD0/AD1/AD2 三根 GPIO 选择 8 选 1 模拟开关通道。
 */
void select_channel(uint8_t channel) {
  if (channel & 0x01) {
    DL_GPIO_setPins(AD0_PORT, AD0_PIN_AD0_PIN);
  } else {
    DL_GPIO_clearPins(AD0_PORT, AD0_PIN_AD0_PIN);
  }
  if (channel & 0x02) {
    DL_GPIO_setPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD1_PIN);
  } else {
    DL_GPIO_clearPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD1_PIN);
  }
  if (channel & 0x04) {
    DL_GPIO_setPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD2_PIN);
  } else {
    DL_GPIO_clearPins(AD1_and_AD2_PORT, AD1_and_AD2_PIN_AD2_PIN);
  }
}

/*
 * 遍历 8 个通道，逐个选通并读取 ADC 原始值。
 */
void get_gw_raw_data(GW_ANALOGUE *gw_analogue) {
  for (int i = 0; i < 8; i++) {
    select_channel(i);
    delay_cycles(300);
    DL_ADC12_clearInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
    DL_ADC12_enableConversions(GRAY_ADC_INST);
    DL_ADC12_startConversion(GRAY_ADC_INST);
    while (!DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
    gw_analogue->channel[i] = DL_ADC12_getMemResult(GRAY_ADC_INST, GRAY_ADC_ADCMEM_0);
    DL_ADC12_clearInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
    DL_ADC12_disableConversions(GRAY_ADC_INST);
  }
}

/*
 * 灰度校准。
 * sta = 0 时采集白底阈值；sta = 1 时采集黑线阈值。
 * 两次校准完成后，重新计算每路高低阈值。
 */
void correct_gw_analogue(GW_ANALOGUE *gw_analogue) {
  if (gw_analogue->sta == 0) {
    for (int i = 0; i < 8; i++) {
      select_channel(i);
      delay_cycles(300);
      DL_ADC12_clearInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
      DL_ADC12_enableConversions(GRAY_ADC_INST);
      DL_ADC12_startConversion(GRAY_ADC_INST);
      while (!DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
      gw_analogue->correction_data_w[i] = DL_ADC12_getMemResult(GRAY_ADC_INST, GRAY_ADC_ADCMEM_0);
      DL_ADC12_clearInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
      DL_ADC12_disableConversions(GRAY_ADC_INST);
    }
    status.device.buzzer.on = 1;
    status.device.buzzer.off_time = status.state.time + 1500;
    status.device.led_on_board.on = 0;
    status.device.led1.on = 0;
    status.device.led2.on = 1;
    gw_analogue->sta = 1;
    return;
  }

  if (gw_analogue->sta == 1) {
    for (int i = 0; i < 8; i++) {
      select_channel(i);
      delay_cycles(300);
      DL_ADC12_clearInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
      DL_ADC12_enableConversions(GRAY_ADC_INST);
      DL_ADC12_startConversion(GRAY_ADC_INST);
      while (!DL_ADC12_getRawInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED)) {}
      gw_analogue->correction_data_b[i] = DL_ADC12_getMemResult(GRAY_ADC_INST, GRAY_ADC_ADCMEM_0);
      DL_ADC12_clearInterruptStatus(GRAY_ADC_INST, DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED);
      DL_ADC12_disableConversions(GRAY_ADC_INST);
    }
    status.device.buzzer.on = 1;
    status.device.buzzer.off_time = status.state.time + 1500;
    status.device.led_on_board.on = 0;
    status.device.led1.on = 1;
    status.device.led2.on = 0;
    gw_analogue->sta = 0;

    for (int i = 0; i < 8; i++) {
      gw_analogue->digital_low_threshold[i] = gw_analogue->correction_data_b[i] + (gw_analogue->correction_data_w[i] - gw_analogue->correction_data_b[i]) / 3;
      gw_analogue->digital_high_threshold[i] = gw_analogue->correction_data_b[i] + (gw_analogue->correction_data_w[i] - gw_analogue->correction_data_b[i]) * 2 / 3;
      gw_analogue->correction_data_w[i] = 2 * gw_analogue->digital_high_threshold[i] - gw_analogue->digital_low_threshold[i];
      gw_analogue->correction_data_b[i] = 2 * gw_analogue->digital_low_threshold[i] - gw_analogue->digital_high_threshold[i];
    }
  }
}

/*
 * 根据原始 ADC 值做迟滞二值化。
 * 高于高阈值判为“没看到线”，低于低阈值判为“看到黑线”，
 * 介于两者之间则保持上一次状态。
 */
void get_gw_analoge_digital_data(GW_ANALOGUE *gw_analogue) {
  for (int i = 0; i < 8; i++) {
    if (gw_analogue->channel[i] > gw_analogue->digital_high_threshold[i]) {
      gw_analogue->digital_8bit &= ~(1 << i);
    } else if (gw_analogue->channel[i] < gw_analogue->digital_low_threshold[i]) {
      gw_analogue->digital_8bit |= (1 << i);
    }
  }
}

/*
 * 将单个通道的 ADC 值线性映射到 0-100。
 */
float normalize_gray_data(uint16_t max, uint16_t min, uint16_t now) {
  return (((float)(now - min) / (float)(max - min)) * 100);
}

/*
 * 将中间 4 路传感器的归一化值转成权重。
 */
void normalize_gray_weight(float *raw_data) {
  float total = 0;
  for (int i = 0; i < 8; i++) {
    total += raw_data[i];
  }
  if (total == 0) {
    return;
  }
  for (int i = 0; i < 8; i++) {
    raw_data[i] = (raw_data[i] / total);
  }

  return;
}

/*
 * 计算巡线偏差 diff。
 */
void get_gw_analogue_analogue_diff(GW_ANALOGUE *gw_analogue) {
  float buff[8] = {0};
  float diff = 0;
  for (int i = 0; i < 8; i++) {
    if (gw_analogue->channel[i] < gw_analogue->digital_high_threshold[i])
      buff[i] = 100 - normalize_gray_data(gw_analogue->correction_data_w[i], gw_analogue->correction_data_b[i], gw_analogue->channel[i]);
  }
  normalize_gray_weight(buff);
  for (int i = 0; i < 8; i++) {
    diff += buff[i] * distance[i];
  }

  gw_analogue->diff = diff;
}

/*
 * 将路口观测结果写入统计计数器。
 */
enum Road road_new_from_bit(bool L, bool F, bool R) {
  uint8_t left = L ? 0b100 : 0;
  uint8_t font = F ? 0b010 : 0;
  uint8_t right = R ? 0b001 : 0;

  return left | font | right;
}

/*
 * 根据累计帧和当前帧判断路口类型。
 */
Road road_decision(Cross *cross) {
  bool left = (cross->integral >> 6) == 0x03;
  bool right = (cross->integral & 0x03) == 0x03;
  bool font = cross->data_buf & 0x3C;
  Road road = road_new_from_bit(left, font, right);
  return road;
}

/*
 * 记录一次路口观测结果。
 */
void serve_road(Cross *cross, Road road) {
  switch (road) {
    case CrossRoad:
      cross->CrossRoad_cnt++;
      break;
    case TBRoad:
      cross->TBRoad_cnt++;
      break;
    case TLRoad:
      cross->TLRoad_cnt++;
      break;
    case TRRoad:
      cross->TRRoad_cnt++;
      break;
    case LeftRoad:
      cross->LeftRoad_cnt++;
      break;
    case RightRoad:
      cross->RightRoad_cnt++;
      break;
    case Straight:
      cross->Straight_cnt++;
      break;
    case UnknowRoad:
      cross->UnknowRoad_cnt++;
      break;
  }

  cross->cross = road;

  if (road != Straight && road != UnknowRoad) {
    cross->cross_cnt++;
    cross_cnt++;
  }
}

/*
 * 路口状态机，每帧调用一次。
 */
void get_road_type(Cross *cross, uint8_t road_data) {
  cross->data_buf = road_data;
  if (cross->cross == Straight) {
    if ((cross->data_buf & 0x81)) {
      if (cross->maybe == 0) {
        cross->maybe = cross->integral_times;
        cross->integral = cross->integral | cross->data_buf;
      }
    }

    if (cross->maybe > 1) {
      cross->integral = cross->integral | cross->data_buf;
      cross->maybe--;
    } else if (cross->maybe == 1) {
      switch (road_decision(cross)) {
        case UnknowRoad:
          serve_road(cross, UnknowRoad);
          break;
        case CrossRoad:
          serve_road(cross, CrossRoad);
          break;
        case TBRoad:
          serve_road(cross, TBRoad);
          break;
        case TLRoad:
          serve_road(cross, TLRoad);
          break;
        case TRRoad:
          serve_road(cross, TRRoad);
          break;
        case LeftRoad:
          serve_road(cross, LeftRoad);
          break;
        case RightRoad:
          serve_road(cross, RightRoad);
          break;
        case Straight:
          serve_road(cross, Straight);
          break;
      }
      cross->maybe = 0;
      cross->integral = 0;
    }
  } else if (((road_data & 0x81) == 0) && ((road_data & 0x3C) != 0)) {
    serve_road(cross, Straight);
  }
}

/*
 * 灰度总驱动入口，每个控制周期调用一次。
 */
void driver_gw_analogue(GW_ANALOGUE *gw_analogue) {
  get_gw_raw_data(gw_analogue);
  get_gw_analoge_digital_data(gw_analogue);
  get_gw_analogue_analogue_diff(gw_analogue);
  get_road_type(&gw_analogue->cross, gw_analogue->digital_8bit);
}