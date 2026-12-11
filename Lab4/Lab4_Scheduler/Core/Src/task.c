#include "task.h"
#include "main.h"
#include "scheduler.h"
#include <stdio.h>

void task_display1(void) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
    printf("[%lu ms] Task 1 (0.5s - LED1)\r\n", (unsigned long)get_time());
}

void task_display2(void) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_6);
    printf("[%lu ms] Task 2 (1.0s - LED2)\r\n", (unsigned long)get_time());
}

void task_display3(void) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
    printf("[%lu ms] Task 3 (1.5s - LED3)\r\n", (unsigned long)get_time());
}

void task_display4(void) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
    printf("[%lu ms] Task 4 (2.0s - LED4)\r\n", (unsigned long)get_time());
}

void task_display5(void) {
    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_9);
    printf("[%lu ms] Task 5 (2.5s - LED5)\r\n", (unsigned long)get_time());
}
