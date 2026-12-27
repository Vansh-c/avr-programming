/*
A simple test of serial-port functionality.
Takes in a character at a time and sends it right back out,
 displaying the ASCII value on the LEDs.
*/


// note: while connecitng , in arduino connect pd7 to first and pd6 to second pin so you get order pin(6d 7d  5b 4b 3b 2b 1b 0b)

#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <util/delay.h>  
#include  "USART.h"   
#include "pinDefines.h"


int main(void){
    char serialCharacter; 

    // Initialization 
    // LED_DDR = 0xff ;     // in pinDefines.h basically this is given as DDRB , we are using DDRD so .... 
    DDRD = 0b11000000 ;  // we can't use pd0 and pd1 ... as they are for reciver and transmission so we are using 6th and 7th bit of DDRD . 
    DDRB = 0b00111111 ;  // and 8th bit to 13 th bit of DDRB. 
    initUSART() ; 
    printString("Hello World!\r\n") ; 

    while(1){
        serialCharacter = receiveByte() ; 
        transmitByte(serialCharacter) ; 
        PORTD = (PORTD & 0b00000011) | (serialCharacter & 0b11000000) ; 
        PORTB = (PORTB & 0b00000000) | (serialCharacter & 0b00111111) ; 
    }

    return 0 ;
}


