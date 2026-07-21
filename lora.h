#ifndef LORA_H
#define LORA_H

#include "ti_msp_dl_config.h"

extern uint8_t esp8266_ready;

void ESP8266_Init(char *ssid, char *pwd, char *ip, char *port, uint8_t uart_pcb);

#endif /* LORA_H */
