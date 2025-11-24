/*
 * main.c
 *
 *  Created on: Aug 31, 2025
 *      Author: Omar Gouda
 */

#include "config.h"
#include "display.h"
#include "timer.h"
#include <avr/io.h>
#include <util/delay.h>

int main(void){
    // Init
    display_init();
    adjust_buttons_init();
    timer_init();
    set_display_from_time(0,0,0);

    while(1){

    }
}
