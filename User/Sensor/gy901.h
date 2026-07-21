#ifndef __GY901_H__
#define __GY901_H__

#include <stdint.h>
#include "../Tool/pid.h"

typedef struct GYR {
  uint8_t data_buf[24];
  uint8_t device_addr;
  uint8_t data_start_addr;
  PID gy901_keep_angle_pid;
  float yaw;    // Z轴角度, -180~180
  float gyro_z; // Z轴角速度, °/s
} GYR;

void update_gyr(GYR *gyr);

enum gyroscope {
  gyr_a_x = 0x34,
  gyr_a_y = 0x35,
  gyr_a_z = 0x36,
  gyr_w_x = 0x37,
  gyr_w_y = 0x38,
  gyr_w_z = 0x39,
  gyr_x_roll = 0x3D,
  gyr_y_pitch = 0x3E,
  gyr_z_yaw = 0x3F,
};

void init_gyr(GYR *gyr);
int32_t get_gyr_raw_data_dma(void *i2c, GYR *gyr);
float get_gyr_value(GYR *gyr, enum gyroscope key);

void sendCaliYawCommand(void);
void performCaliBias(void);
float GyroZ(void);
float Yaw(void);

#endif  // __GY901_H__
