#ifndef __EVENTCHECKER_H_
#define __EVENTCHECKER_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Macros --------------------------------------------------------------------*/
extern uint8_t performed_action;
extern uint8_t spintimerstart;


// event checkers
void timeoutEventCheck( void );

void ButtonPressEventCheck( void );

void WaveEventCheck( void );
void SlideEventCheck( void );
void JoystickEventCheck( void);
void SpinEventCheck( void );

uint8_t getslidebin (void);

void checkAction( void);


#endif /*__EVENTCHECKER_H_ */
