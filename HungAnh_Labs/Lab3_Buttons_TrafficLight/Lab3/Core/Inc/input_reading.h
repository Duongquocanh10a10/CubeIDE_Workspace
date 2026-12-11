#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

#include "main.h"

/* ==========================================================================
 * EXERCISE 5: 3 BUTTONS DEBOUNCING & READING
 *   - Button index 0: Mode selection button (Mode 1 -> 2 -> 3 -> 4 -> 1)
 *   - Button index 1: Increase duration value (1..99)
 *   - Button index 2: Set/Confirm chosen value
 * ========================================================================== */
#define NO_OF_BUTTONS       3

#define BTN_MODE            0
#define BTN_MODIFY          1
#define BTN_SET             2

void button_reading(void);
unsigned char is_button_pressed(unsigned char index);
unsigned char is_button_pressed_1s(unsigned char index);

#endif /* INC_INPUT_READING_H_ */
