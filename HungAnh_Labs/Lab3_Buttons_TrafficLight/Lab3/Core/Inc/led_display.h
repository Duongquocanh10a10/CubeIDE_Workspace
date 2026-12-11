#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

#include "main.h"

/* Output Buffer for 4 Seven-Segment LEDs */
extern int led_buffer[4];

/* Seven-Segment Display Driver Functions */
void display7SEG(int num);
void update7SEG(int index);
void updateClockBuffer(int val_road1, int val_road2);
void scan7SEG_Driver(void);

/* Traffic Light LED Driver Functions */
void turnOffAllTrafficLights(void);
void setTrafficLightRoad1(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green);
void setTrafficLightRoad2(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green);

/* 2Hz Blinking Functions for Modes 2, 3, 4 (Exercise 6) */
void blinkRedLEDs(void);
void blinkAmberLEDs(void);
void blinkGreenLEDs(void);

#endif /* INC_LED_DISPLAY_H_ */
