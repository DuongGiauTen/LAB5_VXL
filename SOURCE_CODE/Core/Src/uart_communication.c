#include "uart_communication.h"
#include "command_parser.h" // Để đọc command_flag
#include <stdio.h>
#include <string.h>
#include "timer.h" // <-- Yêu cầu 3: Thêm file timer.h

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
// static uint32_t timeout_timer = 0; // <-- Yêu cầu 3: Không cần biến này nữa

void uart_communication_fsm() {
    char msg[50]; // Biến tạm cho thông báo

    switch (comm_state) {
        case COMM_IDLE:
            // Chờ FSM 1 báo có lệnh
            if (command_flag == 1) {
                command_flag = 0; // Xử lý xong, hạ cờ

                // Kiểm tra nội dung lệnh
                if (strcmp(command_data, "RST") == 0) {
                    // 1. Đọc ADC
                    adc_value = HAL_ADC_GetValue(&hadc1);

                    // 2. Định dạng chuỗi theo format $!ADC=xxxx#
                    sprintf(tx_buffer, "$!ADC=%d#\n", (int)adc_value);

                    // 3. Gửi chuỗi
                    HAL_UART_Transmit(&huart2, (uint8_t*)tx_buffer, strlen(tx_buffer), 1000);

                    // 4. Chuyển trạng thái
                    comm_state = COMM_WAIT_OK;

                    // --- BẮT ĐẦU CHỈNH SỬA (Yêu cầu 2 & 3) ---
                    // Yêu cầu 2: Gửi thông báo trạng thái
                    sprintf(msg, "State: COMM_WAIT_OK\r\n");
                    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);

                    // Yêu cầu 3: Đặt timer timeout 3 giây (3000ms)
                    setTimer0(3000);
                    // --- KẾT THÚC CHỈNH SỬA ---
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

                    // --- BẮT ĐẦU CHỈNH SỬA (Yêu cầu 2 & 3) ---
                    // Yêu cầu 2: Gửi thông báo trạng thái
                    sprintf(msg, "State: COMM_IDLE\r\n");
                    HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);

                    // Yêu cầu 3: Dừng timer timeout
                    timer0_counter = 0;
                    timer0_flag = 0;
                    // --- KẾT THÚC CHỈNH SỬA ---
                }
            }

            // --- BẮT ĐẦU CHỈNH SỬA (Yêu cầu 3: Kiểm tra timeout bằng cờ) ---
            // 2. Kiểm tra timeout (3 giây)
            if (timer0_flag == 1) { // Cờ này được bật bởi ngắt TIM2
                // Gửi lại gói tin cũ (không đọc ADC mới)
                HAL_UART_Transmit(&huart2, (uint8_t*)tx_buffer, strlen(tx_buffer), 1000);

                // Khởi động lại timer
                setTimer0(3000);
            }
            // --- KẾT THÚC CHỈNH SỬA ---
            break;
    }
}
