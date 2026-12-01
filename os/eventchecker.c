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
uint8_t performed_action = 0, spintimerstart;
static uint8_t slide_bin, prevslidebin;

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
        {
            //detect performed action in action state
            performed_action = 1; 
            //printfUSART3("performed action %d", performed_action);       
        }    
    }

    lastButtonState = currentButtonState;
}

void JoystickEventCheck( void )
{
    static uint8_t lastJoystickState = 0;   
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

        if(getWABIState() != ACTION_STATE)
            insertBopEventToQueue(BUTTON_PRESS, 0, 0);
        else
        {
            //detect performed action in action state
            performed_action = 2; 
            //printfUSART3("performed action %d", performed_action);       
        }    
    }

    lastJoystickState = currentJoystickState;
}

void SlideEventCheck( void )
{
    uint16_t slideval;
    //uint16_t hysteresis = 10;
    //hysteresis: 10 maybe?
    //bin vals:
    //Bin 1: 50-100
    //Bin2: 100-150
    //Bin3: 150-200
    //Bin4: 200-250

    slideval = returnADC3ValueSingleChannel();
    //printfUSART3("%d\n", slideval);
    if(slideval <= 120)
    {
        slide_bin = 1;
    }
    else if (slideval > 120 && slideval <= 420)
    {
        slide_bin = 2;
    }
    else if (slideval > 420 && slideval <= 780)
    {
        slide_bin = 3;
    }
    else if (slideval >= 780)
    {
        slide_bin = 4;
    }
    else
    {
        printfUSART3("Out of range: %d\n", slide_bin);
    }
    //start timer now that it's in the correct bin
    if ((slide_bin == random_bin) && (prevslidebin != random_bin))
    {
            slide_settle = 0;
            insertBopEventToQueue(STARTTIMEOUT, SLIDE_TIMER, 200);
    }
    //only updates performed action if :the current cue is slide it & we're in the action_state
    //current bin is correct & still correct after the slide settles for 300ms
    if(getWABIState() == ACTION_STATE && (random_cue == 3) && 
        slide_settle == 1 && slide_bin == random_bin)
    {  
        performed_action = 3;
    }

    slide_settle = 0;
    prevslidebin = slide_bin;
}

uint8_t getslidebin (void)
{
    return slide_bin;
}

void SpinEventCheck( void )
{
    //if spun past 160 degrees
    if(convertCounttoDeg(getEncoderCount()) < -80.0f && spintimerstart == 0)
    {
        spintimerstart = 1;
        printfUSART3("timer start");
        insertBopEventToQueue(STARTTIMEOUT, SPIN_TIMER, 500);
        deleteActionTimer();
    }
    else if ((convertCounttoDeg(getEncoderCount()) > -5.0f) && spintimerstart == 1 && spin_settle == 1)
    {
        spintimerstart = 0;
        spin_settle = 0;
        performed_action = 4;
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
        printfUSART3("Correct\n");
        insertBopEventToQueue(CORRECT_ACTION, 0, 0);
    }
    else
    {
        performed_action = 0;
        printfUSART3("Incorrect, Performed Action: %d\n", performed_action);
        insertBopEventToQueue(INCORRECT_ACTION, 0, 0);
    }
}    
