#include "timer.h"
#include "input_reading.h"

int timer_counter[NO_OF_TIMERS] = {0};
int timer_flag[NO_OF_TIMERS] = {0};

void setTimer(int index, int duration_ms) {
    if (index >= NO_OF_TIMERS) return;
    // Tự động quy đổi từ ms sang số lần ngắt dựa trên TIMER_CYCLE
    timer_counter[index] = duration_ms / TIMER_CYCLE;
    timer_flag[index] = 0;
}

void timerRun(void) {
    for (int i = 0; i < NO_OF_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}

// Hàm Callback ngắt Timer 2 được gọi tự động mỗi TIMER_CYCLE (10ms)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        button_reading(); // Đọc và chống dội nút nhấn mỗi 10ms
        timerRun();       // Chạy các bộ định thời phần mềm
    }
}
