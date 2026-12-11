#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>
#include <stddef.h>

#define SCH_MAX_TASKS   10
#define NO_TASK_ID      0

typedef struct {
    void (*pTask)(void);
    uint32_t Delay;   // Delta delay (ticks)
    uint32_t Period;  // Period (ticks)
    uint8_t RunMe;
    uint32_t TaskID;
} sTask;

#endif /* INC_GLOBAL_H_ */
