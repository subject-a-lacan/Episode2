#include "lora.h"
#include "uart.h"
#include "delay.h"
#include <stdio.h>
#include <string.h>

uint8_t esp8266_ready = 0;

static UART_Regs *get_uart_by_pcb(uint8_t uart_pcb)
{
    switch (uart_pcb) {
    case 1:  return VOFA_UART_1_TI3_INST;
    case 2:  return UART_2_TI_2_INST;
    case 3:  return UART_3_TI_1_INST;
    case 4:  return UART_4_TI_0_INST;
    default: return VOFA_UART_1_TI3_INST;
    }
}

/**
 * @brief  Initialize ESP8266
 * @param  ssid:WiFi ssid
 * @param  pwd:WiFi password
 * @param  ip:local IP address
 * @param  port:TCP port
 * @param  uart_pcb:PCB 串口编号 1~4 (UART_X_TI_Y 中的 X)
 * @retval None
 */
void ESP8266_Init(char *ssid, char *pwd, char *ip, char *port, uint8_t uart_pcb) {
    char buf[128];
    UART_Regs *uart = get_uart_by_pcb(uart_pcb);

    // 1. Set mode to Station and restart
    UART_send_bytes(uart, (uint8_t*)"AT+CWMODE=1\r\n", 13);
    UART_send_bytes(uart, (uint8_t*)"AT+RST\r\n", 8);
    delay_ms(5000);

    // 2. Connect to WiFi
    sprintf(buf, "AT+CWJAP=\"%s\",\"%s\"\r\n", ssid, pwd);
    UART_send_bytes(uart, (uint8_t*)buf, strlen(buf));
    delay_ms(10000);

    // 3. Set single connection mode
    UART_send_bytes(uart, (uint8_t*)"AT+CIPMUX=0\r\n", 13);
    delay_ms(100);

    // 4. Establish TCP connection
    sprintf(buf, "AT+CIPSTART=\"TCP\",\"%s\",%s\r\n", ip, port);
    UART_send_bytes(uart, (uint8_t*)buf, strlen(buf));
    delay_ms(6000);

    // 5. Enable transparent mode and start sending
    UART_send_bytes(uart, (uint8_t*)"AT+CIPMODE=1\r\n", 14);
    delay_ms(100);
    UART_send_bytes(uart, (uint8_t*)"AT+CIPSEND\r\n", 12);
    delay_ms(100);

    esp8266_ready = 1;
}
