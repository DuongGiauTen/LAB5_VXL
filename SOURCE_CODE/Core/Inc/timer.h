/*
 * timer.h
 *
 * Created on: Sep 28, 2025
 * Author: my pc
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

#define TICK 10
#define TIMER_CYCLE 10 // Giả định TIM2 của bạn tạo tick 10ms

// --- BẮT ĐẦU CHỈNH SỬA ---
// Khai báo extern để các file khác có thể dùng
extern int count;
extern int flag;
extern int count2;
extern int flag2;

//var of lab2_ex6
extern int timer0_counter;
extern int timer0_flag;
// --- KẾT THÚC CHỈNH SỬA ---


void setTimer1(int duration);
void timer1Run(void);
void setTimer2(int duration);
void timer2Run(void);
// LAB2_ex6 func
void setTimer0(int duration);
void timer_run();


#endif /* INC_TIMER_H_ */
