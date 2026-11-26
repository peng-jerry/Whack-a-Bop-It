/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F446XX_TIMER_H_
#define __STM32F446XX_TIMER_H_


/* Includes ------------------------------------------------------------------*/
#include "system/stm32f446xx_mort.h"
#include "stm32f446xx_rcc_mort.h"
#include "stm32f446xx_interruptcontroller_mort.h"


/* Macros ------------------------------------------------------------------*/



/* Function Definitions-------------------------------------------------------*/
void initTimer3Ch3Ch4AsPWM(void);
void initTimer7AsTimeBase100us( void );
uint32_t getTime_100us( void );
uint32_t getTime_ms( void );
void TIM7_IRQHandler(void);
uint8_t checkAndClearControlTick( void );
void initTimer4Ch4AsPWM(void);

void setTimer3Ch3Duty( uint32_t duty );
uint32_t getTimer3Ch3Duty( void );
void setTimer3Ch4Duty( uint32_t duty );
uint32_t getTimer3Ch4Duty( void );
void setTimer4Ch4Duty( uint32_t duty );
uint32_t getTimer4Ch4Duty( void );

#endif /*__STM32F446XX_TIMER_H_ */