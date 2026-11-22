#ifndef __SERVICES_H_
#define __SERVICES_H_


/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "events.h" 

/* Function declarations -----------------------------------------------------*/
void serviceBopEventQueue( void );
void randomizecue( void);
void checkAction( void);

extern uint8_t random_cue;
extern uint8_t random_bin;

#endif /*__SERVICES_H_ */