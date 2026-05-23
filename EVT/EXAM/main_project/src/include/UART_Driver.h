#ifndef _UART_DRIVER_H_
#define _UART_DRIVER_H_

#include "CH58x_common.h"

void UARTDriver_Init(void);
void UARTDriver_SendString(uint8_t *str, uint8_t len);
uint8_t UARTDriver_ReceiveString(uint8_t *buff);
void UARTDriver_IRQHandler(void);

#endif
