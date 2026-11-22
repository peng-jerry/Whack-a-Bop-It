/**
  ******************************************************************************
  * @file    encoder.c 
  * @author  YOURNAME
  * @version 
  * @date    
  * @brief   
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "encoder.h"
#include "stm32f446xx_gpio_mort.h"
#include "stm32f446xx_timer_mort.h"

/* MACRO definitions----------------------------------------------------------*/
static volatile int32_t  encoderCount   = 0;
static volatile int8_t   encoderLastDir = 0;
static volatile uint32_t encoderPeriod  = 0;
static volatile uint32_t encoderLast    = 0;
static uint32_t encodertime;

//get current Encoder Count
int32_t getEncoderCount( void )
{
   return encoderCount;
}

//get encoder Period from last encoder interrupt to current
uint32_t getEncoderPeriod( void )
{
   return encoderPeriod;
}

//get last encoder interrupt time
uint32_t getEncoderLastEdge( void )
{
   return encoderLast;
}

//get last direction of Encoder
int8_t getEncoderLastDir( void )
{
   return encoderLastDir;
}

//reset encoderCount
void resetEncoderCount( void )
{
   encoderCount = 0;
}

//PC10 Interrupt Function
//adds or subtracts from encoder Count (determines position)
//determines direction of motor spin based off of Encoder A & B interrupts
//finds time between interrupts for getting current velocity
void PC10encoderCount(void)
{

  if (checkGPIOC10() > 0)  // A HIGH
  {
      if (checkGPIOC11()>0) // B HIGH
      {
          encoderCount--; 
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = -1;
          //CW
      }
      else //B LOW
      {
          encoderCount++; 
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = 1; 
          //CCW
      }
  }
      
  else //A LOW
  {
      if (checkGPIOC11() > 0) //B HIGH                
      {
          encoderCount++;
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = 1;
          //CW
      }
      else  //B LOW                      
      {
          encoderCount--;
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = -1;
          //CCW
      }
  }
  encodertime = getTime_100us();
  encoderPeriod = encodertime - encoderLast;
  encoderLast = encodertime;

}

//PC11 Interrupt Function
//adds or subtracts from encoder Count (determines position)
//determines direction of motor spin based off of Encoder A & B interrupts
//finds time between interrupts for getting current velocity
void PC11encoderCount(void)
{
  //++ = CCW
  //-- = CW
  if (checkGPIOC11() > 0)  // B HIGH
  {
      if (checkGPIOC10()>0) //A HIGH
      {
          encoderCount++; 
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = 1;
      }
      else //A LOW
      {
          encoderCount--; 
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = -1; 
      }
  }
      
  else //B LOW
  {
      if (checkGPIOC10() > 0) //A HIGH             
      {
          encoderCount--;
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = -1;
      }
      else //A LOW                             
      {
          encoderCount++;
          //printfUSART3("Encoder Count = %d \n", encoderCount);
          encoderLastDir = 1;
      }
  }
  encodertime = getTime_100us();
  encoderPeriod = encodertime - encoderLast;
  encoderLast = encodertime;
}