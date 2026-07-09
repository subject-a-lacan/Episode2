#include "uart.h"
#include <stdio.h>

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

/* 最小 RX ISR —— 防止 ESP8266 回复数据时触发 Default_Handler 死锁 */
void VOFA_UART_1_TI3_INST_IRQHandler(void)
{
    switch (DL_UART_getPendingInterrupt(VOFA_UART_1_TI3_INST))
    {
    case DL_UART_IIDX_RX:
        DL_UART_receiveData(VOFA_UART_1_TI3_INST);
        break;
    default:
        break;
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

