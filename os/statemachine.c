/**
  ******************************************************************************
  * @file    statemachine.c
  * @author  J
  * @version
  * @date
  * @brief   Whack-a-Bop-It State Machine
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "statemachine.h"
#include "events.h"
#include "eventchecker.h"               
#include "stm32f446xx_gpio_mort.h"                 
#include "stm32f446xx_timer_mort.h"     
#include "stm32f446xx_usart3_mort.h"
#include "timerqueue.h" 
#include "services.h"  
#include "nucleo_led.h" 
#include "stm32f446xx_speaker_functions.h"
#include "stm32f446xx_usart2_mort.h"

/* Module variables----------------------------------------------------------*/
static bopstate_t bopstate = WELCOMING;


/* function definitions-------------------------------------------------------*/
void delaytime(volatile int count) {
    while (count--) {
        __asm__("nop");
    }
}

// WABI State Machine
void WABIStateMachine( bopeventtype_t newevent, uint16_t param1, uint32_t param2 )
{
    switch (bopstate)
    {
        
        //WELCOMING
        case WELCOMING:
            //if BUTTON_PRESS event
            if (newevent == BUTTON_PRESS)
            {
                printfUSART3("State:Countdown \n");
                playCountdown();
                insertBopEventToQueue(STARTTIMEOUT, COUNTDOWN_TIMER, 5000);
                allLEDsOff();
                bopstate = COUNTDOWN;
            }
            else if ((newevent == TIMEOUT) && (param1 == WELCOMING_TIMER))
            {
                attract();
                insertBopEventToQueue(STARTTIMEOUT, WELCOMING_TIMER, 500);
            }
            //else 
            else
            {
                printfUSART3("State:Error \n");
                ErrorStateLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ERROR_TIMER, 5000);
                bopstate = ERROR_STATE;
            }
        break;
        case COUNTDOWN:
            if ((newevent == TIMEOUT) && (param1 == COUNTDOWN_TIMER))
            {
                printfUSART3("State:Randomizer \n");
                randomizecue();
                bopstate = RANDOMIZER;
                insertBopEventToQueue(STARTTIMEOUT, GAME_TIMER, 30000);
            }
            else if ((newevent == BUTTON_PRESS) || ((newevent == TIMEOUT) && (param1 == WELCOMING_TIMER)))
            {
                //ignore
            }
            else
            {
                printfUSART3("State:Error \n");
                ErrorStateLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ERROR_TIMER, 5000);
                bopstate = ERROR_STATE;
            }
        break;

        //RANDOMIZER
        case RANDOMIZER:
            if (newevent == BOP_IT_CUE)
            {
                printfUSART3("State: Action \n");
                playBopIt();
                ButtonLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ACTION_TIMER, 3000);
                
                bopstate = ACTION_STATE;
            }
            else if (newevent == SLIDE_IT_CUE)
            {
                printfUSART3("State: Action \n");
                playSlideIt();
                SlideBinLEDOn(random_bin);
                insertBopEventToQueue(STARTTIMEOUT, ACTION_TIMER, 3000);
               
                bopstate = ACTION_STATE;
            }
            else if (newevent == WHACK_IT_CUE)
            {
                printfUSART3("State: Action \n");
                playWhackIt();
                JoystickLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ACTION_TIMER, 3000);
                bopstate = ACTION_STATE;
            }
            else if (newevent == SPIN_IT_CUE)
            {
                printfUSART3("State: Action \n");
                playSpinIt();
                spintimerstart = 0;
                spin_settle = 0;
                SpinItLEDOn();
                SlideItLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ACTION_TIMER, 3000);
                bopstate = ACTION_STATE;
            }
            else if ((newevent == TIMEOUT) && (param1 == GAME_TIMER))
            {
                playWin();
                allLEDsOff();
                GameOverLEDOn();
                printfUSART3("State: End Game \n");
                insertBopEventToQueue(STARTTIMEOUT, ACTION_TIMER, 3000);
                bopstate = END_GAME_SEQUENCE;
            }
            else if ((newevent == BUTTON_PRESS) || ((newevent == TIMEOUT) && (param1 == WELCOMING_TIMER)))
            {
                //ignore
            }
            else
            {
                printfUSART3("State:Error \n");
                ErrorStateLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ERROR_TIMER, 5000);
                bopstate = ERROR_STATE;
            }
        break;

        //ACTION_STATE
        case ACTION_STATE:
            //if CORRECT
            if(newevent == CORRECT_ACTION)
            {
                allLEDsOff();
                SlideBinLEDOff(random_bin);
                performed_action = 0;
                randomizecue();
                printfUSART3("State: Randomizer \n");
                bopstate = RANDOMIZER;
            }
            else if(newevent == INCORRECT_ACTION)
            {
                allLEDsOff();
                playLose();
                printfUSART3("State: End Game \n");
                GameOverLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, END_SEQUENCE_TIMER, 5000);
                bopstate = END_GAME_SEQUENCE;
            }
            else if ((newevent == TIMEOUT) && (param1 == ACTION_TIMER))
            {
                allLEDsOff();
                playLose();
                printfUSART3("State: End Game \n");
                GameOverLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, END_SEQUENCE_TIMER, 5000);
                bopstate = END_GAME_SEQUENCE;
            }
            else if ((newevent == TIMEOUT) && (param1 == GAME_TIMER))
            {
                delaytime(100000);
                allLEDsOff();
                playWin();
                printfUSART3("State: End Game \n");
                GameOverLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, END_SEQUENCE_TIMER, 5000);
                bopstate = END_GAME_SEQUENCE;
            }      
            else if ((newevent == BUTTON_PRESS) || ((newevent == TIMEOUT) && (param1 == WELCOMING_TIMER)))
            {
                //ignore
            }     
            //else
            else
            {
                printfUSART3("State:Error \n");
                ErrorStateLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, ERROR_TIMER, 5000);
                bopstate = ERROR_STATE;
            }
        break;

        //END_GAME_SEQUENCE
        case END_GAME_SEQUENCE:
            if((newevent == TIMEOUT) && (param1 == END_SEQUENCE_TIMER))
            {
                //reset everything`
                random_cue = 0;
                random_bin = 0;
                performed_action = 0;
                spintimerstart = 0;
                spin_settle = 0;
                allLEDsOff();
                setTimer4Ch4Duty(400); //reset game timer servo
                clearBopTimerList();
                printfUSART3("State:Welcoming \n");
                ButtonLEDOn();
                insertBopEventToQueue(STARTTIMEOUT, WELCOMING_TIMER, 750);
                bopstate = WELCOMING;
            }
            else if((newevent == BUTTON_PRESS) || ((newevent == TIMEOUT) && (param1 == ACTION_TIMER)) 
                        || ((newevent == TIMEOUT) && (param1 == GAME_TIMER)))
            {
                //ignore
            }
            else
            {
                printfUSART3("State:Error \n");
                insertBopEventToQueue(STARTTIMEOUT, ERROR_TIMER, 5000);
                bopstate = ERROR_STATE;
            }

        //ERROR_STATE
        case ERROR_STATE:
            
            if ((newevent == TIMEOUT) && (param1 == ERROR_TIMER))
            {
                ErrorStateLEDOff();
                random_cue = 0;
                random_bin = 0;
                performed_action = 0;
                spintimerstart = 0;
                spin_settle = 0;
                clearBopTimerList();
                setTimer4Ch4Duty(400);
                printfUSART3("State:Welcoming \n");
                //start attract & Welcoming timer
                attract();
                insertBopEventToQueue(STARTTIMEOUT, WELCOMING_TIMER, 750);
                bopstate = WELCOMING;
            }
        break;
    }
}

bopstate_t getWABIState(void)
{
    return bopstate;
}



//EOF