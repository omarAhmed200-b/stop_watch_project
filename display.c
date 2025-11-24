#include "config.h"
#include "display.h"
#include <avr/io.h>

volatile unsigned char display_digits[6] = {0,0,0,0,0,0};
extern volatile unsigned char hour, min, sec;

void display_init(void){
    C_DDR |= C_MASK;
    A_DDR |= A_MASK;
    A_PORT &= ~A_MASK;

    LED_UP_DDR   |= (1<<LED_UP_BIT);
    LED_DOWN_DDR |= (1<<LED_DOWN_BIT);
    LED_UP_PORT  |= (1<<LED_UP_BIT);
    LED_DOWN_PORT &= ~(1<<LED_DOWN_BIT);

    MODE_DDR  &= ~(1<<MODE_BIT);
    MODE_PORT |= (1<<MODE_BIT);

    BUZZER_DDR  |= (1<<BUZZER_BIT);
    BUZZER_PORT &= ~(1<<BUZZER_BIT);
}

void set_display_from_time(unsigned char h, unsigned char m, unsigned char s){
    display_digits[0] = h / 10;
    display_digits[1] = h % 10;
    display_digits[2] = m / 10;
    display_digits[3] = m % 10;
    display_digits[4] = s / 10;
    display_digits[5] = s % 10;
}

void display_pause(void){
    A_PORT &= ~A_MASK;
}

void adjust_buttons_init(void){
    INC_HOUR_DDR &= ~(1<<INC_HOUR_BIT);
    DEC_HOUR_DDR &= ~(1<<DEC_HOUR_BIT);
    INC_HOUR_PORT |= (1<<INC_HOUR_BIT);
    DEC_HOUR_PORT |= (1<<DEC_HOUR_BIT);

    INC_MIN_DDR &= ~(1<<INC_MIN_BIT);
    DEC_MIN_DDR &= ~(1<<DEC_MIN_BIT);
    INC_MIN_PORT |= (1<<INC_MIN_BIT);
    DEC_MIN_PORT |= (1<<DEC_MIN_BIT);

    INC_SEC_DDR &= ~(1<<INC_SEC_BIT);
    DEC_SEC_DDR &= ~(1<<DEC_SEC_BIT);
    INC_SEC_PORT |= (1<<INC_SEC_BIT);
    DEC_SEC_PORT |= (1<<DEC_SEC_BIT);
}

void adjust_time(char unit, char op){
    switch(unit){
    case 'H':
        if(op == '+'){
            hour++;
            if(hour >= 24) hour = 0;
        } else {
            if(hour == 0) hour = 23;
            else hour--;
        }
        break;

    case 'M':
        if(op == '+'){
            min++;
            if(min >= 60) min = 0;
        } else {
            if(min == 0) min = 59;
            else min--;
        }
        break;

    case 'S':
        if(op == '+'){
            sec++;
            if(sec >= 60) sec = 0;
        } else {
            if(sec == 0) sec = 59;
            else sec--;
        }
        break;
    }
    set_display_from_time(hour, min, sec);
}
