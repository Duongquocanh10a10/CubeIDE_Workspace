#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#include "main.h"

/* ==========================================================================
 * EXERCISE 4: MODIFY TIMER PARAMETERS
 * Change ONLY TIMER_CYCLE (in ms) when hardware Timer 2 interrupt period
 * changes (e.g., 1ms, 10ms, 100ms). All software timers and button counters
 * automatically scale without affecting the 2Hz blinking or 1s countdown.
 * ========================================================================== */
#define TIMER_CYCLE         1
#define NO_OF_TIMERS        4

/* Timer indices used in the project:
 * - TIMER_TRAFFIC (0): 1000ms (1s) countdown for Traffic Lights in Mode 1
 * - TIMER_BLINK   (1): 250ms toggle for 2Hz LED blinking (T = 500ms -> 250ms ON, 250ms OFF)
 * - TIMER_7SEG    (2): 50ms multiplexing scan for 4 Seven-Segment LEDs
 * - TIMER_AUTO_INC(3): 500ms auto-increment when Button 2 is held > 1s
 */
#define TIMER_TRAFFIC       0
#define TIMER_BLINK         1
#define TIMER_7SEG          2
#define TIMER_AUTO_INC      3

extern int timer_flag[NO_OF_TIMERS];

void setTimer(int index, int duration_ms);
void timer_run(void);

#endif /* INC_TIMER_H_ */
