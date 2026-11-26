#ifndef __SERVICES_H_
#define __SERVICES_H_


/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "events.h" 

/* Function declarations -----------------------------------------------------*/
void serviceBopEventQueue( void );
void randomizecue( void);
void checkAction( void);
void attract(void);

extern uint8_t random_cue;
extern uint8_t random_bin;
extern uint8_t slide_settle;
extern uint8_t spin_settle;

#endif /*__SERVICES_H_ */