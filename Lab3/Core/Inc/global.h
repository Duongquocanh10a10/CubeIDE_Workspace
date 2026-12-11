#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"

// Định nghĩa các Mode của hệ thống
#define INIT_SYSTEM     0
#define MODE_1_NORMAL   1
#define MODE_2_RED      2
#define MODE_3_AMBER    3
#define MODE_4_GREEN    4

// Định nghĩa các trạng thái con của đèn giao thông trong Mode 1
#define TRAFFIC_RED1_GREEN2   11
#define TRAFFIC_RED1_AMBER2   12
#define TRAFFIC_GREEN1_RED2   13
#define TRAFFIC_AMBER1_RED2   14

extern int system_mode;
extern int traffic_state;

// Thời gian chuẩn (đơn vị: giây)
extern int time_red;
extern int time_amber;
extern int time_green;

#endif /* INC_GLOBAL_H_ */
