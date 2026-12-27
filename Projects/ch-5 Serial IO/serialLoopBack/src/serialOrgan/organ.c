/*
Simple routines to play notes out to a speaker
*/

#include <avr/io.h>
#include <util/delay.h>
#include "organ.h"
#include "pinDefines.h"

void playNote(uint16_t period ,uint16_t duration){
    uint16_t elapsed ; 
    uint16_t i ;

    for(elapsed = 0 ; elapsed < duration ; elapsed += period){

          /* For loop with variable delay selects the pitch */
          for(i=0  ;i<period ; i++){
            _delay_us(1) ;   // delaying in ms 
          }

          SPEAKER_PORT ^= (1 << SPEAKER) ;   // PORTD ^= (1<<PD6)  ; see this in pinDefines.h. PD6 stands for portd pin number 6. 
    }
}

void rest(uint16_t duration){
    do{
        _delay_ms(1);
    }while(--duration); 
}