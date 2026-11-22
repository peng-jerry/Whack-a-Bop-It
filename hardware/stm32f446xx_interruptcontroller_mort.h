/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F446XX_INTERRUPTCONTROLLER_MORT_H_
#define __STM32F446XX_INTERRUPTCONTROLLER_MORT_H_


/* Includes ------------------------------------------------------------------*/
#include "system/stm32f446xx_mort.h"


/*MACRO definitions for everyone----------------------------------------------*/
void enableNVIC_Timer7(void);
void enableEXTI10_11OnPortC(void);
void EXTI15_10_IRQHandler(void);


/*Function definitions--------------------------------------------------------*/



#endif /*__STM32F446XX_INTERRUPTCONTROLLER_MORT_H_*/