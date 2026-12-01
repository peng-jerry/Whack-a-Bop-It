
/**
  ******************************************************************************
  * @file    main.c 
  * @author  YOU
  * @version 
  * @date    
  * @brief   after the system functions, main is the next function that gets called.
  *             You should modify main and call other functions from here.
  ******************************************************************************
  */
#include <stdint.h>

#include "system/stm32f446xx_system_mort.h"
#include "stm32f446xx_gpio_mort.h"
#include "stm32f446xx_usart3_mort.h" //always include usart where you want to do communications
#include "stm32f446xx_timer_mort.h"
#include "stm32f446xx_interruptcontroller_mort.h"
#include "stm32f446xx_adc_mort.h"
#include "nucleo_led.h"
#include "stm32f446xx_speaker_functions.h"
#include "stm32f446xx_usart2_mort.h"

#include "os/events.h"
#include "os/eventchecker.h"
#include "os/statemachine.h"
#include "os/services.h"
#include "os/timerqueue.h"
#include "os/pid.h"



// Simple delay function using software loops, not very good.
// you should implement your own eventually using timers once
// you learn about them.
void delay(volatile int count) {
    while (count--) {
        __asm__("nop");
    }
}

int main (void)
{
    initUSART3(); //Microcontroller communication
    initGpioC6C7AsInput(); //Joystick & Button
    initGpioB12B13B15AsOutput(); //Init B pins as Output
    initGpioEPinsAsOutput(); //Init E Pins
    initTimer7AsTimeBase100us(); //Global Timer
    initGpioC8C9AsAF2(); //Configure to PWM (DC Motor)
    initGpioD15AsAF2(); //Configure to PWM (Servo)
    initTimer3Ch3Ch4AsPWM(); //Motor PWM
    initTimer4Ch4AsPWM(); //Servo PWM
    enableEXTI10_11OnPortC(); //Encoder Interrupts
    initADC3_5_With_DMA(); //init ADC w/ DMA
    initUSART2(); //init USART2 to speaker
    delay(10000000);
    init_speaker(); //init Speaker
    startADCConversion(); //start converting ADC
    attract(); //start attract function for welcoming mode
    ButtonLEDOn(); //turn on button led (separate from attract)
    delay(10000000);
    
    printfUSART3("State:Welcoming \n");
    insertBopEventToQueue(STARTTIMEOUT, WELCOMING_TIMER, 750);
    setTimer4Ch4Duty(400);
    
    while(1)
    {
    	timeoutEventCheck(); //check for any timeouts
        ButtonPressEventCheck(); //check if button was pressed
        JoystickEventCheck(); //check if Joystick was whacked
        SpinEventCheck(); //check if table was spun
        SlideEventCheck(); //check if slide was slid
        checkAction(); //determine correct/incorrect action

        if(checkAndClearControlTick()) //every 100ms
        {
            MotorStep(); //turn motor
            ServoStep(); //turn servo
        }

        serviceBopEventQueue(); //service events

    }
}





