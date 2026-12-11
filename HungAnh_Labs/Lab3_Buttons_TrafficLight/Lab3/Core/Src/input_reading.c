#include "main.h"
#include "input_reading.h"
#include "timer.h"

/* Timer interrupt duration is TIMER_CYCLE ms (default 10ms),
 * so to pass 1 second (1000ms), we need (1000 / TIMER_CYCLE) interrupts. */
#define DURATION_FOR_AUTO_INCREASING    (1000 / TIMER_CYCLE)

#define BUTTON_IS_PRESSED               GPIO_PIN_RESET
#define BUTTON_IS_RELEASED              GPIO_PIN_SET

/* The buffer that the final result is stored after debouncing */
static GPIO_PinState buttonBuffer[NO_OF_BUTTONS] = {
    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED
};

/* Two buffers for N=2 (or 3-stage) debouncing */
static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS] = {
    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED
};
static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS] = {
    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED
};

/* Flag for a button pressed more than 1 second */
static uint8_t flagForButtonPress1s[NO_OF_BUTTONS] = {0, 0, 0};

/* Counter for detecting button held for more than 1 second */
static uint16_t counterForButtonPress1s[NO_OF_BUTTONS] = {0, 0, 0};

/* Hardware port & pin mapping for the 3 buttons */
static GPIO_TypeDef* buttonPort[NO_OF_BUTTONS] = {
    BUTTON_1_GPIO_Port,
    BUTTON_2_GPIO_Port,
    BUTTON_3_GPIO_Port
};

static uint16_t buttonPin[NO_OF_BUTTONS] = {
    BUTTON_1_Pin,
    BUTTON_2_Pin,
    BUTTON_3_Pin
};

void button_reading(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];
        debounceButtonBuffer1[i] = HAL_GPIO_ReadPin(buttonPort[i], buttonPin[i]);

        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i]) {
            buttonBuffer[i] = debounceButtonBuffer1[i];

            if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
                /* If a button is pressed, start counting up to 1 second */
                if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
                    counterForButtonPress1s[i]++;
                } else {
                    /* The flag is turned on when 1 second has passed */
                    flagForButtonPress1s[i] = 1;
                }
            } else {
                counterForButtonPress1s[i] = 0;
                flagForButtonPress1s[i] = 0;
            }
        }
    }
}

unsigned char is_button_pressed(unsigned char index) {
    if (index >= NO_OF_BUTTONS) return 0;
    return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}

unsigned char is_button_pressed_1s(unsigned char index) {
    if (index >= NO_OF_BUTTONS) return 0xff;
    return (flagForButtonPress1s[index] == 1);
}
