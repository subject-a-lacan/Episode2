#include "Defect.h"
#include "status.h"
#include "../Tool/math_tool.h"
#include "../../uart.h"

extern uint8_t cross_cnt;
extern uint8_t left_cnt;
extern uint8_t cross_delay;
extern Road road_buf;

void init_task(TASK *task) {
  task->task_id = TASK_BASIC_1;
  task->start_pose = START_AB;
  task->race_phase = 0;

  task->cross_cnt = 0;
  task->cnt_seen = 0;

  task->armed = 0;
  task->task_running = 0;

  task->task_select_request = 0;
  task->requested_task_id = 0;
  task->pose_switch_request = 0;

  task->start_request = 0;
  task->stop_request = 0;
  task->stop_cmd = 1;

  task->phase_start_time = 0;
  task->phase_mileage = 0;
}

void task_start(STATUS *status) {
  status->task.start_request = 0;
  status->task.stop_request = 0;
  status->task.stop_cmd = 0;

  status->task.cross_cnt = 0;
  status->task.cnt_seen = 0;
  cross_cnt = 0;
  left_cnt = 0;
  cross_delay = 0;

  road_buf = Straight;
  status->sensor.gw_analogue.cross.integral = 0;
  status->sensor.gw_analogue.cross.data_buf = 0;
  status->sensor.gw_analogue.cross.maybe = 0;
  status->sensor.gw_analogue.cross.cross = Straight;
  status->sensor.gw_analogue.cross.cross_cnt = 0;

  status->task.phase_mileage = 0;

  status->motor.wheel[0].trust = 0;
  status->motor.wheel[3].trust = 0;

  status->state.initial_angle = status->sensor.gy901.yaw;

  status->motor.wheel[0].tar_speed = 0;
  status->motor.wheel[3].tar_speed = 0;

  status->task.phase_start_time = status->state.time;
}

void task_finish(STATUS *status) {
  status->task.task_running = 0;
  status->task.armed = 0;
  status->task.start_request = 0;
  status->task.stop_request = 0;
  status->task.stop_cmd = 1;
  status->task.task_select_request = 0;
  status->task.pose_switch_request = 0;
  status->state.motion = STOP;
  status->state.base_speed = 0;
  status->motor.wheel[0].tar_speed = 0;
  status->motor.wheel[3].tar_speed = 0;
  status->device.buzzer.on = 1;
  status->device.buzzer.off_time = status->state.time + 400;
}

void task_stop(STATUS *status) {
  status->task.task_running = 0;
  status->task.armed = 0;
  status->task.start_request = 0;
  status->task.stop_request = 0;
  status->task.stop_cmd = 1;
  status->state.motion = STOP;
  status->state.base_speed = 0;
  status->motor.wheel[0].tar_speed = 0;
  status->motor.wheel[3].tar_speed = 0;
}

void task_select(STATUS *status, uint8_t id) {
  if (id < TASK_BASIC_1 || id > TASK_ADV_4) {
    return;
  }
  status->task.task_id = id;
  if (id == TASK_BASIC_1 || id == TASK_ADV_2 || id == TASK_BASIC_3 || id == TASK_ADV_4) {
    status->task.start_pose = START_AB;
  }
  update_task_led(status);
}

static void driver_task1(STATUS *status) {
  status->task.task_running = 1;
  status->state.motion = FIND_LINE;
  status->state.base_speed = 13;
}

static void driver_task2(STATUS *status) {
  static uint8_t tick = 0;
  status->task.task_running = 1;

  tick++;
  if (tick >= 25) {  // 25 × 8ms = 200ms
    tick = 0;
    float ch[8];
    for (uint8_t i = 0; i < 8; i++) {
      ch[i] = (status->sensor.gw_analogue.digital_8bit & (1 << i)) ? 1.0f : 0.0f;
    }
    // PCB 串口编号改为实际接线对应
    UART_send_justfloat(8, 1,
        (double)ch[0], (double)ch[1], (double)ch[2], (double)ch[3],
        (double)ch[4], (double)ch[5], (double)ch[6], (double)ch[7]);
  }
}

static void driver_task3(STATUS *status) {
  static uint8_t tick = 0;
  status->task.task_running = 1;

  tick++;
  if (tick >= 25) {  // 25 × 8ms = 200ms
    tick = 0;
    float ch[8];
    for (uint8_t i = 0; i < 8; i++) {
      ch[i] = (float)status->sensor.gw_analogue.channel[i];
    }
    UART_send_justfloat(8, 1,
        (double)ch[0], (double)ch[1], (double)ch[2], (double)ch[3],
        (double)ch[4], (double)ch[5], (double)ch[6], (double)ch[7]);
  }
}

static void driver_task4(STATUS *status) {
  status->task.task_running = 1;
  status->state.motion = STRAIGHT;
  status->state.base_speed = 13;
}

static void driver_task5(STATUS *status) {
  status->task.task_running = 1;
}

static void driver_task6(STATUS *status) {
  status->task.task_running = 1;
}

static void driver_task7(STATUS *status) {
  status->task.task_running = 1;
}

void update_task_led(STATUS *status) {
  // 二进制编码: 板载LED=bit2  LED1=bit1  LED2=bit0
  status->device.led_on_board.on = (status->task.task_id & 0x04) ? 1 : 0;
  status->device.led1.on         = (status->task.task_id & 0x02) ? 1 : 0;
  status->device.led2.on         = (status->task.task_id & 0x01) ? 1 : 0;
}

void update_task(STATUS *status) {
  if (status->task.stop_request) {
    task_stop(status);
    return;
  }

  if (!status->task.task_running && !status->task.armed) {
    if (status->task.task_select_request) {
      task_select(status, status->task.requested_task_id);
      status->task.task_select_request = 0;
    }
  }

  if (status->task.start_request) {
    if (!status->task.task_running && !status->task.armed) {//只有空闲阶段才允许通过启动请求
      status->task.armed = 1;
      task_start(status);
    }
    status->task.start_request = 0;
  }

  if (!status->task.armed) {
    return;
  }

  int32_t wheel0_pulse = status->motor.wheel[0].cur_speed;
  int32_t wheel1_pulse = status->motor.wheel[3].cur_speed;
  if (wheel0_pulse < 0) wheel0_pulse = -wheel0_pulse;
  if (wheel1_pulse < 0) wheel1_pulse = -wheel1_pulse;
  status->task.phase_mileage += ((float)wheel0_pulse + (float)wheel1_pulse) / 2.0f;

  switch (status->task.task_id) {
    case TASK_BASIC_1:
      driver_task1(status);
      break;
    case TASK_BASIC_2:
      driver_task2(status);
      break;
    case TASK_ADV_1:
      driver_task3(status);
      break;
    case TASK_ADV_2:
      driver_task4(status);
      break;
    case TASK_BASIC_3:
      driver_task5(status);
      break;
    case TASK_ADV_3:
      driver_task6(status);
      break;
    case TASK_ADV_4:
      driver_task7(status);
      break;
  }
}

