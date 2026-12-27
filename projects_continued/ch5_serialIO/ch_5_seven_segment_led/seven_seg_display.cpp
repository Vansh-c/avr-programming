// here making project for 7 segment led display .... 

#define  F_CPU 16000000UL 
#include <avr/io.h> 
#include <util/delay.h> 
#include "USART.h"
#include <stdint.h>


// below is how mapping I have done 
/* 
               * D2 
        *D4            *D3
               *D5

        *D7            *D6
               *B1
*/


// here  , bits are chosen as follows: D2 D3 D4 D5 D6 D7 B1 

 const uint8_t Table_of_PortD[10] = {
    0b11011100, 
    0b01001000, 
    0b10101100, 
    0b01101100, 
    0b01111000, 
    0b01110100, 
    0b11110100, 
    0b01001100, 
    0b11111100, 
    0b01111100, 
};

 const uint8_t Table_of_PortB[10] = {
    0b00000010, 
    0b00000000, 
    0b00000010, 
    0b00000010, 
    0b00000000, 
    0b00000010, 
    0b00000010, 
    0b00000000, 
    0b00000010, 
    0b00000010, 
};


int main(void){
    DDRD = 0b11111100 ;  // here we are using pins from 2 to 7 . 
    DDRB = 0b00000010 ;   // using pins pb0 and pb1 here . 
    char serialCharacter; 

    

    initUSART() ; 
    
    while(1){

     serialCharacter = receiveByte() ;  // reciveing bit byte ( a single character here. )

     if(serialCharacter >= '0' && serialCharacter <='9'){
        PORTD = (PORTD & 0b00000011) | (Table_of_PortD[serialCharacter - '0']) ;  // and with 0b00000011 preserved the pd0 and pd1 which are for reciving and trasnmitting .
        PORTB = (PORTB & 0x00) | (Table_of_PortB[serialCharacter - '0']) ; 
     }

     else{
        printString("enter digit between 0 - 9  ......") ;
        PORTD = PORTD  & 0b00000011 ; 
        PORTB = PORTB & 0x00 ; 
     }
    }
    
    
         return 0 ;

}
 