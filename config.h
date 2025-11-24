/*
 * confg.h
 *
 *  Created on: Aug 31, 2025
 *      Author: Omar Gouda
 */

#ifndef CONFIG_H_
#define CONFIG_H_
#include <avr/io.h>
// DEFINATION OF PORT c 7447

#define C_PORT PORTC
#define C_DDR DDRC
#define C_MASK 0x0F

// DEFINATION OF PORT A TRANSISTOR

#define A_PORT PORTA
#define A_DDR DDRA
#define A_MASK 0x3F
// Reset button  PD2 (INT0) with internal pull-up
#define RESET_PORT   PORTD
#define RESET_DDR    DDRD
#define RESET_PIN    PIND
#define RESET_BIT    PD2

// Pause button  PD3 (INT1) with external pull-down
#define PAUSE_PORT   PORTD
#define PAUSE_DDR    DDRD
#define PAUSE_PIN    PIND
#define PAUSE_BIT    PD3

// Resume button PB2 (INT2) with internal pull-up
#define RESUME_PORT  PORTB
#define RESUME_DDR   DDRB
#define RESUME_PIN   PINB
#define RESUME_BIT   PB2

// Hour Adjust
#define INC_HOUR_DDR   DDRB
#define INC_HOUR_PORT  PORTB
#define INC_HOUR_PIN   PINB
#define INC_HOUR_BIT   PB1

#define DEC_HOUR_DDR   DDRB
#define DEC_HOUR_PORT  PORTB
#define DEC_HOUR_PIN   PINB
#define DEC_HOUR_BIT   PB0

// Minute Adjust
#define INC_MIN_DDR    DDRB
#define INC_MIN_PORT   PORTB
#define INC_MIN_PIN    PINB
#define INC_MIN_BIT    PB4

#define DEC_MIN_DDR    DDRB
#define DEC_MIN_PORT   PORTB
#define DEC_MIN_PIN    PINB
#define DEC_MIN_BIT    PB3

// Second Adjust
#define INC_SEC_DDR    DDRB
#define INC_SEC_PORT   PORTB
#define INC_SEC_PIN    PINB
#define INC_SEC_BIT    PB6

#define DEC_SEC_DDR    DDRB
#define DEC_SEC_PORT   PORTB
#define DEC_SEC_PIN    PINB
#define DEC_SEC_BIT    PB5
// LEDs
#define LED_UP_DDR   DDRD
#define LED_UP_PORT  PORTD
#define LED_UP_BIT   PD4   // Clock UP LED

#define LED_DOWN_DDR   DDRD
#define LED_DOWN_PORT  PORTD
#define LED_DOWN_BIT   PD5   // Countdown LED

// Mode toggle button (PB7)
#define MODE_DDR   DDRB
#define MODE_PORT  PORTB
#define MODE_PIN   PINB
#define MODE_BIT   PB7

// BUZZER
#define BUZZER_DDR   DDRD
#define BUZZER_PORT  PORTD
#define BUZZER_BIT   PD0


#endif /* CONFIG_H_ */
