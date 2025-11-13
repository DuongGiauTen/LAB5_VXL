/*
 * command_parser.c
 *
 *  Created on: Nov 14, 2025
 *      Author: my pc
 */
#include "command_parser.h"
#include <string.h>
#include "main.h"      // Thêm file này để file .c "thấy" được huart2
#include <stdio.h>

// Định nghĩa các biến toàn cục
uint8_t command_flag = 0;
char command_data[30];

// Biến nội bộ của FSM
static enum {
    STATE_IDLE,
    STATE_RECEIVING
} parser_state = STATE_IDLE;

static uint8_t read_index = 0; // Index đọc buffer
static char temp_command[30];
static uint8_t temp_index = 0;


// Hàm này được gọi khi buffer_flag = 1
void command_parser_fsm() {
    // Đọc byte mới nhất từ buffer
    uint8_t byte = buffer[read_index++];

    // Chống tràn index đọc
    if (read_index == 30) read_index = 0;

    // Logic FSM xử lý lệnh
    switch (parser_state) {
        case STATE_IDLE:
            if (byte == '!') { // Ký tự bắt đầu
                parser_state = STATE_RECEIVING;
                temp_index = 0; // Reset buffer lệnh tạm
            }
            break;

        case STATE_RECEIVING:
                    if (byte == '#') { // Ký tự kết thúc
                        temp_command[temp_index] = '\0'; // Kết thúc chuỗi
                        strcpy(command_data, temp_command); // Lưu lệnh
                        command_flag = 1; // Bật cờ báo có lệnh
                        parser_state = STATE_IDLE; // Quay về chờ

                        // --- BẮT ĐẦU CHỈNH SỬA (Yêu cầu 2: Thông báo) ---
                        char notif_msg[50];
                        // \r\n để xuống dòng trên terminal
                        sprintf(notif_msg, "Command received: %s\r\n", command_data);
                        HAL_UART_Transmit(&huart2, (uint8_t*)notif_msg, strlen(notif_msg), 100);
                        // --- KẾT THÚC CHỈNH SỬA ---

                    } else {
                        temp_command[temp_index++] = byte;
                    }
                    break;
    }
}

