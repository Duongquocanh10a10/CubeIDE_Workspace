#include "led_display.h"

// Buffer lưu 4 chữ số của 4 LED 7 đoạn (Index 0,1: Đường 1 | Index 2,3: Đường 2)
int led_buffer[4] = {0, 0, 0, 0};

// Mã 7 đoạn Anode chung (0: Sáng, 1: Tắt) cho các số từ 0 đến 9
static const uint8_t sevenSegCode[10] = {
    0x40, // 0: 0100 0000
    0x79, // 1: 0111 1001
    0x24, // 2: 0010 0100
    0x30, // 3: 0011 0000
    0x19, // 4: 0001 1001
    0x12, // 5: 0001 0010
    0x02, // 6: 0000 0010
    0x78, // 7: 0111 1000
    0x00, // 8: 0000 0000
    0x10  // 9: 0001 0000
};

static void display7SEG(int num) {
    if (num < 0 || num > 9) num = 0;
    uint8_t code = sevenSegCode[num];
    HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

// Quét 4 LED 7 đoạn theo index (0 -> 3)
void update7SEG(int index) {
    // Tắt hết cả 4 chân Enable trước khi chuyển LED để chống bóng ma (Ghosting)
    HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);

    switch (index) {
        case 0:
            display7SEG(led_buffer[0]);
            HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
            break;
        case 1:
            display7SEG(led_buffer[1]);
            HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
            break;
        case 2:
            display7SEG(led_buffer[2]);
            HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
            break;
        case 3:
            display7SEG(led_buffer[3]);
            HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

// Cập nhật 2 số nguyên (00-99) vào led_buffer
void updateClockBuffer(int val_road1, int val_road2) {
    led_buffer[0] = val_road1 / 10;
    led_buffer[1] = val_road1 % 10;
    led_buffer[2] = val_road2 / 10;
    led_buffer[3] = val_road2 % 10;
}

// Tắt toàn bộ 12 LED đơn (Active Low -> SET là tắt)
void clearAllTrafficLeds(void) {
    HAL_GPIO_WritePin(LED_RED1_GPIO_Port, LED_RED1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_AMBER1_GPIO_Port, LED_AMBER1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_GREEN1_GPIO_Port, LED_GREEN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_RED2_GPIO_Port, LED_RED2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_AMBER2_GPIO_Port, LED_AMBER2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_GREEN2_GPIO_Port, LED_GREEN2_Pin, GPIO_PIN_SET);
}

// Điều khiển cụm đèn Đường 1 (1 = Sáng -> RESET, 0 = Tắt -> SET)
void setTrafficLedRoad1(int red, int amber, int green) {
    HAL_GPIO_WritePin(LED_RED1_GPIO_Port, LED_RED1_Pin, red ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_AMBER1_GPIO_Port, LED_AMBER1_Pin, amber ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_GREEN1_GPIO_Port, LED_GREEN1_Pin, green ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

// Điều khiển cụm đèn Đường 2
void setTrafficLedRoad2(int red, int amber, int green) {
    HAL_GPIO_WritePin(LED_RED2_GPIO_Port, LED_RED2_Pin, red ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_AMBER2_GPIO_Port, LED_AMBER2_Pin, amber ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(LED_GREEN2_GPIO_Port, LED_GREEN2_Pin, green ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

// Các hàm đảo trạng thái phục vụ chớp 2Hz ở Mode 2, 3, 4
void toggleRedLeds(void) {
    HAL_GPIO_TogglePin(LED_RED1_GPIO_Port, LED_RED1_Pin);
    HAL_GPIO_TogglePin(LED_RED2_GPIO_Port, LED_RED2_Pin);
}

void toggleAmberLeds(void) {
    HAL_GPIO_TogglePin(LED_AMBER1_GPIO_Port, LED_AMBER1_Pin);
    HAL_GPIO_TogglePin(LED_AMBER2_GPIO_Port, LED_AMBER2_Pin);
}

void toggleGreenLeds(void) {
    HAL_GPIO_TogglePin(LED_GREEN1_GPIO_Port, LED_GREEN1_Pin);
    HAL_GPIO_TogglePin(LED_GREEN2_GPIO_Port, LED_GREEN2_Pin);
}
