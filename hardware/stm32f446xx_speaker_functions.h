/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __STM32F446XX_SPEAKER_FUCNTIONS_H_
#define __STM32F446XX_SPEAKER_FUCNTIONS_H_


/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "stm32f446xx_mort.h"

/* Macros for Everyone--------------------------------------------------------*/

// char* BOP_IT = "1";
// char* SLIDE_IT = "2";
// char* WHACK_IT = "3";
// char* SPIN_IT = "4";
// char* WAVE_IT = "5";

/*Struct declarations-----------------------------------------------------------*/



/*Function declarations---------------------------------------------------------*/

void init_speaker();
void test_speaker_connection();
void switchFunctionToMusic();

void playCountdown();
void playBopIt();
void playWhackIt();
void playSlideIt();
void playSpinIt();
void playWin();
void playLose();

void playTestFile();

// sPacket_t pack(char* cmd ,char* param);
// void writeATCommand(char* command, uint8_t length);
// char* readAck(uint8_t len);

#endif /*__STM32F446XX_SPEAKER_FUCNTIONS_H_ */