#include "uart.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include "User/Status/status.h"
#include "lora.h"

void UART_send_char(UART_Regs *uart, const uint8_t chr)
{
    DL_UART_transmitDataBlocking(uart, chr);
}

void UART_send_string(UART_Regs *uart, const char *str)
{
    while (*str) {
        UART_send_char(uart, (uint8_t) *str);
        str++;
    }
}

void UART_send_bytes(UART_Regs *uart, const uint8_t *data, uint16_t size)
{
    for (uint16_t i = 0; i < size; i++) {
        DL_UART_transmitDataBlocking(uart, data[i]);
    }
}

/* ── 串口调参命令解析器（严格按 STM32 原版状态机）── */

typedef struct {
  uint8_t byte;
  uint8_t cmd;
  uint8_t state;
  uint8_t index;
  char buf[20];
} UART_PID_RX;

static UART_PID_RX uart_pid_rx = {0};

static void reset_uart_pid_rx(UART_PID_RX *rx) {
  rx->cmd = 0;
  rx->state = 0;
  rx->index = 0;
}

void UART_PID_Tune(uint8_t cmd, float val, uint8_t has_val);

static void parse_uart_pid_byte(UART_PID_RX *rx) {
  // 任意状态收到 \r \n 都复位
  if (rx->byte == '\r' || rx->byte == '\n') {
    if (rx->state == 2) {
      rx->buf[rx->index] = '\0';
      UART_PID_Tune(rx->cmd, rx->index > 0 ? atof(rx->buf) : 0.0f, rx->index > 0);
    }
    rx->state = 0;
    return;
  }

  switch (rx->state) {
    case 0:
      if (rx->byte == 'C') {
        rx->state = 1;
      }
      break;

    case 1:
      if (rx->byte != 'a' && rx->byte != 'b' && rx->byte != 'c' && rx->byte != 'e'
          && rx->byte != 'h' && rx->byte != 'm' && rx->byte != 'n' && rx->byte != 'o'
          && rx->byte != 'p' && rx->byte != 'q' && rx->byte != 's' && rx->byte != 't'
          && rx->byte != 'u' && rx->byte != 'w') {
        rx->state = 0;
        break;
      }
      rx->cmd = rx->byte;
      rx->index = 0;
      rx->state = 2;
      break;

    case 2:
      if (rx->byte == 'C') {
        rx->state = 1;
        rx->index = 0;
      } else if (rx->index < sizeof(rx->buf) - 1) {
        rx->buf[rx->index++] = rx->byte;
      } else {
        rx->state = 0;  // buf 溢出，丢弃
      }
      break;

    default:
      rx->state = 0;
      break;
  }
}

void VOFA_UART_1_TI3_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(VOFA_UART_1_TI3_INST))
    {
    case DL_UART_IIDX_RX:
        if (esp8266_ready) {
            uart_pid_rx.byte = DL_UART_receiveData(VOFA_UART_1_TI3_INST);
            parse_uart_pid_byte(&uart_pid_rx);
        }
        break;
    default:
        reset_uart_pid_rx(&uart_pid_rx);  // 错误中断→重置解析器（等同 STM32 ErrorCallback）
        break;
    }
}

void UART_4_TI_0_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(UART_4_TI_0_INST))
    {
    case DL_UART_IIDX_RX:
        if (esp8266_ready) {
            uart_pid_rx.byte = DL_UART_receiveData(UART_4_TI_0_INST);
            parse_uart_pid_byte(&uart_pid_rx);
        }
        break;
    default:
        reset_uart_pid_rx(&uart_pid_rx);
        break;
    }
}

/* ── 调参命令实现 ── */

void UART_PID_Tune(uint8_t cmd, float val, uint8_t has_val)
{
  // 无值命令：启动/停止任务
  if (!has_val) {
    if (cmd == 's') { status.task.start_request = 1; return; }
    if (cmd == 'p') { status.task.stop_request  = 1; return; }
    return;
  }

  // PID 写入确认：蜂鸣器短响
  status.device.buzzer.on = 1;
  status.device.buzzer.off_time = status.state.time + 200;

  // 有值命令：PID 调参
  switch (cmd) {
    case 'a': status.state.status_pid.follow_line_pid.kp = val; return;
    case 'c': status.state.status_pid.follow_line_pid.ki = val; return;
    case 'e': status.state.status_pid.follow_line_pid.kd = val; return;
    case 'm': status.motor.wheel[0].wheel_pid.kp = val;       return;
    case 'o': status.motor.wheel[0].wheel_pid.ki = val;       return;
    case 'q': status.motor.wheel[0].wheel_pid.kd = val;       return;
    case 's': status.motor.wheel[3].wheel_pid.kp = val;       return;
    case 'u': status.motor.wheel[3].wheel_pid.ki = val;       return;
    case 'w': status.motor.wheel[3].wheel_pid.kd = val;       return;
    case 'b': status.motor.wheel[0].wheel_pid.integral_max = val; return;
    case 'n': status.motor.wheel[3].wheel_pid.integral_max = val; return;
    case 'h': status.state.base_speed = (int16_t)val; return;
    case 't': task_select(&status, (uint8_t)val); return;
    default: return;
  }
}

/* ── printf 重定向到 VOFA (UART3) ── */

/* 覆盖 newlib/tirtc 底层的 fputc —— 逐字符输出 */
int fputc(int ch, FILE *f)
{
    DL_UART_transmitDataBlocking(VOFA_UART_1_TI3_INST, (uint8_t)ch);
    return ch;
}

/* 覆盖 fputs —— printf 输出整段字符串时走这条 */
int fputs(const char *str, FILE *f)
{
    while (*str) {
        DL_UART_transmitDataBlocking(VOFA_UART_1_TI3_INST, (uint8_t)*str);
        str++;
    }
    return 0;
}

/* 覆盖 newlib 最底层的 _write —— 防止 CIO/semihosting 截走输出 */
int _write(int fd, const char *buf, int count)
{
    for (int i = 0; i < count; i++) {
        DL_UART_transmitDataBlocking(VOFA_UART_1_TI3_INST, (uint8_t)buf[i]);
    }
    return count;
}

void UART_send_justfloat(uint8_t count, int pcb, ...)
{
    UART_Regs *uart;
    switch (pcb) {
    case 1:  uart = VOFA_UART_1_TI3_INST; break;
    case 2:  uart = UART_2_TI_2_INST;     break;
    case 3:  uart = UART_3_TI_1_INST;     break;
    case 4:  uart = UART_4_TI_0_INST;     break;
    default: uart = VOFA_UART_1_TI3_INST; break;
    }

    float buf[16];
    va_list args;
    va_start(args, pcb);
    for (uint8_t i = 0; i < count; i++) {
        buf[i] = (float)va_arg(args, double);
    }
    va_end(args);

    UART_send_bytes(uart, (uint8_t *)buf, count * sizeof(float));
    uint8_t tail[4] = {0x00, 0x00, 0x80, 0x7f};
    UART_send_bytes(uart, tail, 4);
}
