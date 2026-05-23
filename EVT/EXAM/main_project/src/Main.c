/********************************** (C) COPYRIGHT *******************************
 * File Name          : Main.c
 * Author             : WCH
 * Version            : V1.0
 * Date               : 2020/08/06
 * Description        : ����1�շ���ʾ
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for 
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

#include "CH58x_common.h"
#include "UART_Driver.h"
#include "GPIO_Driver.h"
#include "ADC_Driver.h"

uint8_t txStr[] = "This is a tx exam\r\n";
uint8_t rxStr[100];

int main()
{
    UARTDriver_Init();
    UARTDriver_SendString(txStr, sizeof(txStr));
    
    //ADCDriver_Init();
    //ADCDriver_PerformSampling();

    while(1)
    {
        uint8_t len = UARTDriver_ReceiveString(rxStr);
        if(len)
        {
            UARTDriver_SendString(rxStr, len);
        }
    }

    while(1);
}
