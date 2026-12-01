/**
  ******************************************************************************
  * @file    nucleo_led.c 
  * @author  
  * @version 
  * @date    
  * @brief   Controls the LED's on the nucleo board
  ******************************************************************************
  */
  
#include "stm32f446xx_gpio_mort.h"
#include "nucleo_led.h"

void SlideBinLEDOn(int bin)
{
    //Bin1 -> PE2 etc.
    int slidebinled;
    if(bin >= 2)
    {
        slidebinled = bin + 2;
    }
    else 
    {

        slidebinled = bin + 1;
    }
    setGPIOEPin(slidebinled);
}

void SlideBinLEDOff(int bin)
{
    //Bin1 -> PE2 etc.
    int slidebinled;
    if(bin >= 2)
    {
        slidebinled = bin + 2;
    }
    else 
    {

        slidebinled = bin + 1;
    }
    clearGPIOEPin(slidebinled);
}

void ButtonLEDOn(void)
{
    //PE10
    setGPIOEPin(10);
}

void ButtonLEDOff(void)
{
    //PE10
    clearGPIOEPin(10);
}

void JoystickLEDOn(void)
{
    //PE12
    setGPIOEPin(12);
}

void JoystickLEDOff(void)
{
    //PE12
    clearGPIOEPin(12);
}

void SpinItLEDOn(void)
{
    //PE14
    setGPIOEPin(14);
}

void SpinItLEDOff(void)
{
    //PE14
    clearGPIOEPin(14);
}

void SlideItLEDOn(void)
{
    //PE15
    setGPIOEPin(15);
}

void SlideItLEDOff(void)
{
    //PE15
    clearGPIOEPin(15);
}

void GameOverLEDOn(void)
{
    //PB15
    setGPIOB15();
}

void GameOverLEDOff(void)
{
    //PB15
    clearGPIOB15();
}

void ErrorStateLEDOn(void)
{
    //PB15
    setGPIOB13();
}

void ErrorStateLEDOff(void)
{
    //PB15
    clearGPIOB13();
}

void allLEDsOff(void)
{
    for(int i=1 ; i<6;i++)
    {
        SlideBinLEDOff(i);
    }
    
    GameOverLEDOff();
    ButtonLEDOff();
    SpinItLEDOff();
    SlideItLEDOff();
    JoystickLEDOff();
}
