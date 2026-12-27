#define F_CPU 16000000 
#include <avr/io.h> 
#include <util/delay.h> 


int main(void){

  uint16_t x = 0x1234 ; // it is 16 bit 1234 is basically here 0001 0010 0011 0100 . 
  uint8_t y ;
  DDRD = 0xff ; 
  PORTD = 0 ; 

  while(1){
      x = 2053*x + 11389 ;  // random number generator . 
      y = (x >> 8) & 0b00000111;    // picking 3 bit from high byte . necesary so we basicallly get digits between 0 tp 7 . so y stays between 0 to 7 . 
      PORTD = (1<<y) ;    
      _delay_ms(100) ; 

  }

  return 0 ; 
}

// real value of 0x1234 =   (16^3x1) + (16^2x2) + (16^1  x 3) + (16^0 x4) =  4660 

/*
 * Pseudo-Random LED Flasher (16-Bit LCG)
 *
 * Starting State:
 *   x = 0x1234 = 4660 (binary: 0001 0010 0011 0100)
 *
 * Iteration 1:
 *   1. 2053 * 4660 + 11389 = 9,578,369
 *   2. 16-bit wrap-around (mod 65536) = 9,985 (0x2701)
 *      Binary: 0010 0111 0000 0001
 *   3. Shift right 8 bits (x >> 8) -> high byte = 0x27 (0010 0111)
 *   4. Mask bottom 3 bits (& 0b00000111) -> y = 7 (111)
 *   5. PORTD = (1 << 7) -> 0b10000000 -> LED on PD7 turns ON
 *
 * Iteration 2:
 *   1. 2053 * 9985 + 11389 = 20,510,594
 *   2. 16-bit wrap-around (mod 65536) = 63,362 (0xF782)
 *      Binary: 1111 0111 1000 0010
 *   3. Shift right 8 bits (x >> 8) -> high byte = 0xF7 (1111 0111)
 *   4. Mask bottom 3 bits (& 0b00000111) -> y = 7 (111)
 *   5. PORTD = (1 << 7) -> 0b10000000 -> LED on PD7 stays ON
 *
 * Iteration 3:
 *   1. 2053 * 63362 + 11389 = 130,095,575
 *   2. 16-bit wrap-around (mod 65536) = 19,863 (0x4D97)
 *      Binary: 0100 1101 1001 0111
 *   3. Shift right 8 bits (x >> 8) -> high byte = 0x4D (0100 1101)
 *   4. Mask bottom 3 bits (& 0b00000111) -> y = 5 (101)
 *   5. PORTD = (1 << 5) -> 0b00100000 -> LED on PD5 turns ON
 */