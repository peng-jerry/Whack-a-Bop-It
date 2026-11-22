/**
  ******************************************************************************
  * @file    stm32f446xx_adc_mort.c 
  * @author  YOURNAME
  * @version 
  * @date    
  * @brief   Controls STM32F446ze ADC
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "stm32f446xx_adc_mort.h"
#include "stm32f446xx_gpio_mort.h"
#include "stm32f446xx_dma_controller_mort.h"
#include "stm32f446xx_rcc_mort.h"




/* MACRO definitions----------------------------------------------------------*/

//REGISTER ADDRESSES
#define ADC_3_BASE_ADDRESS ADC3_BASE_MORT
#define ADC_1_BASE_ADDRESS ADC1_BASE_MORT
#define ADC_COMMON_BASE_ADDRESS (ADC_1_BASE_ADDRESS + 0x300)
#define ADC_3_SR_REGISTER (ADC_3_BASE_ADDRESS + 0x00)
#define ADC_3_CR1_REGISTER (ADC_3_BASE_ADDRESS + 0x04)
#define ADC_3_CR2_REGISTER (ADC_3_BASE_ADDRESS + 0x08)
#define ADC_3_SMPR1_REGISTER (ADC_3_BASE_ADDRESS + 0x0C)
#define ADC_3_SMPR2_REGISTER (ADC_3_BASE_ADDRESS + 0x10)
#define ADC_3_SQR1_REGISTER (ADC_3_BASE_ADDRESS + 0x2C)
#define ADC_3_SQR2_REGISTER (ADC_3_BASE_ADDRESS + 0x30)
#define ADC_3_SQR3_REGISTER (ADC_3_BASE_ADDRESS + 0x34)
#define ADC_3_DR_REGISTER (ADC_3_BASE_ADDRESS + 0x4C)
#define ADC_COMMON_CSR_REGISTER (ADC_COMMON_BASE_ADDRESS + 0x00)
#define ADC_COMMON_CCR_REGISTER (ADC_COMMON_BASE_ADDRESS + 0x04)


//FLAGS: 
#define ADC_PRESCALER_4 (0b01 << 16)
#define ADC_EOCS (0b01 << 10)
#define ADC_CONT (0b10)
#define ADC_DDS (0b01 << 9)
#define ADC_DMA (0b01 << 8)
#define ADC_1_CONVERSIONS (0b1111 << 20)
#define ADC_SQ1 (0x00)
#define ADC_CHANNEL_5_MORT2 (0b101)
#define ADC_SMP_5_MX (0b111 << 15)
#define ADC_ADON (0b01)
#define ADC_SWSTART (0b01 << 30)

#define ADC_SCAN (0b01 << 8)
#define ADC_3_CONVERSIONS (0b10 << 20)
#define ADC_SQ2 (5)
#define ADC_SQ3 (10)
#define ADC_CHANNEL_6_MORT2 (0b110)
#define ADC_CHANNEL_7_MORT2 (0b111)
#define ADC_SMP_6_MX (0b111 << 18)
#define ADC_SMP_7_MX (0b111 << 21)




/* Module Variables----------------------------------------------------------*/


/* Global Variables----------------------------------------------------------*/


/* Functions----------------------------------------------------------*/

void initADC3_5_With_DMA(void){
  uint32_t * reg_pointer;

  // initialize adc values
  //adcvalues[0] = 0;
  //adcindex = 0;
  //adcnewvalue = 0;

  // turn on adc3 bus clock
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC3, ENABLE);

  // initialize gpio 7 as analog
  initGpioF7AsAnalog();

  // init DMA
  initDMAForADC3SinglePort();
  enableDMAForADC3();

  // set up clock prescaler
  reg_pointer = (uint32_t *)ADC_COMMON_CCR_REGISTER;
  *reg_pointer = *reg_pointer | ADC_PRESCALER_4;

  // clear status register
  reg_pointer = (uint32_t *)ADC_3_SR_REGISTER;
  *reg_pointer = 0;

  // configure ADC 12 bit resolution with no interrupt
  reg_pointer = (uint32_t *)ADC_3_CR1_REGISTER;
  *reg_pointer = 0;

  // configure external trigger disabled, right data alignment, DMA
  reg_pointer = (uint32_t *)ADC_3_CR2_REGISTER;
  *reg_pointer = *reg_pointer | (ADC_EOCS | ADC_CONT | ADC_DDS | ADC_DMA);

  // configure 1 conversion
  reg_pointer = (uint32_t *)ADC_3_SQR1_REGISTER;
  *reg_pointer = *reg_pointer &~ ADC_1_CONVERSIONS;

  // configure the sequence of conversion for the ACD
  reg_pointer = (uint32_t *)ADC_3_SQR3_REGISTER;
  *reg_pointer = *reg_pointer | (ADC_CHANNEL_5_MORT2<<ADC_SQ1);

  // configure channel 5 to max sampling times 480 cycles
  reg_pointer = (uint32_t *)ADC_3_SMPR2_REGISTER;
  *reg_pointer = *reg_pointer | ADC_SMP_5_MX;

  // enable ADC 3
  reg_pointer = (uint32_t *)ADC_3_CR2_REGISTER;
  *reg_pointer = *reg_pointer | ADC_ADON;
}

void startADCConversion(void){
  uint32_t * reg_pointer;

  reg_pointer = (uint32_t *) ADC_3_SR_REGISTER;
  *reg_pointer = 0;

  reg_pointer = (uint32_t *) ADC_3_CR2_REGISTER;
  *reg_pointer = *reg_pointer | ADC_SWSTART;
}


/* Interrupt Handler----------------------------------------------------------*/



//EOF