#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include "global.h"

void SCH_Init(void);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
uint32_t get_time(void); // Trả về thời gian theo đơn vị ms (1 tick = 10ms)

#endif /* INC_SCHEDULER_H_ */
