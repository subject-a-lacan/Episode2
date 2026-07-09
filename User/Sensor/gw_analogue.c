// @551
#include "gw_anagloge.h"

void init_gw_analogue(GW_ANALOGUE *gw_analogue) {
  for (int i = 0; i < 8; i++) {
    gw_analogue->channel[i] = i;
    gw_analogue->correction_data_w[i] = 255;
    gw_analogue->correction_data_b[i] = 0;
    gw_analogue->digital_high_threshold[i] = 200;
    gw_analogue->digital_low_threshold[i] = 50;
  }
  gw_analogue->sta = 0;
  gw_analogue->digital_8bit = 0;
  gw_analogue->diff = 0;
  init_road_determine(&gw_analogue->cross);
}

void get_gw_raw_data(GW_ANALOGUE *gw_analogue) {
  (void)gw_analogue;
}

void correct_gw_analogue(GW_ANALOGUE *gw_analogue) {
  (void)gw_analogue;
}

void select_channel(uint8_t channel) {
  (void)channel;
}

void get_gw_analoge_digital_data(GW_ANALOGUE *gw_analogue) {
  (void)gw_analogue;
}

void gw_analogue_gray_show(GW_ANALOGUE *gw_analogue) {
  (void)gw_analogue;
}

void get_gw_analogue_analogue_diff(GW_ANALOGUE *gw_analogue) {
  (void)gw_analogue;
}

void init_road_determine(Cross *cross) {
  cross->data_buf = 0;
  cross->integral = 0;
  cross->maybe = 0;
  cross->cross_cnt = 0;
  cross->cross = Straight;
  cross->integral_times = 6;
  init_road_cnt(cross);
}

void init_road_cnt(Cross *cross) {
  cross->CrossRoad_cnt = 0;
  cross->TBRoad_cnt = 0;
  cross->TLRoad_cnt = 0;
  cross->TRRoad_cnt = 0;
  cross->LeftRoad_cnt = 0;
  cross->RightRoad_cnt = 0;
  cross->Straight_cnt = 0;
  cross->UnknowRoad_cnt = 0;
}

void get_road_type(Cross *cross, uint8_t road_data) {
  (void)cross;
  (void)road_data;
}

void driver_gw_analogue(GW_ANALOGUE *gw_analogue) {
  (void)gw_analogue;
}
