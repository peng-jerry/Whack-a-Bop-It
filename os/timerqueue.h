#ifndef __TIMERQUEUE_H_
#define __TIMERQUEUE_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Macros --------------------------------------------------------------------*/
#define MAX_TIMER_LIST_SIZE 10
#define ACTION_TIMER 1
#define ERROR_TIMER 2
#define COUNTDOWN_TIMER 3
#define GAME_TIMER 4
#define END_SEQUENCE_TIMER 5
#define WELCOMING_TIMER 6
#define SLIDE_TIMER 7
#define SPIN_TIMER 8


/* Timer object --------------------------------------------------------------*/
typedef struct boptimer_o
{
    uint16_t timername;
    uint32_t timeouttime;     // duration in ms
    uint32_t timestarttime;   // getTime_ms() when started
} boptimer_o;

/* Timer list object ---------------------------------------------------------*/
typedef struct boptimerlist_o
{
    boptimer_o list[MAX_TIMER_LIST_SIZE];
    uint8_t     sizeoflist;
} boptimerlist_o;

extern boptimerlist_o boptimerlist;

/* Function declarations -----------------------------------------------------*/
void initBopTimerList( void );
void insertBopTimerToList( uint16_t timername, uint32_t timeouttime, uint32_t timestarttime );
void deleteBopTimerFromList( uint16_t index );
void clearBopTimerList( void );
uint32_t getBopTimerStartTime( uint16_t index );
uint32_t getBopTimerOutTime( uint16_t index );
void deleteActionTimer();

#endif /*__TIMERQUEUE_H_ */

