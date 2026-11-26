#ifndef __NUCLEO_LED_H_
#define __NUCLEO_LED_H_



/* Includes ------------------------------------------------------------------*/


/* Macros for Everyone--------------------------------------------------------*/

/*Function definitions---------------------------------------------------------*/

void SlideBinLEDOn(int randon_bin);
void SlideBinLEDOff(int randon_bin);
void ButtonLEDOn(void);
void ButtonLEDOff(void);
void JoystickLEDOn(void);
void JoystickLEDOff(void);
void SpinItLEDOn(void);
void SpinItLEDOff(void);
void SlideItLEDOn(void);
void SlideItLEDOff(void);
void GameOverLEDOn(void);
void GameOverLEDOff(void);
void ErrorStateLEDOn(void);
void ErrorStateLEDOff(void);
void allLEDsOff(void);

#endif /*__NUCLEO_LED_H */