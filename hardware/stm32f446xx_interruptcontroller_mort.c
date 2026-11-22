/**
  ******************************************************************************
  * @file    stm32f446xx_interruptcontroller_mort.c 
  * @author  YOURNAME
  * @version 
  * @date    
  * @brief   Controls STM32F446ze NVIC access and interrupt control
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "stm32f446xx_interruptcontroller_mort.h"
#include "stm32f446xx_gpio_mort.h"
#include "stm32f446xx_rcc_mort.h"
#include "stm32f446xx_timer_mort.h"
#include "stm32f446xx_usart3_mort.h"
#include "os/encoder.h"

/* MACRO definitions----------------------------------------------------------*/

//REGISTER ADDRESSES:
#define SYSTEM_CONTROL_BASE_ADDRESS (0xE000E000)
#define NVIC_BASE_ADDRESS (SYSTEM_CONTROL_BASE_ADDRESS + 0x100)
#define NVIC_INTERRUPT_SET_ENABLE_REGISTER_0_31 (NVIC_BASE_ADDRESS)
#define NVIC_INTERRUPT_SET_ENABLE_REGISTER_32_63 (NVIC_BASE_ADDRESS+0x4)

#define EXTERNAL_INTERRUPT_CONTROLLER_BASE_ADDRESS ((uint32_t)(0x40013C00))
#define EXTERNAL_INTERRUPT_CONTROLLER_MASK_REGISTER (EXTERNAL_INTERRUPT_CONTROLLER_BASE_ADDRESS)
#define EXTERNAL_INTERRUPT_CONTROLLER_RTSR             (EXTERNAL_INTERRUPT_CONTROLLER_BASE_ADDRESS + 0x08)
#define EXTERNAL_INTERRUPT_CONTROLLER_FTSR             (EXTERNAL_INTERRUPT_CONTROLLER_BASE_ADDRESS + 0x0C)
#define EXTERNAL_INTERRUPT_CONTROLLER_PENDING_REGISTER (EXTERNAL_INTERRUPT_CONTROLLER_BASE_ADDRESS + 0x14)
#define EXTERNAL_INTERRUPT_CONTROLLER_MASK_REGISTER_EXTI10 ((uint32_t)0x400)
#define EXTERNAL_INTERRUPT_CONTROLLER_MASK_REGISTER_EXTI11 ((uint32_t)0x800)
#define EXTERNAL_INTERRUPT_CONTROLLER_RTSR_EXTI10          ((uint32_t)0x400)
#define EXTERNAL_INTERRUPT_CONTROLLER_RTSR_EXTI11          ((uint32_t)0x800)
#define EXTERNAL_INTERRUPT_CONTROLLER_FTSR_EXTI10          ((uint32_t)0x400)
#define EXTERNAL_INTERRUPT_CONTROLLER_FTSR_EXTI11          ((uint32_t)0x800)
#define EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI10       ((uint32_t)0x400)
#define EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI11       ((uint32_t)0x800)

#define SYSCFG_BASE_ADDRESS                          ((uint32_t)0x40013800)
#define SYSCFG_EXTERNAL_INTERRUPT_REGISTER_3 (SYSCFG_BASE_ADDRESS + 0x10)
#define SYSCFG_EXTERNAL_INTERRUPT_10_BITS  ((uint32_t)0x0F00)  
#define SYSCFG_EXTERNAL_INTERRUPT_10_PORTC ((uint32_t)0x0200)  
#define SYSCFG_EXTERNAL_INTERRUPT_11_BITS  ((uint32_t)0xF000) 
#define SYSCFG_EXTERNAL_INTERRUPT_11_PORTC ((uint32_t)0x2000)

#define EXTI15_10_INTERRUPT_BIT (0x00000100)
#define TIM7_INTERRUPT_BIT (0x00800000)



// FLAGS:

/* function definitions-------------------------------------------------------*/
void enableNVIC_Timer7(void)
{
    volatile uint32_t * reg_pointer_32;
    reg_pointer_32 = (volatile uint32_t *)NVIC_INTERRUPT_SET_ENABLE_REGISTER_32_63;
    *reg_pointer_32 = TIM7_INTERRUPT_BIT;
}

void enableEXTI10_11OnPortC(void)
{
  volatile uint32_t * reg_pointer_32;
  /*Init PC6, PC10, PC11 as floating inputs*/
  initGpioC10C11AsInput();

  /* Enable SYSCFG clock */
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

  /*map EXTI10 and EXTI11 to port C*/
  reg_pointer_32 = (volatile uint32_t *)SYSCFG_EXTERNAL_INTERRUPT_REGISTER_3;
  *reg_pointer_32 = *reg_pointer_32 & ~(SYSCFG_EXTERNAL_INTERRUPT_10_BITS | SYSCFG_EXTERNAL_INTERRUPT_11_BITS);
  *reg_pointer_32 = *reg_pointer_32 | SYSCFG_EXTERNAL_INTERRUPT_10_PORTC | SYSCFG_EXTERNAL_INTERRUPT_11_PORTC;

  /*trigger on rising edge*/
  reg_pointer_32 = (volatile uint32_t *)EXTERNAL_INTERRUPT_CONTROLLER_RTSR;
  *reg_pointer_32 = *reg_pointer_32 | EXTERNAL_INTERRUPT_CONTROLLER_RTSR_EXTI10 | EXTERNAL_INTERRUPT_CONTROLLER_RTSR_EXTI11;

  /*trigger on falling edge*/
  reg_pointer_32 = (volatile uint32_t *)EXTERNAL_INTERRUPT_CONTROLLER_FTSR;
  *reg_pointer_32 = *reg_pointer_32 | EXTERNAL_INTERRUPT_CONTROLLER_FTSR_EXTI10 | EXTERNAL_INTERRUPT_CONTROLLER_FTSR_EXTI11;

  /*clear any old pending flags*/
  reg_pointer_32 = (volatile uint32_t *)EXTERNAL_INTERRUPT_CONTROLLER_PENDING_REGISTER;
  *reg_pointer_32 = EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI10 | EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI11;

  /*un-mask EXTI10 and EXTI11*/
  reg_pointer_32 = (volatile uint32_t *)EXTERNAL_INTERRUPT_CONTROLLER_MASK_REGISTER;
  *reg_pointer_32 = *reg_pointer_32 | EXTERNAL_INTERRUPT_CONTROLLER_MASK_REGISTER_EXTI10 | EXTERNAL_INTERRUPT_CONTROLLER_MASK_REGISTER_EXTI11;

  /* set the NVIC to respond to EXTI15_10 */
  reg_pointer_32 = (volatile uint32_t *)NVIC_INTERRUPT_SET_ENABLE_REGISTER_32_63;
  *reg_pointer_32 = EXTI15_10_INTERRUPT_BIT;
}

/* Interrupt Handler----------------------------------------------------------*/
void EXTI15_10_IRQHandler(void)
{
  volatile uint32_t * reg_pointer_pr;

  reg_pointer_pr  = (volatile uint32_t *)EXTERNAL_INTERRUPT_CONTROLLER_PENDING_REGISTER;

  if ((*reg_pointer_pr & EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI10)>0)
  {
    //clear the interrupt:
    *reg_pointer_pr = EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI10;
    //EncoderA
    //check encoder
    PC10encoderCount();    
  }

  if ((*reg_pointer_pr & EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI11)>0)
  {
    //clear the interrupt:
    *reg_pointer_pr = EXTERNAL_INTERRUPT_CONTROLLER_PENDING_EXTI11;
    //Encoder B
    //check encoder
    PC11encoderCount(); 
  }

}

//EOF