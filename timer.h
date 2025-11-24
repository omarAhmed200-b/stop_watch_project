/*
 * timer.h
 *
 *  Created on: Aug 31, 2025
 *      Author: Omar Gouda
 */

#ifndef TIMER_H_
#define TIMER_H_

void timer_init(void); // Initialize Timer0 for display multiplexing
extern volatile unsigned char timer_running;
void check_adjust_buttons(void);
void check_mode_button(void);
#endif /* TIMER_H_ */
