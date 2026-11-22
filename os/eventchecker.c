/**
  ******************************************************************************
  * @file    eventchecker.c
  * @author
  * @version
  * @date
  * @brief   Event checkers: timer timeouts and the start button
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "eventchecker.h"
#include "events.h"
#include "timerqueue.h"
#include "statemachine.h"
#include "services.h"
#include "stm32f446xx_timer_mort.h"     // getTime_ms()
#include "stm32f446xx_gpio_mort.h"      // checkGPIOC7()
#include "stm32f446xx_usart3_mort.h"
#include "stm32f446xx_dma_controller_mort.h"
#include "pid.h"
#include "encoder.h"


/* Module variables----------------------------------------------------------*/
uint8_t performed_action = 0;
static uint8_t slidebin;
static uint8_t waveval;

/* function definitions-------------------------------------------------------*/

//if a timer has expired, removes it from the list and inserts a TIMEOUT event
void timeoutEventCheck( void )
{
    uint16_t i;
    uint32_t currenttime;
    currenttime = getTime_ms();

    for (i = 0; i < boptimerlist.sizeoflist; i++)
    {
        if ((currenttime - boptimerlist.list[i].timestarttime) >= boptimerlist.list[i].timeouttime)
        {
            insertBopEventToQueue(TIMEOUT,
                                    boptimerlist.list[i].timername,
                                    boptimerlist.list[i].timeouttime);
            deleteBopTimerFromList(i);
            return;
        }
    }
}

void WaveEventCheck( void )
{
    uint16_t waveval;
    waveval = returnADC3ValueSingleChannel();
    //wave only checks when when it's wave it cue to prevent false positives
    if((getWABIState() == ACTION_STATE) && random_cue == WAVE_IT_CUE)
    {
        //uncertain about waveval yet
        if((waveval < 100) || (waveval > 50))
        {
            performed_action = 1;
        }
    }
    else
        performed_action = 0;
        
}

//inserts PRESSED_START on a falling edge of PC7
void ButtonPressEventCheck( void )
{
    static uint8_t lastButtonState = 1;     // idles high
    uint8_t currentButtonState;

    if (checkGPIOC7() != 0)
    {
        currentButtonState = 1;
    }
    else
    {
        currentButtonState = 0;
    }

    if ((currentButtonState == 0) && (lastButtonState == 1))
    {
        if(getWABIState() != ACTION_STATE)
            insertBopEventToQueue(BUTTON_PRESS, 0, 0);
        else
            //detect performed action in action state
            performed_action = 2;
    }

    lastButtonState = currentButtonState;
}

void SlideEventCheck( void )
{
    //idk how the other ultrasonic sensor works
    //always detect changes in slide bin, know where it is
    //if slide bin == randombin
        //performed action = 3;
    
}

uint8_t getslidebin (void)
{
    return slidebin;
}

void JoystickEventCheck( void )
{
    static uint8_t lastJoystickState = 1;   
    uint8_t currentJoystickState;

    if (checkGPIOC6() != 0)
    {
        currentJoystickState = 1;
    }
    else
    {
        currentJoystickState = 0;
    }

    if ((currentJoystickState == 0) && (lastJoystickState == 1))
    {
        performed_action = 4;
    }

    lastJoystickState = currentJoystickState;
}
//EOF

void SpinEventCheck( void )
{
    //if spun past 150 degrees
    if(convertCounttoDeg(getEncoderCount()) > 150.0f)
    {
        performed_action = 5;
    }
    else
    {
        return;
    }
}

void checkAction( void)
{
    if(getWABIState() != ACTION_STATE)
        {
            performed_action = 0;    // drop anything done between cues
            return;
        }
    if(performed_action == 0)
    {
        return;
    }
    else if (performed_action == random_cue)
    {
        performed_action = 0;
        insertBopEventToQueue(CORRECT_ACTION, 0, 0);
    }
    else
    {
        performed_action = 0;
        insertBopEventToQueue(INCORRECT_ACTION, 0, 0);
    }
}    
