/**
  ******************************************************************************
  * @file    services.c
  * @author  J
  * @version
  * @date
  * @brief   Whack-a-Bop-It Servicer
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "services.h"
#include "statemachine.h"
#include "events.h"
#include "eventchecker.h"                              
#include "stm32f446xx_timer_mort.h"     
#include "stm32f446xx_usart3_mort.h"  
#include "timerqueue.h"

uint8_t random_cue = 0, random_bin = 0;

void serviceBopEventQueue( void )
{
    bopevent_o currentevent;
    //if no Event, return no Event
    if (getBopEventQueueSize() == 0)
    {
        currentevent.type = NO_EVENT;
    }
    else
    {
        //get current event
        currentevent = getBopEventFromQueue();
        deleteBopEventFromQueue();
        //Given input state perform correct event in State Machine
        switch (currentevent.type)
        {
            case NO_EVENT:
            break;
            case STARTTIMEOUT:
                //printfUSART3("starttimer \n");
                insertBopTimerToList(currentevent.name, currentevent.value, getTime_ms());
            break;
            case TIMEOUT:
                //printfUSART3("timeout \n");
                WABIStateMachine(TIMEOUT, currentevent.name, currentevent.value);
            break;
            case BUTTON_PRESS:
                //printfUSART3("Button Pressed \n");
                WABIStateMachine(BUTTON_PRESS, currentevent.name, currentevent.value);
            break;
            case WAVE_IT_CUE:
                WABIStateMachine(WAVE_IT_CUE, currentevent.name, currentevent.value);
            break;
            case BOP_IT_CUE:
                WABIStateMachine(BOP_IT_CUE, currentevent.name, currentevent.value);
            break;
            case SLIDE_IT_CUE:
                WABIStateMachine(SLIDE_IT_CUE, currentevent.name, currentevent.value);
            break;
            case WHACK_IT_CUE:
                WABIStateMachine(WHACK_IT_CUE, currentevent.name, currentevent.value);
            break;
            case SPIN_IT_CUE:
                WABIStateMachine(SPIN_IT_CUE, currentevent.name, currentevent.value);
            break;
            case CORRECT_ACTION:
                WABIStateMachine(CORRECT_ACTION, currentevent.name, currentevent.value);
            break;
            case INCORRECT_ACTION:
                WABIStateMachine(INCORRECT_ACTION, currentevent.name, currentevent.value);
            break;
        }
    }
}

void randomizecue( void)
{
    random_cue = (getTime_ms() % 5) + 1;
    random_bin = (getTime_ms() / 5 % 4) + 1; //don't use current bin
    if (random_bin >= getslidebin())
    {
        random_bin = random_bin + 1;
    }

    switch(random_cue)
    {
        case 1:
            insertBopEventToQueue(WAVE_IT_CUE, 0, 0);
        break;
        case 2:
            insertBopEventToQueue(BOP_IT_CUE, 0, 0);
        break;
        case 3:
            insertBopEventToQueue(SLIDE_IT_CUE, 0, random_bin);
            break;
        case 4:
            insertBopEventToQueue(WHACK_IT_CUE, 0, 0);
        break;
        case 5:
            insertBopEventToQueue(SPIN_IT_CUE, 0, 0);
        break;
    }
}

