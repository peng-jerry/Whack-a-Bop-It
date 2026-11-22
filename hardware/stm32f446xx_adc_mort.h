/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F446XX_ADC_MORT_H_
#define __STM32F446XX_ADC_MORT_H_


/* Includes ------------------------------------------------------------------*/
#include "system/stm32f446xx_mort.h"

/* Macros for Everyone--------------------------------------------------------*/

//REGISTER ADDRESSES that other modules may need






/*Function definitions---------------------------------------------------------*/

void initADC3_5_With_DMA(void);
void startADCConversion(void);

#endif /*__STM32F446XX_ADC_MORT_H_ */