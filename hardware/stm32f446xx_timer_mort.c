/**
  ******************************************************************************
  * @file    stm32f446xx_timer_mort.c 
  * @author  YOURNAME
  * @version 
  * @date    
  * @brief   Controls STM32F446ze timers
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "stm32f446xx_timer_mort.h"
#include "stm32f446xx_usart3_mort.h"

/* MACRO definitions----------------------------------------------------------*/

//REGISTER ADDRESSES:
#define TIMER3_BASE_ADDRESS     ((uint32_t)0x40000400)
#define TIM3_CR1_REGISTER       (TIMER3_BASE_ADDRESS + 0x00)
#define TIM3_SR_REGISTER       (TIMER3_BASE_ADDRESS + 0x10)
#define TIM3_EGR_REGISTER       (TIMER3_BASE_ADDRESS + 0x14)
#define TIM3_PSC_REGISTER       (TIMER3_BASE_ADDRESS + 0x28)
#define TIM3_ARR_REGISTER       (TIMER3_BASE_ADDRESS + 0x2C)
#define TIM3_CAPTURE_COMPARE_MODE_1_REGISTER (TIMER3_BASE_ADDRESS + 0x18)
#define TIM3_CAPTURE_COMPARE_MODE_2_REGISTER (TIMER3_BASE_ADDRESS + 0x1C)

#define TIM3_CCER_REGISTER      (TIMER3_BASE_ADDRESS + 0x20)
#define TIM3_CCR1_REGISTER      (TIMER3_BASE_ADDRESS + 0x34)
#define TIM3_CCR3_REGISTER      (TIMER3_BASE_ADDRESS + 0x3C)
#define TIM3_CCR4_REGISTER      (TIMER3_BASE_ADDRESS + 0x40)
#define TIM_CCMR13_IC1F_N8 (0x00F0)

#define TIMER4_BASE_ADDRESS     ((uint32_t)0x40000800)
#define TIM4_CR1_REGISTER       (TIMER4_BASE_ADDRESS + 0x00)
#define TIM4_SR_REGISTER       (TIMER4_BASE_ADDRESS + 0x10)
#define TIM4_EGR_REGISTER       (TIMER4_BASE_ADDRESS + 0x14)
#define TIM4_CAPTURE_COMPARE_MODE_1_REGISTER (TIMER4_BASE_ADDRESS + 0x18)
#define TIM4_CAPTURE_COMPARE_MODE_2_REGISTER (TIMER4_BASE_ADDRESS + 0x1C)
#define TIM4_CCER_REGISTER      (TIMER4_BASE_ADDRESS + 0x20)
#define TIM4_PSC_REGISTER       (TIMER4_BASE_ADDRESS + 0x28)
#define TIM4_ARR_REGISTER       (TIMER4_BASE_ADDRESS + 0x2C)

#define TIM4_CCR1_REGISTER      (TIMER4_BASE_ADDRESS + 0x34)
#define TIM4_CCR3_REGISTER      (TIMER4_BASE_ADDRESS + 0x3C)
#define TIM4_CCR4_REGISTER      (TIMER4_BASE_ADDRESS + 0x40)


#define TIMER7_BASE_ADDRESS        ((uint32_t)0x40001400)
#define TIM7_CR1_REGISTER          (TIMER7_BASE_ADDRESS + 0x00)
#define TIM7_SR_REGISTER           (TIMER7_BASE_ADDRESS + 0x10)
#define TIM7_EGR_REGISTER          (TIMER7_BASE_ADDRESS + 0x14)
#define TIM7_CNT_REGISTER          (TIMER7_BASE_ADDRESS + 0x24)
#define TIM7_PSC_REGISTER          (TIMER7_BASE_ADDRESS + 0x28)
#define TIM7_ARR_REGISTER          (TIMER7_BASE_ADDRESS + 0x2C)
#define TIM7_INTERRUPT_ENABLE_REGISTER (TIMER7_BASE_ADDRESS + 0x0C)

#define TIM_CCMR13_OC1M_0 (0b00010000)
#define TIM_CCMR13_OC1M_1 (0b00100000)
#define TIM_CCMR13_OC1M_2 (0b01000000)
#define TIM_CCMR13_OCPE (0b00001000)
#define TIM_CCMR13_OUTPUT 0x00
#define TIM_CCMR13_CC1S           (0x0001)
#define TIM_CCMR13_CC3S           (0x0003)
#define TIM_CCMR24_CC4S           (0x0300)

#define TIM_CCMR24_OC2M_0 (0x1000)   // OC4M bit 0
#define TIM_CCMR24_OC2M_1 (0x2000)   // OC4M bit 1
#define TIM_CCMR24_OC2M_2 (0x4000)   // OC4M bit 2
#define TIM_CCMR24_OCPE   (0x0800)

//flags for CR1 register:
#define COUNTER_ENABLE_BIT (uint16_t)0x01

//flags for Status register:
#define TIM_UIF 0x01 //timer 3 overflow flag
#define TIM_CH1_CC1IF 0x02 //timer channel 1 capture/compare event
#define TIM_CH3_CC3IF 0x8 //timer channel 3 capture/compare event
//timer 3 interrupt enable register
# define TIM3_INTERRUPT_ENABLE_REGISTER (TIMER3_BASE_ADDRESS + 0x0C)
//flags for interrupt enable register:
#define TIM_CH3_CC_INTERRUPT_ENABLE 0x8 //timer channel 3 capture/compare interrupt
#define TIM_UPDATE_INTERRUPT_ENABLE 0x1 //timer overflow or event interrupt
//Capture compare enable register
#define TIM3_CAPTURE_COMPARE_ENABLE_REGISTER (TIMER3_BASE_ADDRESS + 0x20)
//flags for TIM3_CCER registers for output:
#define TIM3_CCER_CC3E (0x0100)
#define TIM3_CCER_CC4E (0x1000)
//Capture compare mode registers
#define TIM3_CAPTURE_COMPARE_MODE_1_REGISTER (TIMER3_BASE_ADDRESS + 0x18)
#define TIM3_CAPTURE_COMPARE_MODE_2_REGISTER (TIMER3_BASE_ADDRESS + 0x1C)
//flags for Capture compare mode register
#define TIM_CCMR13_OCPE (0b00001000) // enable preload register channels 1 and 3
// Compare, autoreload and Prescaler registers
#define TIM3_COMPARE_1_REGISTER (TIMER3_BASE_ADDRESS + 0x34)
#define TIM3_COMPARE_2_REGISTER (TIMER3_BASE_ADDRESS + 0x38)
#define TIM3_COMPARE_3_REGISTER (TIMER3_BASE_ADDRESS + 0x3C)
#define TIM3_COMPARE_4_REGISTER (TIMER3_BASE_ADDRESS + 0x40)
#define TIM3_PRESCALER_REGISTER (TIMER3_BASE_ADDRESS + 0x28)
#define TIM3_AUTORELOAD_REGISTER (TIMER3_BASE_ADDRESS + 0X2C)

//SR Flags
#define TIM_SR_CC1IF            ((uint32_t)0x0002)

//CR1 Register flags
#define TIM_CR1_CEN             ((uint16_t)0x01)

//CCER register flags:
#define TIM_CCER_CC1E           ((uint32_t)0x0001)
#define TIM_CCER_CC3E           ((uint32_t)0x0100)
#define TIM_CCER_CC4E           ((uint32_t)0x1000)

static uint32_t timer3Ch3Duty = 0;
static uint32_t timer3Ch4Duty = 0;
static uint32_t timer4Ch4Duty = 0;

static volatile uint32_t timer7_ms = 0; 
static volatile uint32_t timer7_100us = 0; 
static volatile uint8_t counter = 0;
static volatile uint8_t controlTick = 0;

// FLAGS:

/* function definitions-------------------------------------------------------*/
//Motor PWM
void initTimer3Ch3Ch4AsPWM(void)
{
        volatile uint32_t * reg_pointer;
        volatile uint16_t * reg_pointer_16;
    uint32_t prescalerValue2;
    uint32_t autoreloadValue;

    prescalerValue2 = 2;
    autoreloadValue = 999;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

    //clear the update event flag in the status register TIM3_SR
    reg_pointer = (volatile uint32_t *)TIM3_SR_REGISTER;
    *reg_pointer = 0;

    //Upload the pre-scale value to TIM3_PSC
    reg_pointer = (volatile uint32_t *)TIM3_PSC_REGISTER;
    *reg_pointer = prescalerValue2;

    //Set the wanted period value to the autoreload register TIM3_ARR
    reg_pointer = (volatile uint32_t *)TIM3_ARR_REGISTER;
    *reg_pointer = autoreloadValue;

    //Channel 3

    //Select PWM Mode 1 for Timer 3 channel 3 by writing 110 to the OC3M bit fields in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM3_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 &~( TIM_CCMR13_OC1M_2 | TIM_CCMR13_OC1M_1 | TIM_CCMR13_OC1M_0);
    *reg_pointer_16 = *reg_pointer_16 | TIM_CCMR13_OC1M_2 | TIM_CCMR13_OC1M_1;

    //Set channel 3 of Timer 3 to an output by clearing the CC3S bits in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM3_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 & (~TIM_CCMR13_CC3S);

    //Set the compare value in CCR3
    reg_pointer = (volatile uint32_t *)TIM3_CCR3_REGISTER;
    *reg_pointer = timer3Ch3Duty;

    //Enable the Preload register for Timer 3 channel 3 by setting the OC3PE bit in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM3_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 | TIM_CCMR13_OCPE;

    //Channel 4

    //Select PWM Mode 1 for Timer 3 channel 4 by writing 110 to the OC4M bit fields in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM3_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 &~( TIM_CCMR24_OC2M_2 | TIM_CCMR24_OC2M_1 | TIM_CCMR24_OC2M_0);
    *reg_pointer_16 = *reg_pointer_16 | TIM_CCMR24_OC2M_2 | TIM_CCMR24_OC2M_1 ;

    //Set channel 4 of Timer 3 to an output by clearing the CC4S bits in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM3_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 & (~TIM_CCMR24_CC4S);

    //Set the compare value in CCR4 
    reg_pointer = (volatile uint32_t *)TIM3_CCR4_REGISTER;
    *reg_pointer = timer3Ch4Duty;

    //Enable the Preload register for Timer 3 channel 4 by setting the OC4PE bit in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM3_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 | TIM_CCMR24_OCPE;


    //Enable the TIM3 channel 3 & 4 by setting the CC3E bit in the CCER register
    reg_pointer = (volatile uint32_t *)TIM3_CCER_REGISTER;
    *reg_pointer = *reg_pointer | TIM3_CCER_CC3E | TIM3_CCER_CC4E;

    //Enable the timer subsystem by setting the CEN bit in TIM3_CR1
    reg_pointer = (volatile uint32_t *)TIM3_CR1_REGISTER;
    *reg_pointer = *reg_pointer | TIM_CR1_CEN;
}
//Servo PWM
void initTimer4Ch4AsPWM(void)
{
        volatile uint32_t * reg_pointer;
        volatile uint16_t * reg_pointer_16;
    uint32_t prescalerValue2;
    uint32_t autoreloadValue;

    //50Hz
    prescalerValue2 = 89;
    autoreloadValue = 19999;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

    //clear the update event flag in the status register TIM4_SR
    reg_pointer = (volatile uint32_t *)TIM4_SR_REGISTER;
    *reg_pointer = 0;

    //Upload the pre-scale value to TIM4_PSC
    reg_pointer = (volatile uint32_t *)TIM4_PSC_REGISTER;
    *reg_pointer = prescalerValue2;

    //Set the wanted period value to the autoreload register TIM4_ARR
    reg_pointer = (volatile uint32_t *)TIM4_ARR_REGISTER;
    *reg_pointer = autoreloadValue;

    //Select PWM Mode 1 for Timer 4 channel 4 by writing 110 to the OC2M bit fields in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM4_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 | TIM_CCMR24_OC2M_2 | TIM_CCMR24_OC2M_1;

    //Set channel 4 of Timer 4 to an output by clearing the CC4S bits in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM4_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 & (~TIM_CCMR24_CC4S);

    //Set the compare value in CCR4
    reg_pointer = (volatile uint32_t *)TIM4_CCR4_REGISTER;
    *reg_pointer = timer4Ch4Duty;

    //Enable the Preload register for Timer 4 channel 4 by setting the OC4PE bit in the CCMR2 register
    reg_pointer_16 = (volatile uint16_t *)TIM4_CAPTURE_COMPARE_MODE_2_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 | TIM_CCMR24_OCPE;

    //Enable the TIM4 channel 4 by setting the CC4E bits in the CCER register
    reg_pointer = (volatile uint32_t *)TIM4_CCER_REGISTER;
    *reg_pointer = *reg_pointer | TIM_CCER_CC4E;

    //Enable the timer subsystem by setting the CEN bit in TIM4_CR1
    reg_pointer = (volatile uint32_t *)TIM4_CR1_REGISTER;
    *reg_pointer = *reg_pointer | TIM_CR1_CEN;
}

uint32_t getTime_ms( void )
{
    //get function for timer7_ms
    return timer7_ms;
}

uint32_t getTime_100us( void )
{
    //get function for timer7_ms
    return timer7_100us;
}
//Global Timer
void initTimer7AsTimeBase100us( void )
{
    volatile uint16_t * reg_pointer_16;
    
    uint32_t prescalerValue2;
    uint32_t autoreloadValue;

    prescalerValue2 = 8;
    autoreloadValue = 999;
    /* Enable Clock*/
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM7, ENABLE);
 
    reg_pointer_16 = (volatile uint16_t *)TIM7_CR1_REGISTER;
    *reg_pointer_16 = 0;
 
    /* Prescaler and auto-reload: 90 MHz / (8+1) / (999+1) = 10 kHz */
    reg_pointer_16 = (volatile uint16_t *)TIM7_PSC_REGISTER;
    *reg_pointer_16 = prescalerValue2;
    reg_pointer_16 = (volatile uint16_t *)TIM7_ARR_REGISTER;
    *reg_pointer_16 = autoreloadValue;
 
    reg_pointer_16 = (volatile uint16_t *)TIM7_SR_REGISTER;
    *reg_pointer_16 = 0;
 
    reg_pointer_16 = (volatile uint16_t *)TIM7_INTERRUPT_ENABLE_REGISTER;
    *reg_pointer_16 = TIM_UPDATE_INTERRUPT_ENABLE;
 
    enableNVIC_Timer7();
 
    reg_pointer_16 = (volatile uint16_t *)TIM7_CR1_REGISTER;
    *reg_pointer_16 = *reg_pointer_16 | TIM_CR1_CEN;
}

uint8_t checkAndClearControlTick( void )
{
    if (controlTick)
    {
        controlTick = 0;
        return 1;
    }
    return 0;
}

void setTimer3Ch3Duty( uint32_t duty )
{
    volatile uint32_t * reg_pointer;

    timer3Ch3Duty = duty;
    reg_pointer = (volatile uint32_t *)TIM3_CCR3_REGISTER;
    *reg_pointer = timer3Ch3Duty;   // takes effect next period (preload)
}


uint32_t getTimer3Ch3Duty( void )
{
    return timer3Ch3Duty;
}

void setTimer3Ch4Duty( uint32_t duty )
{
    volatile uint32_t * reg_pointer;

    timer3Ch4Duty = duty;
    reg_pointer = (volatile uint32_t *)TIM3_CCR4_REGISTER;
    *reg_pointer = timer3Ch4Duty;   // takes effect next period (preload)
}


uint32_t getTimer3Ch4Duty( void )
{
    return timer3Ch4Duty;
}

void setTimer4Ch4Duty( uint32_t duty )
{
    volatile uint32_t * reg_pointer;

    timer4Ch4Duty = duty;
    reg_pointer = (volatile uint32_t *)TIM4_CCR4_REGISTER;
    *reg_pointer = timer4Ch4Duty;   // takes effect next period (preload)
}


uint32_t getTimer4Ch4Duty( void )
{
    return timer4Ch4Duty;
}


/* Interrupt Handler----------------------------------------------------------*/
void TIM7_IRQHandler(void)
{
    volatile uint16_t * reg_pointer_16_sr;
    volatile uint16_t * reg_pointer_16_dier;
    reg_pointer_16_sr = (volatile uint16_t *)TIM7_SR_REGISTER;
    reg_pointer_16_dier = (volatile uint16_t *)TIM7_INTERRUPT_ENABLE_REGISTER;
    //check if Overflow triggered the interrupt
    if (( (*reg_pointer_16_sr & TIM_UIF) >0) && ( (*reg_pointer_16_dier & TIM_UPDATE_INTERRUPT_ENABLE) >0))
    {
        //clear interrupt
        *reg_pointer_16_sr = ~((uint16_t)TIM_UIF);
        //perform action: count one 100us
        timer7_100us++;
        counter++;
        if(counter >=10)
        {
            counter = 0;
            controlTick = 1;
            timer7_ms++;
        }
    }
}

//EOF