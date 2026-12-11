#include "global.h"

int system_mode = INIT_SYSTEM;
int traffic_state = TRAFFIC_RED1_GREEN2;

// Giá trị mặc định ban đầu: Đỏ = 5s, Vàng = 2s, Xanh = 3s (Đỏ = Xanh + Vàng)
int time_red = 5;
int time_amber = 2;
int time_green = 3;
