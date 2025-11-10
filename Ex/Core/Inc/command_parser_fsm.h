/*
 * command_parser_fsm.h
 *
 *  Created on: Oct 29, 2025
 *      Author: laptopaz
 */

#ifndef INC_COMMAND_PARSER_FSM_H_
#define INC_COMMAND_PARSER_FSM_H_
#include "main.h"
#include <stdio.h>
#include "software_timer.h"
#include "uart_communication_fsm.h"

#define MAX_BUFFER_SIZE		20
extern int command_mode;
//extern char temp[1];
//extern char buffer[MAX_BUFFER_SIZE];
extern uint8_t rx_byte;
extern uint8_t index_buffer;				//Index in buffer for insert
extern uint8_t buffer_flag;					//Buffer flag for checking new data
extern uint32_t ADC_value;
extern uint32_t ADC_value_buffer;			//ADC value buffer for old value in time out



void initializeData();
void insertBuffer();
void command_RST();
void command_OK();
void command_parser();


#endif /* INC_COMMAND_PARSER_FSM_H_ */
