#include "main.h"
#include "input_reading.h"
#include "input_processing.h"
#include "global.h"
#include "timer.h"
#include "led_display.h"

// FSM Trạng thái cho từng nút nhấn
enum ButtonState {
    BUTTON_RELEASED,
    BUTTON_PRESSED,
    BUTTON_PRESSED_MORE_THAN_1_SECOND
};

static enum ButtonState buttonState[3] = {BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED};

// Cờ sự kiện nhấn nút (được bật lên 1 khi phát hiện sườn xuống hợp lệ)
static int button_event[3] = {0, 0, 0};

// Biến đếm lùi thời gian thực của 2 tuyến đường ở Mode 1
static int count_road1 = 0;
static int count_road2 = 0;

// Biến tạm lưu giá trị đang chỉnh sửa ở Mode 2, 3, 4
static int temp_value = 1;

// Biến quét index LED 7 đoạn (0 -> 3)
static int index_7seg = 0;

// Hàm con: Cập nhật FSM của 3 nút nhấn để lấy cờ sự kiện (Event-driven)
static void update_button_fsm(void) {
    for (int i = 0; i < 3; i++) {
        switch (buttonState[i]) {
            case BUTTON_RELEASED:
                if (is_button_pressed(i)) {
                    buttonState[i] = BUTTON_PRESSED;
                    button_event[i] = 1; // Kích hoạt sự kiện ngay khi nhấn
                }
                break;

            case BUTTON_PRESSED:
                if (!is_button_pressed(i)) {
                    buttonState[i] = BUTTON_RELEASED;
                } else {
                    if (is_button_pressed_1s(i)) {
                        buttonState[i] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
                        setTimer(TIMER_AUTO_INC, 500); // Chuẩn bị tự động tăng mỗi 500ms
                    }
                }
                break;

            case BUTTON_PRESSED_MORE_THAN_1_SECOND:
                if (!is_button_pressed(i)) {
                    buttonState[i] = BUTTON_RELEASED;
                } else {
                    // Nếu là nút số 2 (index = 1) được giữ > 1s, tự động kích sự kiện mỗi 500ms
                    if (i == 1 && timer_flag[TIMER_AUTO_INC] == 1) {
                        button_event[1] = 1;
                        setTimer(TIMER_AUTO_INC, 500);
                    }
                }
                break;
        }
    }
}

// Hàm con: Khởi tạo lại thông số khi quay về Mode 1 (Normal Mode)
static void init_normal_mode(void) {
    system_mode = MODE_1_NORMAL;
    traffic_state = TRAFFIC_RED1_GREEN2;
    count_road1 = time_red;
    count_road2 = time_green;

    setTrafficLedRoad1(1, 0, 0); // Đường 1: Đỏ
    setTrafficLedRoad2(0, 0, 1); // Đường 2: Xanh
    updateClockBuffer(count_road1, count_road2);
    setTimer(TIMER_1S_TRAFFIC, 1000);
}

void fsm_for_input_processing(void) {
    // 1. Cập nhật trạng thái nút nhấn
    update_button_fsm();

    // 2. Quét 4 LED 7 đoạn độc lập (mỗi 50ms chuyển 1 LED -> tần số quét toàn khung 50Hz)
    if (timer_flag[TIMER_7SEG_SCAN] == 1) {
        update7SEG(index_7seg);
        index_7seg = (index_7seg + 1) % 4;
        setTimer(TIMER_7SEG_SCAN, 50);
    }

    // 3. FSM chính quản lý 4 Mode của hệ thống
    switch (system_mode) {
        case INIT_SYSTEM:
            clearAllTrafficLeds();
            setTimer(TIMER_7SEG_SCAN, 50);
            init_normal_mode();
            break;

        // ====================================================================
        // MODE 1: NORMAL TRAFFIC LIGHT
        // ====================================================================
        case MODE_1_NORMAL:
            // Xử lý đèn giao thông đếm lùi mỗi 1 giây
            if (timer_flag[TIMER_1S_TRAFFIC] == 1) {
                count_road1--;
                count_road2--;

                switch (traffic_state) {
                    case TRAFFIC_RED1_GREEN2:
                        if (count_road2 <= 0) {
                            traffic_state = TRAFFIC_RED1_AMBER2;
                            count_road2 = time_amber;
                            setTrafficLedRoad2(0, 1, 0); // Đường 2 chuyển sang Vàng
                        }
                        break;

                    case TRAFFIC_RED1_AMBER2:
                        if (count_road2 <= 0 || count_road1 <= 0) {
                            traffic_state = TRAFFIC_GREEN1_RED2;
                            count_road1 = time_green;
                            count_road2 = time_red;
                            setTrafficLedRoad1(0, 0, 1); // Đường 1: Xanh
                            setTrafficLedRoad2(1, 0, 0); // Đường 2: Đỏ
                        }
                        break;

                    case TRAFFIC_GREEN1_RED2:
                        if (count_road1 <= 0) {
                            traffic_state = TRAFFIC_AMBER1_RED2;
                            count_road1 = time_amber;
                            setTrafficLedRoad1(0, 1, 0); // Đường 1 chuyển sang Vàng
                        }
                        break;

                    case TRAFFIC_AMBER1_RED2:
                        if (count_road1 <= 0 || count_road2 <= 0) {
                            traffic_state = TRAFFIC_RED1_GREEN2;
                            count_road1 = time_red;
                            count_road2 = time_green;
                            setTrafficLedRoad1(1, 0, 0); // Đường 1: Đỏ
                            setTrafficLedRoad2(0, 0, 1); // Đường 2: Xanh
                        }
                        break;
                }
                updateClockBuffer(count_road1, count_road2);
                setTimer(TIMER_1S_TRAFFIC, 1000);
            }

            // Nhấn BUTTON 1 -> Chuyển sang MODE 2 (Modify RED)
            if (button_event[0] == 1) {
                button_event[0] = 0;
                button_event[1] = 0;
                button_event[2] = 0;

                system_mode = MODE_2_RED;
                temp_value = time_red;
                clearAllTrafficLeds();
                updateClockBuffer(temp_value, MODE_2_RED);
                setTimer(TIMER_2HZ_BLINK, 250); // Chu kỳ 500ms (2Hz) -> đảo mỗi 250ms
            }
            break;

        // ====================================================================
        // MODE 2: MODIFY RED LED DURATION (Exercise 6 & 7)
        // ====================================================================
        case MODE_2_RED:
            // Chớp tắt tất cả LED Đỏ ở tần số 2Hz
            if (timer_flag[TIMER_2HZ_BLINK] == 1) {
                toggleRedLeds();
                setTimer(TIMER_2HZ_BLINK, 250);
            }

            // Nhấn BUTTON 1 -> Chuyển sang MODE 3 (Modify AMBER)
            if (button_event[0] == 1) {
                button_event[0] = 0;
                system_mode = MODE_3_AMBER;
                temp_value = time_amber;
                clearAllTrafficLeds();
                updateClockBuffer(temp_value, MODE_3_AMBER);
                setTimer(TIMER_2HZ_BLINK, 250);
            }

            // Nhấn BUTTON 2 -> Tăng giá trị tạm trong khoảng [1..99]
            if (button_event[1] == 1) {
                button_event[1] = 0;
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(temp_value, MODE_2_RED);
            }

            // Nhấn BUTTON 3 -> Lưu giá trị time_red
            if (button_event[2] == 1) {
                button_event[2] = 0;
                time_red = temp_value;
            }
            break;

        // ====================================================================
        // MODE 3: MODIFY AMBER LED DURATION (Exercise 6 & 8)
        // ====================================================================
        case MODE_3_AMBER:
            // Chớp tắt tất cả LED Vàng ở tần số 2Hz
            if (timer_flag[TIMER_2HZ_BLINK] == 1) {
                toggleAmberLeds();
                setTimer(TIMER_2HZ_BLINK, 250);
            }

            // Nhấn BUTTON 1 -> Chuyển sang MODE 4 (Modify GREEN)
            if (button_event[0] == 1) {
                button_event[0] = 0;
                system_mode = MODE_4_GREEN;
                temp_value = time_green;
                clearAllTrafficLeds();
                updateClockBuffer(temp_value, MODE_4_GREEN);
                setTimer(TIMER_2HZ_BLINK, 250);
            }

            // Nhấn BUTTON 2 -> Tăng giá trị tạm trong khoảng [1..99]
            if (button_event[1] == 1) {
                button_event[1] = 0;
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(temp_value, MODE_3_AMBER);
            }

            // Nhấn BUTTON 3 -> Lưu giá trị time_amber
            if (button_event[2] == 1) {
                button_event[2] = 0;
                time_amber = temp_value;
            }
            break;

        // ====================================================================
        // MODE 4: MODIFY GREEN LED DURATION (Exercise 6 & 9)
        // ====================================================================
        case MODE_4_GREEN:
            // Chớp tắt tất cả LED Xanh ở tần số 2Hz
            if (timer_flag[TIMER_2HZ_BLINK] == 1) {
                toggleGreenLeds();
                setTimer(TIMER_2HZ_BLINK, 250);
            }

            // Nhấn BUTTON 1 -> Quay về MODE 1 (Normal Mode)
            if (button_event[0] == 1) {
                button_event[0] = 0;
                clearAllTrafficLeds();
                init_normal_mode();
            }

            // Nhấn BUTTON 2 -> Tăng giá trị tạm trong khoảng [1..99]
            if (button_event[1] == 1) {
                button_event[1] = 0;
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(temp_value, MODE_4_GREEN);
            }

            // Nhấn BUTTON 3 -> Lưu giá trị time_green
            if (button_event[2] == 1) {
                button_event[2] = 0;
                time_green = temp_value;
            }
            break;

        default:
            system_mode = INIT_SYSTEM;
            break;
    }
}
