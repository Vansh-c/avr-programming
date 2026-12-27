#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <util/delay.h> 

void povDisplay(uint8_t oneByte){
  PORTD = oneByte ;
  _delay_ms(12) ; 
}

int main(void){
  DDRD = 0xff ;    // 0xff is shorter and cleaner way to write binary number 0b11111111 . It is written in hexadecimal base 16 . 
  // in 0xff , 0x is prefix which tells C compiler that "next characters are hexadecimal number." f is basically 1111 in binary,  so ff is 11111111
  // hence 0xff , from above explanation 0xff -> 0b11111111 . 

  // uint8_t counter = 10 ; 

  while(1){
    povDisplay(0b00001110) ;   // 0b00001110 , heer 0b is prefix which means binary number . hence 00001110 is binary number which is passed to above function . the value of 0b00001110 is 14 . 
    povDisplay(0b00011000) ; 
    povDisplay(0b10111101) ; 
    povDisplay(0b01110110) ;  
    povDisplay(0b00111100) ; 
    povDisplay(0b00111100) ; 
    povDisplay(0b00111100) ; 
    povDisplay(0b10111101) ; 
    povDisplay(0b00011000) ; 
    povDisplay(0b00001110) ; 

    PORTD = 0 ; 
    _delay_ms(10) ; 

    // counter--  ; 
  }

  return 0 ;
}\


// now keep your eyes on leds , and move it bck and forth you will see alient like figure below . 


//               1   2  3   4  5  6   7  8   9  10 
// Pin 7 (Top)  ⬛️ ⬛️ 🟩 ⬛️ ⬛️ ⬛️ ⬛️ ⬛️ 🟩 ⬛️ 
// Pin 6        ⬛️ ⬛️ ⬛️ 🟩 ⬛️ ⬛️ ⬛️ 🟩 ⬛️ ⬛️ 
// Pin 5        ⬛️ ⬛️ 🟩 🟩 🟩 🟩 🟩 🟩 ⬛️ ⬛️ 
// Pin 4        ⬛️ 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩 ⬛️ 
// Pin 3        🟩 🟩 🟩 ⬛️ 🟩 🟩 🟩 ⬛️ 🟩 🟩 
// Pin 2        🟩 ⬛️ 🟩 🟩 🟩 🟩 🟩 🟩 ⬛️ 🟩 
// Pin 1        🟩 ⬛️ ⬛️ 🟩 ⬛️ ⬛️ ⬛️ 🟩 ⬛️ 🟩 
// Pin 0 (Bot)  ⬛️ ⬛️ 🟩 ⬛️ ⬛️ ⬛️ ⬛️ ⬛️ 🟩 ⬛️