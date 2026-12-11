#include "main.h"
#include "timer.h"
#include "input_reading.h"

int timer_counter[NO_OF_TIMERS] = {0};
int timer_flag[NO_OF_TIMERS] = {0};

/**
 * @brief Set software timer duration in milliseconds.
 *        Automatically divides by TIMER_CYCLE (Exercise 4).
 * @param index: Timer index (0 .. NO_OF_TIMERS - 1)
 * @param duration_ms: Desired time in milliseconds (e.g., 250 for 2Hz blink)
 */
void setTimer(int index, int duration_ms) {
    if (index < 0 || index >= NO_OF_TIMERS) return;
    timer_counter[index] = duration_ms / TIMER_CYCLE;
    if (timer_counter[index] <= 0 && duration_ms > 0) {
        timer_counter[index] = 1;
    }
    timer_flag[index] = 0;
}

/**
 * @brief Decrement software timers every timer interrupt.
 */
void timer_run(void) {
    for (int i = 0; i < NO_OF_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}

/**
 * @brief Hardware Timer 2 Interrupt Callback (called every TIMER_CYCLE ms)
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        button_reading();
        timer_run();
    }
}
