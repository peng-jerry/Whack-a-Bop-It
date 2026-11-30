/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F446XX_USART2_MORT_H_
#define __STM32F446XX_USART2_MORT_H_


/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "system/stm32f446xx_mort.h"

/* Macros for Everyone--------------------------------------------------------*/


/*Function declarations---------------------------------------------------------*/

//basic functions:
void initUSART2(void);

void transmitCharUSART2(char c);
char receiveCharUSART2(void);

uint16_t returnStatusRegisterUART3(void);

//wrappers:
void transmitStringUSART2(const char *s);
void transmitLineUSART2(const char *s);
//helpers for printf:
void transmitIntUSART2(int32_t value);
void transmitUIntUSART2(uint32_t value);
void transmitHex32USART2(uint32_t value);

void printfUSART2(const char *fmt, ...);

#endif /*__STM32F446XX_USART2_MORT_H_ */