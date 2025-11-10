/*
 * software_timer.c
 *
 *  Created on: Oct 29, 2025
 *      Author: laptopaz
 */


#include "software_timer.h"



int timer_counter = 0;
int timer_flag = 0;

int timer_counter1 = 0;
int timer_flag1 = 0;

void setTimer(int duration){
	timer_counter = duration;
	timer_flag = 0;
}

void setTimer1(int duration){
	timer_counter1 = duration;
	timer_flag1 = 0;
}

void timerRun(){
	if (timer_counter > 0){
		timer_counter--;
		if (timer_counter == 0){
			timer_flag = 1;
		}
	}
}

void timerRun1(){
	if (timer_counter1 > 0){
		timer_counter1--;
		if (timer_counter1 == 0){
			timer_flag1 = 1;
		}
	}
}
