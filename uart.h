#ifndef UART_H
#define UART_H

#include "ti_msp_dl_config.h"

void UART_send_string(UART_Regs *uart, const char *str);
void UART_send_char(UART_Regs *uart, const uint8_t chr);
void UART_send_bytes(UART_Regs *uart, const uint8_t *data, uint16_t size);
void UART_send_justfloat(uint8_t count, int pcb, ...);

#endif /* UART_H */
