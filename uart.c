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
  // \r \n 只复位状态机，不做帧尾处理（ESP8266 AT 响应会触发）
  if (rx->byte == '\r' || rx->byte == '\n') {
    rx->state = 0;
    return;
  }

  // # 作为串口命令帧尾
  if (rx->byte == '#') {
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
      if (rx->byte != 'L' && rx->byte != 'R') {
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
  if (!has_val) return;

  if (cmd == 'L') {
    status.motor.wheel[0].trust = (int16_t)val;
  } else if (cmd == 'R') {
    status.motor.wheel[3].trust = (int16_t)val;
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
