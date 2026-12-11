#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

#include "main.h"

extern int led_buffer[4];

void clearAllTrafficLeds(void);
void setTrafficLedRoad1(int red, int amber, int green);
void setTrafficLedRoad2(int red, int amber, int green);
void toggleRedLeds(void);
void toggleAmberLeds(void);
void toggleGreenLeds(void);

void updateClockBuffer(int val_road1, int val_road2);
void update7SEG(int index);

#endif /* INC_LED_DISPLAY_H_ */
