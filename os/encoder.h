#ifndef __ENCODER_H_
#define __ENCODER_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Macros --------------------------------------------------------------------*/


/* Function declarations -----------------------------------------------------*/
void PC10encoderCount(void);
void PC11encoderCount(void);

int32_t  getEncoderCount( void );
uint32_t getEncoderPeriod( void );
uint32_t getEncoderLastEdge( void );
int8_t   getEncoderLastDir( void );
void     resetEncoderCount( void );

#endif /*__ENCODER_H_*/