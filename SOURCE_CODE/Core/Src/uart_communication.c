/*
 * uart_communication.c
 *
 *  Created on: Nov 14, 2025
 *      Author: my pc
 */

#include "uart_communication.h"
#include "command_parser.h" // Để đọc command_flag
#include <stdio.h>
#include <string.h>

// Khai báo các handle từ main.c
extern UART_HandleTypeDef huart2;
extern ADC_HandleTypeDef hadc1;

// Trạng thái của FSM 2
static enum {
    COMM_IDLE,
    COMM_WAIT_OK
} comm_state = COMM_IDLE;

static uint32_t adc_value = 0;
static char tx_buffer[50];
static uint32_t timeout_timer = 0;

void uart_communication_fsm() {
    switch (comm_state) {
        case COMM_IDLE:
            // Chờ FSM 1 báo có lệnh
            if (command_flag == 1) {
                command_flag = 0; // Xử lý xong, hạ cờ

                // Kiểm tra nội dung lệnh
                if (strcmp(command_data, "RST") == 0) {
                    // 1. read ADC [cite: 287]
                    // (Giả sử ADC đang chạy ở chế độ Continuous)
                    adc_value = HAL_ADC_GetValue(&hadc1);

                    // 2. Định dạng chuỗi theo format $!ADC=xxxx#
                    sprintf(tx_buffer, "$!ADC=%d#\n", (int)adc_value);

                    // 3. Gửi chuỗi
                    HAL_UART_Transmit(&huart2, (uint8_t*)tx_buffer, strlen(tx_buffer), 1000);

                    // 4. Chuyển trạng thái và Bật timer timeout
                    comm_state = COMM_WAIT_OK;
                    timeout_timer = HAL_GetTick(); // Lấy thời gian hiện tại
                }
            }
            break;

        case COMM_WAIT_OK:
            // 1. Kiểm tra xem có lệnh mới không
            if (command_flag == 1) {
                command_flag = 0; // Hạ cờ

                // Kiểm tra có phải lệnh OK không
                if (strcmp(command_data, "OK") == 0) {
                    comm_state = COMM_IDLE; // Xong, quay về chờ "RST"
                }
            }

            // 2. Kiểm tra timeout (3 giây)
            if (HAL_GetTick() - timeout_timer > 3000) {
                // Gửi lại gói tin cũ (không đọc ADC mới)
                HAL_UART_Transmit(&huart2, (uint8_t*)tx_buffer, strlen(tx_buffer), 1000);

                // Khởi động lại timer
                timeout_timer = HAL_GetTick();
            }
            break;
    }
}
