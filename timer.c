/*
 * timer.c
 *
 *  Created on: Aug 31, 2025
 */

#include "config.h"
#include "display.h"
#include "timer.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

static unsigned char current_digit = 0;
volatile unsigned char hour = 0;
volatile unsigned char min = 0;
volatile unsigned char sec = 0;
static unsigned int ms_counter = 0;
volatile unsigned char timer_running = 1;

static unsigned char inc_h_counter = 0, dec_h_counter = 0;
static unsigned char inc_m_counter = 0, dec_m_counter = 0;
static unsigned char inc_s_counter = 0, dec_s_counter = 0;

static unsigned char inc_h_flag = 0, dec_h_flag = 0;
static unsigned char inc_m_flag = 0, dec_m_flag = 0;
static unsigned char inc_s_flag = 0, dec_s_flag = 0;

volatile unsigned char countdown_mode = 0;

void timer_init(void){
    TCCR1A = 0;
    TCCR1B |= (1<<WGM12) | (1<<CS11) | (1<<CS10);
        OCR1A =499;

    TIMSK |= (1 << OCIE1A);

    MCUCR |= (1<<ISC11) | (1<<ISC10);
    GICR  |= (1<<INT1);

    MCUCSR &= ~(1<<ISC2);
    GICR   |= (1<<INT2);
    SREG |= (1<<7);

    MCUCR |= (1<<ISC01);
    MCUCR &= ~(1<<ISC00);
    GICR  |= (1<<INT0);


}

ISR(TIMER1_COMPA_vect){
    A_PORT &= ~A_MASK;
    C_PORT = (C_PORT & 0xF0) | ( display_digits[current_digit] & 0x0F );
    A_PORT |= (1 << current_digit);

    current_digit++;
    if(current_digit >= 6) current_digit = 0;

    if(timer_running){

        ms_counter++;
        if(ms_counter >= 500){
            ms_counter = 0;

            if(countdown_mode == 0){
            	BUZZER_PORT &=~ (1<<BUZZER_BIT);
                sec++;
                if(sec >= 60){
                    sec = 0;
                    min++;
                    if(min >= 60){
                        min = 0;
                        hour++;
                        if(hour >= 24){
                            hour = 0;
                        }
                    }
                }
            } else {
                if(sec > 0){
                    sec--;

                } else {
                    if(min > 0){
                        min--;
                        sec = 59;
                    } else {
                        if(hour > 0){
                            hour--;
                            min = 59;
                            sec = 59;
                        } else {
                            BUZZER_PORT |= (1<<BUZZER_BIT);
                        }
                    }
                }
            }

            set_display_from_time(hour, min, sec);
        }
    }

    check_mode_button();
    check_adjust_buttons();
}

ISR(INT1_vect){
    timer_running = 0;
}

ISR(INT2_vect){
    timer_running = 1;
}

ISR(INT0_vect){
    hour = 0;
    min  = 0;
    sec  = 0;
    ms_counter = 0;
    BUZZER_PORT &= ~(1<<BUZZER_BIT); // reset buzzer
    set_display_from_time(hour, min, sec);
}

void check_adjust_buttons(void){
    if(!(INC_HOUR_PIN & (1<<INC_HOUR_BIT))){
        if(inc_h_counter++ > 20 && !inc_h_flag){
            adjust_time('H','+');
            inc_h_flag = 1;
        }
    } else {
        inc_h_counter = 0;
        inc_h_flag = 0;
    }

    if(!(DEC_HOUR_PIN & (1<<DEC_HOUR_BIT))){
        if(dec_h_counter++ > 20 && !dec_h_flag){
            adjust_time('H','-');
            dec_h_flag = 1;
        }
    } else {
        dec_h_counter = 0;
        dec_h_flag = 0;
    }

    if(!(INC_MIN_PIN & (1<<INC_MIN_BIT))){
        if(inc_m_counter++ > 20 && !inc_m_flag){
            adjust_time('M','+');
            inc_m_flag = 1;
        }
    } else {
        inc_m_counter = 0;
        inc_m_flag = 0;
    }

    if(!(DEC_MIN_PIN & (1<<DEC_MIN_BIT))){
        if(dec_m_counter++ > 20 && !dec_m_flag){
            adjust_time('M','-');
            dec_m_flag = 1;
        }
    } else {
        dec_m_counter = 0;
        dec_m_flag = 0;
    }

    if(!(INC_SEC_PIN & (1<<INC_SEC_BIT))){
        if(inc_s_counter++ > 20 && !inc_s_flag){
            adjust_time('S','+');
            inc_s_flag = 1;
        }
    } else {
        inc_s_counter = 0;
        inc_s_flag = 0;
    }

    if(!(DEC_SEC_PIN & (1<<DEC_SEC_BIT))){
        if(dec_s_counter++ > 20 && !dec_s_flag){
            adjust_time('S','-');
            dec_s_flag = 1;
        }
    } else {
        dec_s_counter = 0;
        dec_s_flag = 0;
    }
}

void check_mode_button(void){
    static unsigned char mode_flag = 0;

    if(!(MODE_PIN & (1<<MODE_BIT))){
        _delay_ms(20);
        if(!(MODE_PIN & (1<<MODE_BIT)) && !mode_flag){
            countdown_mode = !countdown_mode;

            if(countdown_mode){
                LED_DOWN_PORT |= (1<<LED_DOWN_BIT);
                LED_UP_PORT   &= ~(1<<LED_UP_BIT);
            } else {
                LED_UP_PORT   |= (1<<LED_UP_BIT);
                LED_DOWN_PORT &= ~(1<<LED_DOWN_BIT);
            }

            mode_flag = 1;
        }
    } else {
        mode_flag = 0;
    }
}
