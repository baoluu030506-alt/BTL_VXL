#include "software_timer.h"

//LOCAL/GLOBAL VARIABLES
int timer_counter[MAX_TIMERS] = {0};
int timer_flag[MAX_TIMERS] = {0};

//FUNCTION IMPLEMENTATIONS

void setTimer(int index, int duration) {
	if(index < 0 || index >= MAX_TIMERS) return;

	timer_counter[index] = duration / TICK_MS;

	timer_flag[index] = 0;
}

void clearTimer(int index) {
	if(index < 0 || index >= MAX_TIMERS) return;

	timer_counter[index] = 0;
	timer_flag[index] = 0;
}

void timerRun(void) {
	for(int i = 0; i < MAX_TIMERS; i++){
		if(timer_counter[i] > 0 ){
			timer_counter[i]--;
			if(timer_counter[i] <= 0) timer_flag[i] = 1;
		}
	}
}
