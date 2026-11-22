#ifndef INC_SOFTWARETIMER_H_
#define INC_SOFTWARETIMER_H_

#include "global.h"

#define MAX_TIMERS    5

extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration_ms);

void clearTimer(int index);

void timerRun(void);

#endif /* INC_SOFTWARETIMER_H_ */
