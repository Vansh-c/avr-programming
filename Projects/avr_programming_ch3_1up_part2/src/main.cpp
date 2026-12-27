#include <avr/io.h>
#include <util/delay.h> 

 // this is project demonstration of star 1UP pattern . 

int main(void){
    uint8_t Star1UP[] = {
        0b00011110, // ⬛ ⬛ ⬛ 🟩 🟩 🟩 🟩 ⬛  (Col 0)
        0b00011110, // ⬛ ⬛ ⬛ 🟩 🟩 🟩 🟩 ⬛  (Col 1)
        0b00110011, // ⬛ ⬛ 🟩 🟩 ⬛ ⬛ 🟩 🟩  (Col 2)
        0b00110011, // ⬛ ⬛ 🟩 🟩 ⬛ ⬛ 🟩 🟩  (Col 3)
        0b11111111, // 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 4)
        0b11111111, // 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 5)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 6)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 7)
        0b01111111, // ⬛ 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 8)
        0b11111111, // 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 9)
        0b10000000, // 🟩 ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 10)
        0b11111111, // 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 11)
        0b01111111, // ⬛ 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 12)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 13)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 14)
        0b10000000, // 🟩 ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 15)
        0b11111111, // 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 16)
        0b11111111, // 🟩 🟩 🟩 🟩 🟩 🟩 🟩 🟩  (Col 17)
        0b10000010, // 🟩 ⬛ ⬛ ⬛ ⬛ ⬛ 🟩 ⬛  (Col 18)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 19)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 20)
        0b00000000, // ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛ ⬛  (Col 21)
        0b10000100, // 🟩 ⬛ ⬛ ⬛ ⬛ 🟩 ⬛ ⬛  (Col 22)
        0b01101100, // ⬛ 🟩 🟩 ⬛ 🟩 🟩 ⬛ ⬛  (Col 23)
        0b01111110, // ⬛ 🟩 🟩 🟩 🟩 🟩 🟩 ⬛  (Col 24)
        0b00011111, // ⬛ ⬛ ⬛ 🟩 🟩 🟩 🟩 🟩  (Col 25)
        0b01111110, // ⬛ 🟩 🟩 🟩 🟩 🟩 🟩 ⬛  (Col 26)
        0b01101100, // ⬛ 🟩 🟩 ⬛ 🟩 🟩 ⬛ ⬛  (Col 27)
        0b10000100  // 🟩 ⬛ ⬛ ⬛ ⬛ 🟩 ⬛ ⬛  (Col 28)
    };

    DDRD = 0xff ;     // 0xff is 0x is prefix which means it tells compiler that given code is in hexadecima. ff is 1515 which represents 11111111. 
                      // to represent in bnary we write it like 0b11111111 . 


    int size = sizeof(Star1UP)/sizeof(uint8_t) ; 

   
    while(1){
      for(int i = 0 ; i<size ; i++){
        PORTD = Star1UP[i] ; 
        _delay_ms(12) ; 
      }

      PORTD = 0 ;   // black gap between reperations basically . 
      _delay_ms(20) ; 
    }

return 0 ; 
}


//
//
//
//

