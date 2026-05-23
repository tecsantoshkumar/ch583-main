/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : TEC SANTOSH
 * Version            : V1.1
 * Date               : 2025/09/25
 * Description        : Modular ADC DMA example (CH58x)
 *******************************************************************************/


#include "CH58x_common.h"

#define ADC_SAMPLES   40

__attribute__((aligned(4))) uint16_t adcBuff[ADC_SAMPLES];

/*********************************************************************
 * @fn      DebugInit
 *
 * @brief   Initialize UART1 for debug print
 *
 * @return  none
 */
void DebugInit(void)
{
    GPIOA_ModeCfg(GPIO_Pin_8, GPIO_ModeIN_PU);
    GPIOA_ModeCfg(GPIO_Pin_9, GPIO_ModeOut_PP_5mA);
    GPIOA_SetBits(GPIO_Pin_9);
    UART1_DefInit();
}


/*********************************************************************
 * @fn      ADC_Init
 *
 * @brief   Initialize ADC channel with DMA
 *
 * @return  none
 */
void ADC_Init(void)
{
    /* Configure input pin for ADC channel 0 (PA4) */
    GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating);

    /* ADC setup: single channel, PGA gain 0, sample frequency */
    ADC_ExtSingleChSampInit(SampleFreq_3_2, ADC_PGA_0);
    ADC_ChannelCfg(0);

    /* Auto conversion cycle */
    ADC_AutoConverCycle(192);

    /* Configure DMA to write into adcBuff */
    ADC_DMACfg(
        ENABLE,
        (uint16_t)(uint32_t)&adcBuff[0],
        (uint16_t)(uint32_t)&adcBuff[ADC_SAMPLES],
        ADC_Mode_Single
    );
    
    ADC_StartDMA();

    /* Enable ADC interrupt */
    PFIC_EnableIRQ(ADC_IRQn);
}


/*********************************************************************
 * @fn      ADC_IRQHandler
 *
 * @brief   ADC DMA interrupt handler
 *
 * @return  none
 */
__INTERRUPT
__HIGH_CODE
void ADC_IRQHandler(void)
{
    if(ADC_GetDMAStatus())
    {
        /* Reset DMA begin pointer for continuous operation */
        R16_ADC_DMA_BEG = ((uint32_t)adcBuff) & 0xFFFF;
        ADC_ClearDMAFlag();
    }
}

/*********************************************************************
 * @fn      main
 *
 * @brief   ������
 *
 * @return  none
 */
int main()
{
    SetSysClock(CLK_SOURCE_PLL_60MHz);

    DebugInit();
    PRINT("DMA ADC Example\r\n");

    ADC_Init();

    while(1)
    {
        DelayMs(1000);
        PRINT("adcBuff[0] = %d\n", adcBuff[0]);
    }
}
