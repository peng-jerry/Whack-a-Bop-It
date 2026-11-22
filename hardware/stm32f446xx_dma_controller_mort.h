/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32f446XX_DMA_CONTROLLER_MORT_H_
#define __STM32f446XX_DMA_CONTROLLER_MORT_H_

/* Includes ------------------------------------------------------------------*/
#include "system/stm32f446xx_mort.h"


/* Macros for Everyone--------------------------------------------------------*/



/*Function definitions---------------------------------------------------------*/

void initDMAForADC3SinglePort(void);
void enableDMAForADC3(void);
uint16_t returnADC3ValueSingleChannel(void);

#endif /*__STM32f446XX_DMA_CONTROLLER_MORT_H_ */