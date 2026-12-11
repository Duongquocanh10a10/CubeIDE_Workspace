#include "main.h"
#include "led_display.h"
#include "timer.h"

#define LED_ON      GPIO_PIN_RESET
#define LED_OFF     GPIO_PIN_SET

/* Output Buffer storing 4 digits for the 4 Seven-Segment LEDs */
int led_buffer[4] = {0, 3, 0, 5};
static int index_7seg = 0;

/* 7-Segment Common Anode lookup table (0 = ON, 1 = OFF)
 * Bit order: g f e d c b a */
static const uint8_t seg7_code[10] = {
    0x40, /* 0: 100 0000 */
    0x79, /* 1: 111 1001 */
    0x24, /* 2: 010 0100 */
    0x30, /* 3: 011 0000 */
    0x19, /* 4: 001 1001 */
    0x12, /* 5: 001 0010 */
    0x02, /* 6: 000 0010 */
    0x78, /* 7: 111 1000 */
    0x00, /* 8: 000 0000 */
    0x10  /* 9: 001 0000 */
};

void display7SEG(int num) {
    if (num < 0 || num > 9) num = 0;
    uint8_t code = seg7_code[num];

    HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void update7SEG(int index) {
    /* Tắt cả 4 chân EN trước khi xuất mã số mới để chống bóng ma (anti-ghosting) */
    HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, LED_OFF);
    HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, LED_OFF);
    HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, LED_OFF);
    HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, LED_OFF);

    switch (index) {
        case 0:
            display7SEG(led_buffer[0]);
            HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, LED_ON);
            break;
        case 1:
            display7SEG(led_buffer[1]);
            HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, LED_ON);
            break;
        case 2:
            display7SEG(led_buffer[2]);
            HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, LED_ON);
            break;
        case 3:
            display7SEG(led_buffer[3]);
            HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, LED_ON);
            break;
        default:
            break;
    }
}

void updateClockBuffer(int val_road1, int val_road2) {
    led_buffer[0] = (val_road1 / 10) % 10;
    led_buffer[1] = val_road1 % 10;
    led_buffer[2] = (val_road2 / 10) % 10;
    led_buffer[3] = val_road2 % 10;
}

/* Quét siêu tốc mỗi 2ms để cả 4 LED 7 đoạn cập nhật liên tục */
void scan7SEG_Driver(void) {
    if (timer_flag[TIMER_7SEG] == 1) {
        setTimer(TIMER_7SEG, 50);
        update7SEG(index_7seg);
        index_7seg = (index_7seg + 1) % 4;
    }
}
void turnOffAllTrafficLights(void) {
    HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, LED_OFF);
    HAL_GPIO_WritePin(AMBER_1_GPIO_Port, AMBER_1_Pin, LED_OFF);
    HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, LED_OFF);

    HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, LED_OFF);
    HAL_GPIO_WritePin(AMBER_2_GPIO_Port, AMBER_2_Pin, LED_OFF);
    HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, LED_OFF);
}

void setTrafficLightRoad1(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green) {
    HAL_GPIO_WritePin(RED_1_GPIO_Port, RED_1_Pin, red);
    HAL_GPIO_WritePin(AMBER_1_GPIO_Port, AMBER_1_Pin, amber);
    HAL_GPIO_WritePin(GREEN_1_GPIO_Port, GREEN_1_Pin, green);
}

void setTrafficLightRoad2(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green) {
    HAL_GPIO_WritePin(RED_2_GPIO_Port, RED_2_Pin, red);
    HAL_GPIO_WritePin(AMBER_2_GPIO_Port, AMBER_2_Pin, amber);
    HAL_GPIO_WritePin(GREEN_2_GPIO_Port, GREEN_2_Pin, green);
}

void blinkRedLEDs(void) {
    if (timer_flag[TIMER_BLINK] == 1) {
        setTimer(TIMER_BLINK, 250);
        HAL_GPIO_TogglePin(RED_1_GPIO_Port, RED_1_Pin);
        HAL_GPIO_TogglePin(RED_2_GPIO_Port, RED_2_Pin);
    }
}

void blinkAmberLEDs(void) {
    if (timer_flag[TIMER_BLINK] == 1) {
        setTimer(TIMER_BLINK, 250);
        HAL_GPIO_TogglePin(AMBER_1_GPIO_Port, AMBER_1_Pin);
        HAL_GPIO_TogglePin(AMBER_2_GPIO_Port, AMBER_2_Pin);
    }
}

void blinkGreenLEDs(void) {
    if (timer_flag[TIMER_BLINK] == 1) {
        setTimer(TIMER_BLINK, 250);
        HAL_GPIO_TogglePin(GREEN_1_GPIO_Port, GREEN_1_Pin);
        HAL_GPIO_TogglePin(GREEN_2_GPIO_Port, GREEN_2_Pin);
    }
}
