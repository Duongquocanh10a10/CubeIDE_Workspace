#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#include "main.h"

// EXERCISE 4: Chỉ cần thay đổi hằng số này khi đổi chu kỳ ngắt TIM2 trên CubeMX
#define TIMER_CYCLE 10

#define NO_OF_TIMERS 4
#define TIMER_1S_TRAFFIC    0
#define TIMER_7SEG_SCAN     1
#define TIMER_2HZ_BLINK     2
#define TIMER_AUTO_INC      3

extern int timer_flag[NO_OF_TIMERS];

void setTimer(int index, int duration_ms);
void timerRun(void);

#endif /* INC_TIMER_H_ */
