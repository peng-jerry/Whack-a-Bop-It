/**
  ******************************************************************************
  * @file    stm32f446xx_speaker_functions.c 
  * @author  noneill@andrew.cmu.edu
  * @version 1
  * @date    Nov 2026
  * @brief   Functions to communicate with the speaker
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/

#include <stdarg.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "stm32f446xx_rcc_mort.h"
#include "system/stm32f446xx_mort.h"
#include "stm32f446xx_gpio_mort.h"
#include "stm32f446xx_speaker_functions.h"
#include "stm32f446xx_usart2_mort.h"
#include "stm32f446xx_usart3_mort.h"

/* Functions----------------------------------------------------------*/

// Initialize the serial connection to the device return true if it works
void init_speaker(){
    // printfUSART3("Init Speaker!\n");

    // test connection
    // test_speaker_connection();

    switchFunctionToMusic();
}

void test_speaker_connection(){
    transmitStringUSART2("AT\r\n");
    printfUSART3("Connection Test!\n");
}

// Switches the function of the device (only to switch to music mode)
void switchFunctionToMusic(){

    transmitStringUSART2("AT+FUNCTION=1\r\n");
}

void playCountdown(){

    transmitStringUSART2("AT+PLAYFILE=0\r\n");
}

void playBopIt(){

    transmitStringUSART2("AT+PLAYFILE=1\r\n");
}

void playWhackIt(){

    transmitStringUSART2("AT+PLAYFILE=2\r\n");
}

void playSlideIt(){

    transmitStringUSART2("AT+PLAYFILE=3\r\n");
}

void playSpinIt(){

    transmitStringUSART2("AT+PLAYFILE=4\r\n");
}

void playWin(){

    transmitStringUSART2("AT+PLAYFILE=5\r\n");
}

void playLose(){

    transmitStringUSART2("AT+PLAYFILE=6\r\n");
}



void playTestFile(){

    transmitStringUSART2("AT+PLAYFILE=8\r\n");
}

//EOF