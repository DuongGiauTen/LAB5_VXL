#ifndef COMMAND_PARSER_H_
#define COMMAND_PARSER_H_

#include "main.h"

// Khai báo các biến toàn cục mà FSM này sẽ cập nhật
extern uint8_t command_flag; // Cờ báo có lệnh mới (RST hoặc OK)
extern char command_data[30]; // Buffer chứa nội dung lệnh ("RST" hoặc "OK")

// Khai báo các biến từ main.c mà FSM này cần đọc
extern uint8_t buffer[30];
extern uint8_t index_buffer;

void command_parser_fsm();

#endif /* COMMAND_PARSER_H_ */
