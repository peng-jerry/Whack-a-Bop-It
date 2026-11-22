/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PID_H_
#define __PID_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>


/* Macros --------------------------------------------------------------------*/
//event types
typedef enum
{
    MOVE_0,
    MOVE_180,
} MotorState_t;

/* Function declarations -----------------------------------------------------*/
void MotorStep(void);
void ServoStep(void);
float convertCounttoDeg(int32_t count);
float PID(float e, float v);
float getVel();

extern int reference;



#endif /*__PID_H_*/