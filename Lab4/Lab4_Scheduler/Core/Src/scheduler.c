#include "scheduler.h"
#include "main.h"
#include <stdio.h>

static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint32_t task_count = 0;
static uint32_t next_task_id = 1;
static uint32_t system_ticks = 0;

void SCH_Init(void) {
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = NULL;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = NO_TASK_ID;
    }
    task_count = 0;
    system_ticks = 0;
}

uint32_t get_time(void) {
    return system_ticks * 10; // 1 tick = 10ms -> ms
}

// Cập nhật O(1) trong ngắt TIM2
void SCH_Update(void) {
    system_ticks++;
    if (task_count > 0 && SCH_tasks_G[0].pTask != NULL) {
        if (SCH_tasks_G[0].Delay > 0) {
            SCH_tasks_G[0].Delay--;
        }
        // Xử lý các task đến hạn (Delay == 0)
        int i = 0;
        while (i < task_count && SCH_tasks_G[i].Delay == 0) {
            SCH_tasks_G[i].RunMe++;
            i++;
        }
    }
}

static void insert_task_to_delta_queue(sTask newTask) {
    if (task_count >= SCH_MAX_TASKS) return;

    int pos = 0;
    while (pos < task_count && newTask.Delay >= SCH_tasks_G[pos].Delay) {
        newTask.Delay -= SCH_tasks_G[pos].Delay;
        pos++;
    }

    for (int i = task_count; i > pos; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    if (pos < task_count) {
        SCH_tasks_G[pos + 1].Delay -= newTask.Delay;
    }

    SCH_tasks_G[pos] = newTask;
    task_count++;
}

uint32_t SCH_Add_Task(void (*pFunction)(), uint32_t DELAY, uint32_t PERIOD) {
    if (task_count >= SCH_MAX_TASKS || pFunction == NULL) {
        return NO_TASK_ID;
    }

    sTask newTask;
    newTask.pTask = pFunction;
    newTask.Delay = DELAY;
    newTask.Period = PERIOD;
    newTask.RunMe = 0;
    newTask.TaskID = next_task_id++;

    __disable_irq(); // Bảo vệ Critical Section
    insert_task_to_delta_queue(newTask);
    __enable_irq();

    return newTask.TaskID;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID == NO_TASK_ID || task_count == 0) return 0;

    __disable_irq();
    int target_idx = -1;
    for (int i = 0; i < task_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {
            target_idx = i;
            break;
        }
    }

    if (target_idx == -1) {
        __enable_irq();
        return 0; // Không tìm thấy
    }

    // Cộng dồn delay cho task kế tiếp khi xóa ở giữa
    if (target_idx + 1 < task_count) {
        SCH_tasks_G[target_idx + 1].Delay += SCH_tasks_G[target_idx].Delay;
    }

    for (int i = target_idx; i < task_count - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    task_count--;
    SCH_tasks_G[task_count].pTask = NULL;
    SCH_tasks_G[task_count].Delay = 0;
    SCH_tasks_G[task_count].Period = 0;
    SCH_tasks_G[task_count].RunMe = 0;
    SCH_tasks_G[task_count].TaskID = NO_TASK_ID;

    __enable_irq();
    return 1;
}

void SCH_Dispatch_Tasks(void) {
    while (task_count > 0 && SCH_tasks_G[0].RunMe > 0) {
        // Thực thi task
        if (SCH_tasks_G[0].pTask != NULL) {
            (*SCH_tasks_G[0].pTask)();
        }

        __disable_irq();
        sTask completedTask = SCH_tasks_G[0];
        completedTask.RunMe--;

        // Xóa phần tử đầu tiên
        for (int i = 0; i < task_count - 1; i++) {
            SCH_tasks_G[i] = SCH_tasks_G[i + 1];
        }
        task_count--;
        SCH_tasks_G[task_count].pTask = NULL;
        SCH_tasks_G[task_count].TaskID = NO_TASK_ID;

        // Nếu là task tuần hoàn (Period > 0), chèn lại vào delta queue
        if (completedTask.Period > 0) {
            completedTask.Delay = completedTask.Period;
            completedTask.RunMe = 0;
            insert_task_to_delta_queue(completedTask);
        }
        __enable_irq();
    }
}
