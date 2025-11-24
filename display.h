/*
 * display.h
 *
 *  Created on: Aug 31, 2025
 *      Author: Omar Gouda
 */

#ifndef DISPLAY_H_
#define DISPLAY_H_
void display_init(void); // to init the all of pins
void set_display_from_time(unsigned char h, unsigned char m, unsigned char s); // to take a values of hours and min and sec
void display_pause(void);
void adjust_buttons_init(void);
void adjust_time(char unit, char op);
extern volatile unsigned char display_digits[6];


#endif /* DISPLAY_H_ */
