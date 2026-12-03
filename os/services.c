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
#include "nucleo_led.h"

uint8_t random_cue = 0, random_bin = 0, slide_settle, spin_settle, attractphase = 0;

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
                insertBopTimerToList(currentevent.name, currentevent.value, getTime_ms());
            break;
            case TIMEOUT:
                if(currentevent.name == SLIDE_TIMER)
                {
                    slide_settle = 1;
                }
                else if(currentevent.name == SPIN_TIMER)
                {

                    spin_settle = 1;
                }
                //printfUSART3("timeout \n");
                else
                {
                    WABIStateMachine(TIMEOUT, currentevent.name, currentevent.value);
                }
                
            break;
            case BUTTON_PRESS:
                //printfUSART3("Button Pressed \n");
                WABIStateMachine(BUTTON_PRESS, currentevent.name, currentevent.value);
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

//generates a random cue
void randomizecue( void)
{
    random_cue = (getTime_ms() % 4) +1;
    //random_cue = 4;
    //random_bin = 3;
    random_bin = (getTime_ms() / 5 % 3) + 1; //don't use current bin
    if (random_bin >= getslidebin())
    {
        random_bin = random_bin + 1;
    }

    switch(random_cue)
    {
        case 1:
            printfUSART3("BOP IT!\n");
            insertBopEventToQueue(BOP_IT_CUE, 0, 0);
        break;
        case 2:
            printfUSART3("WHACK IT!\n");
            insertBopEventToQueue(WHACK_IT_CUE, 0, 0);
        break;
        case 3:
            printfUSART3("SLIDE IT! Bin: %d\n", random_bin);
            insertBopEventToQueue(SLIDE_IT_CUE, 0, random_bin);
            break;
        case 4:
            printfUSART3("SPIN IT!\n");
            insertBopEventToQueue(SPIN_IT_CUE, 0, 0);
        break;
    }
}

//attract function in welcoming
void attract(void)
{
    //does not change button LED
    if(attractphase == 0)
    {
        SlideBinLEDOff(1);
        SlideBinLEDOn(2);
        SlideBinLEDOff(3);
        SlideBinLEDOn(4);
        SlideBinLEDOff(5);
        JoystickLEDOn();
        SpinItLEDOff();
        SlideItLEDOn();
        GameOverLEDOff();
        attractphase = 1;

    }
    else
    {
        SlideBinLEDOn(1);
        SlideBinLEDOff(2);
        SlideBinLEDOn(3);
        SlideBinLEDOff(4);
        SlideBinLEDOn(5);
        JoystickLEDOff();
        SpinItLEDOn();
        SlideItLEDOff();
        GameOverLEDOn();
        attractphase = 0;
    }

}
