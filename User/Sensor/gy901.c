#include "gy901.h"

volatile uint8_t gyro_dma_ready = 0;
volatile uint8_t gyro_dma_busy = 0;

void init_gyr(GYR *gyr) {
  gyr->device_addr = 0xA1;
  gyr->data_start_addr = 0x34;
  gyr->gy901_keep_angle_pid = init_pid(0, 0, 0, 1, 0, 0);
}

int32_t get_gyr_raw_data_dma(void *i2c, GYR *gyr) {
  (void)i2c;
  (void)gyr;
  return 0;
}

float get_gyr_value(GYR *gyr, enum gyroscope key) {
  (void)gyr;
  (void)key;
  return 0;
}
