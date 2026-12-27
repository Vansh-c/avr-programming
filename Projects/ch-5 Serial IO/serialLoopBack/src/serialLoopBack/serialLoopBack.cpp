/*
A simple test of serial-port functionality.
Takes in a character at a time and sends it right back out,
 displaying the ASCII value on the LEDs.
*/

#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <util/delay.h>  
#include  "USART.h"   
#include "pinDefines.h"


int main(void){
    char serialCharacter; 

    // Initialization 
    // LED_DDR = 0xff ;     // in pinDefines.h basically this is given as DDRB , we are using DDRD so .... 
    DDRD = 0xff ; 
    initUSART() ; 
    printString("Hello World!\r\n") ; 

    while(1){
        serialCharacter = receiveByte() ; 
        transmitByte(serialCharacter) ; 
        PORTD = serialCharacter ;
    }

    return 0 ;
}


