/*
 * uart_communication_fsm.c
 *
 *  Created on: Oct 29, 2025
 *      Author: laptopaz
 */

#include "uart_communication_fsm.h"
#include "main.h"

//To Transmit data
uint8_t startData[] = "!ADC=";
uint8_t endData[] = "#";

//For new line transmit
uint8_t new_line[] = "\r\n";

//Buffer to get ADC value
char str[20];


//================UART=====================

void transfer(uint32_t value){

	HAL_UART_Transmit(&huart2, startData, sizeof(startData) - 1, 100);				//Send out "!ADC=" to the terminal

	int len = sprintf(str, "%lu", (unsigned long)value);
	HAL_UART_Transmit(&huart2, (uint8_t*)str, len, 100);							//Send out ADC_value to the terminal

	HAL_UART_Transmit(&huart2, endData, sizeof(endData) - 1, 100);					//Send out "#" to the terminal
	HAL_UART_Transmit(&huart2, new_line, sizeof(new_line) - 1, 25);					//Send out "\n"
	HAL_UART_Transmit(&huart2, new_line, sizeof(new_line) - 1, 25);					//Send out "\n"
}


void INIT(){
	HAL_ADC_Start(&hadc1);
	ADC_value = HAL_ADC_GetValue(&hadc1);
	ADC_value_buffer = ADC_value;
}

//===============FSM===================
//Decide what ADC to send & when

int communication_mode = 0;

void uart_communication_fsm(){
	switch (communication_mode){
	case 0:
		//Waiting for flag
		//Flag can catch in waiting mode
		//When !OK# doesnt get from keyboard, transfer old value (ADC_value_buffer)
		if (timer_flag == 1){
			//Transfer data
			transfer(ADC_value_buffer);
			//setTimer(0);

			//After print old value (!OK# is not received), back for checking !RST# state and print old value state
			communication_mode = 0;
			command_mode = 0;
			setTimer(0);
		}
		break;

	case 1:
		//Get data from ADC
		//Transfer data
		//When !OK# get from keyboard, transfer new value (ADC_value)
		HAL_ADC_Start(&hadc1);
		ADC_value = HAL_ADC_GetValue(&hadc1);
		transfer(ADC_value);

		//Set status
		ADC_value_buffer = ADC_value;
		//Back to waiting for !OK# state and communicate with old value state
		communication_mode = 0;
		command_mode = 0;
		//setTimer(0);

		break;

	default:
		//Do nothing
		break;
	}
}
