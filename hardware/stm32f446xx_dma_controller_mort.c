/**
  ******************************************************************************
  * @file    stm32f446xx_dma_controller_mort.c 
  * @author  YOURNAME
  * @version 
  * @date    
  * @brief   Controls STM32F446ze Direct Memory Address
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "stm32f446xx_dma_controller_mort.h"
#include "stm32f446xx_rcc_mort.h"



/* MACRO definitions----------------------------------------------------------*/
//REGISTER ADDRESSES:

#define DMA2_BASE_ADDRESS DMA2_BASE_MORT
#define DMA2_LISR_REGISTER (DMA2_BASE_ADDRESS + 0x00)
#define DMA2_HISR_REGISTER (DMA2_BASE_ADDRESS + 0x04)
#define DMA2_LIFCR_REGISTER (DMA2_BASE_ADDRESS + 0x08)
#define DMA2_HIFCR_REGISTER (DMA2_BASE_ADDRESS + 0x0C)
#define DMA2_S0CR_REGISTER (DMA2_BASE_ADDRESS + 0x10)
#define DMA2_S0NDTR_REGISTER (DMA2_BASE_ADDRESS + 0x14)
#define DMA2_S0PAR_REGISTER (DMA2_BASE_ADDRESS + 0x18)
#define DMA2_S0M0AR_REGISTER (DMA2_BASE_ADDRESS + 0x1C)
#define DMA2_S0m1AR_REGISTER (DMA2_BASE_ADDRESS + 0x20)
#define DMA2_S0FCR_REGISTER (DMA2_BASE_ADDRESS + 0x24)

#define ADC_3_BASE_ADDRESS ADC3_BASE_MORT
#define ADC_3_DR_REGISTER (ADC_3_BASE_ADDRESS + 0x4C)


// FLAGS:
#define DMA_SxCR_CHANNEL_2_SELECT (((uint32_t)2)<<25)
#define DMA_SxCR_MSIZE_HALF_WORD  (((uint32_t)1)<<13)
#define DMA_SxCR_PSIZE_HALF_WORD  (((uint32_t)1)<<11)
#define DMA_SxCR_MINC_INCREMENT   (((uint32_t)1)<<10)
#define DMA_SxCR_CIRC_ENABLE      (((uint32_t)1)<<8)
#define DMA_SxCR_DIR_PERTOMEM     (0)
#define DMA_SxCR_STREAM_ENABLE    (1)


/* Module Variables----------------------------------------------------------*/

/* Global Variables----------------------------------------------------------*/

uint16_t dma_value_single_port;

/* Functions----------------------------------------------------------*/

void initDMAForADC3SinglePort(void){

  uint32_t * reg_pointer;

  // enable clock
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);

  // configure stream 0 to use ADC3
  reg_pointer = (uint32_t *) DMA2_S0CR_REGISTER;
  *reg_pointer = *reg_pointer | (DMA_SxCR_CHANNEL_2_SELECT | DMA_SxCR_MSIZE_HALF_WORD | 
                                 DMA_SxCR_PSIZE_HALF_WORD | DMA_SxCR_MINC_INCREMENT | 
                                 DMA_SxCR_DIR_PERTOMEM | DMA_SxCR_CIRC_ENABLE);

  // transfer 1 data register from 1 channel
  reg_pointer = (uint32_t *) DMA2_S0NDTR_REGISTER;
  *reg_pointer = 1;

  // transfer from ADC 3
  reg_pointer = (uint32_t *) DMA2_S0PAR_REGISTER;
  *reg_pointer = ADC_3_DR_REGISTER;

  // transfer to the storage buffer for single port
  reg_pointer = (uint32_t *) DMA2_S0M0AR_REGISTER;
  *reg_pointer = (uint32_t)&dma_value_single_port;

}

// enabling DMA for the ADC
void enableDMAForADC3(void){

  uint32_t* reg_pointer;
  reg_pointer = (uint32_t*)DMA2_S0CR_REGISTER;
  *reg_pointer = *reg_pointer | DMA_SxCR_STREAM_ENABLE;

}

// returns the single channel DMA value
uint16_t returnADC3ValueSingleChannel(void){

  return dma_value_single_port;

}

/* Interrupt Handler----------------------------------------------------------*/



//EOF