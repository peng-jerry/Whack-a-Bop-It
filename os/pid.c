/**
  ******************************************************************************
  * @file    pid.c 
  * @author  YOURNAME
  * @version 
  * @date    
  * @brief   
  ******************************************************************************
  */

/* Includes----------------------------------------------------------*/
#include "pid.h"
#include "stm32f446xx_timer_mort.h"
#include "stm32f446xx_interruptcontroller_mort.h"
#include "stm32f446xx_usart3_mort.h"
#include "encoder.h"
#include "statemachine.h"
#include "timerqueue.h"
#include "services.h"
 
/* MACRO definitions----------------------------------------------------------*/
int reference = 0;
int8_t dir; //only +1/-1
uint32_t duty, period;
int32_t printCounter;

static volatile float position, velocity, error, control;

//convert encoderCount to Degrees
float convertCounttoDeg(int32_t count)
{
    //211.2 counts per rev (16.0 for gearbox)
    float degPerCount = 360.0f / 211.2f / 16.0f;
    return (float)count * degPerCount;
}

//PD control of motor
float PID(float e, float v)
{
    //gives roughly max duty cycle at 180 degrees
    //Kd provides slight damping so the system doesn't overshoot
    float Kp = 0.1f;
    float Kd = 0.005f;
    float u;
    uint32_t minduty = 350;

    u = -Kp*e + Kd*v;
    //ensures duty is always positive, send duty via PWM to motors

    if (u > 0)
    {
        duty = u * 650; 
        if(duty > 650)
        {
            duty = 650;
        }
        setTimer3Ch3Duty(duty + minduty);
        setTimer3Ch4Duty(0); 
        
    }
    else
    {
        duty = -u * 650;
        if(duty > 650)
        {
            duty = 650;
        }

      setTimer3Ch3Duty(0);
      setTimer3Ch4Duty(duty + minduty);
    }
   return duty + minduty;
}

//computes velocity
float getVel()
{
  period = getEncoderPeriod();
  dir = getEncoderLastDir();

  if(period == 0)
    return 0.0f;
  else
    //100us to 1s = 10000x
    velocity = (float)dir*10000.0f*convertCounttoDeg(1) / (float)period; 

  return velocity;
}

//steps forward every 1ms
void MotorStep(void)
{
    position = convertCounttoDeg(getEncoderCount());
    velocity = getVel();
    error = (float)reference - position;
    //motor is off in action state to allow for turning
    if ((((getWABIState() == WELCOMING) && (position > 10.0f || position < -10.0f))|| 
        ((getWABIState() == ACTION_STATE) && (random_cue == 4) && spin_settle == 1)))
        
    {
      control = PID(error, velocity);
    }
   else
   {
      setTimer3Ch3Duty(0); 
      setTimer3Ch4Duty(0); 
      //debugging
      printCounter++;
      if (printCounter >= 100)
      {
        printCounter = 0;
        
        // printfUSART3("deg=%d control: %d\n",
        //          (int)convertCounttoDeg(getEncoderCount()), 
        //          (int)(control));
    }
  
  }
}

//sets servo pos by the game timer
void ServoStep(void)
{
    //get total time and elapsed time to find time left
    //set PWM based off of that
    for (int i = 0; i < boptimerlist.sizeoflist; i++)
    {
        if (boptimerlist.list[i].timername == GAME_TIMER)
        {
            uint32_t total   = getBopTimerOutTime(i);                  
            uint32_t elapsed = getTime_ms() - getBopTimerStartTime(i); 
            if(elapsed > total)
            {
                elapsed = total;
            }
            uint32_t timeleft = total - elapsed;   
            setTimer4Ch4Duty(400 + (timeleft * 2000) / total);
        }
    }
}




