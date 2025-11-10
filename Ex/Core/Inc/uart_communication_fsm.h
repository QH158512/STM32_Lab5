/*
 * uart_communication_fsm.h
 *
 *  Created on: Oct 29, 2025
 *      Author: laptopaz
 */

#ifndef INC_UART_COMMUNICATION_FSM_H_
#define INC_UART_COMMUNICATION_FSM_H_

#include "main.h"
#include <stdio.h>
#include "software_timer.h"
#include "command_parser_fsm.h"
#include <string.h>


extern int communication_mode;

void getNewValue();
void transfer(uint32_t value);
void INIT();
void uart_communication_fsm();

extern uint8_t new_line[];
extern uint8_t startData[];
extern uint8_t endData[];

#endif /* INC_UART_COMMUNICATION_FSM_H_ */
