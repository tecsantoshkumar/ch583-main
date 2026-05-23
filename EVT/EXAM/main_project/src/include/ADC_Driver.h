#ifndef _ADC_DRIVER_H_
#define _ADC_DRIVER_H_

#include "CH58x_common.h"

void ADCDriver_DebugInit(void);
void ADCDriver_Init(void);
void ADCDriver_PerformSampling(void);
void ADCDriver_IRQHandler(void);

#endif
