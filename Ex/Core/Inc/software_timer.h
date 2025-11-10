/*
 * software_timer.h
 *
 *  Created on: Oct 29, 2025
 *      Author: laptopaz
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include "main.h"

extern int timer_counter;
extern int timer_flag;

extern int timer_counter1;
extern int timer_flag1;

void setTimer(int duration);
void setTimer1(int duration);
void timerRun();
void timerRun1();

#endif /* INC_SOFTWARE_TIMER_H_ */
