#include "UART_Driver.h"

static uint8_t trigB = 7;
static uint8_t RxBuff[100];

void UARTDriver_Init(void)
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);

    GPIOA_SetBits(GPIO_Pin_9);
    GPIOA_ModeCfg(GPIO_Pin_8, GPIO_ModeIN_PU);
    GPIOA_ModeCfg(GPIO_Pin_9, GPIO_ModeOut_PP_5mA);
    UART1_DefInit();
}

void UARTDriver_SendString(uint8_t *str, uint8_t len)
{
    UART1_SendString(str, len);
}

uint8_t UARTDriver_ReceiveString(uint8_t *buff)
{
    return UART1_RecvString(buff);
}

__INTERRUPT
__HIGH_CODE
void UARTDriver_IRQHandler(void)
{
    volatile uint8_t i;

    switch(UART1_GetITFlag())
    {
        case UART_II_LINE_STAT:
        {
            UART1_GetLinSTA();
            break;
        }

        case UART_II_RECV_RDY:
            for(i = 0; i != trigB; i++)
            {
                RxBuff[i] = UART1_RecvByte();
                UART1_SendByte(RxBuff[i]);
            }
            break;

        case UART_II_RECV_TOUT:
            i = UART1_RecvString(RxBuff);
            UART1_SendString(RxBuff, i);
            break;

        case UART_II_THR_EMPTY:
        case UART_II_MODEM_CHG:
        default:
            break;
    }
}
