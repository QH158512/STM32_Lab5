/*
 * command_parser_fsm.c
 *
 *  Created on: Oct 29, 2025
 *      Author: laptopaz
 */

#include "command_parser_fsm.h"


int command_mode = 0;
int rst_flag = 0;								//For checking the RST command if "RST" was received
int ok_flag = 0;								//For checking the OK command if "OK" was received
uint8_t buffer[MAX_BUFFER_SIZE];				//Array that store all bytes receive from command
uint8_t rx_byte = 0;
uint8_t index_buffer = 0;						//Point to the next free position in buffer
uint8_t buffer_flag = 0;						//Check if new byte is arrived

//===============CONTROL ADC===============
uint32_t ADC_value = 0;
uint32_t ADC_value_buffer = 0;

void initializeData(){
	for (uint8_t i = 0; i < MAX_BUFFER_SIZE; i++){
		buffer[i] = '0';
	}
	index_buffer = 0;
}

void insertBuffer(){
	if (index_buffer < MAX_BUFFER_SIZE - 1) { 			// leave room if you later want '\0'
		buffer[index_buffer++] = rx_byte;
		buffer_flag = 1; 								// "new data" arrived
	} else {
		initializeData();  								// or turn into ring buffer
	}
}


//===============COMMAND PARSER===============
//Check !RST# (5 chars)
void command_RST(){
	int i = index_buffer - 1;
	while (i >= 0 && (buffer[i] == '\r' || buffer[i] == '\n')) i--;														//If multiple enter from keyboard
	if (i >= 4 && buffer[i-4]=='!' && buffer[i-3]=='R' && buffer[i-2]=='S' && buffer[i-1]=='T' && buffer[i]=='#'){
		rst_flag = 1;
	}
}

//Check !OK# (4 chars)
void command_OK(){
	int i = index_buffer - 1;
	while (i >= 0 && (buffer[i] == '\r' || buffer[i] == '\n')) i--;
	if (i >= 3 && buffer[i-3]=='!' && buffer[i-2]=='O' && buffer[i-1]=='K' && buffer[i]=='#'){
		ok_flag = 1;
	}
}


void command_parser(){
	switch(command_mode){
	case 0:
		//Check input !RST#
		command_RST();
		if (rst_flag == 1){
			setTimer(300);			//Set timer for waiting, after 3s set flag to 0
			rst_flag = 0;
			command_mode = 1;
		}
		break;

	case 1:
		//Check input !OK#
		command_OK();
		if (ok_flag == 1){
			setTimer(0);
			command_mode = 2;		//Go to default & do nothing
			ok_flag = 0;
			communication_mode = 1;
		}
		break;

	default:
		//Do nothing
		break;
	}
}
