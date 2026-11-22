#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "global.h"

#define NO_OF_BUTTONS 4 //4 nút nhấn

void button_reading(void);

unsigned char is_button_pressed(uint8_t index);

// Hàm kiểm tra xem 1 nút cụ thể đã được nhấn giữ >= 1s hay chưa
unsigned char is_button_pressed_1s(uint8_t index);

#endif /* INC_BUTTON_H_ */
