#include <avr/io.h> 
#include <util/delay.h> 


#define DELAY   100 

static inline uint8_t LFSR8_step(uint8_t random) ; 
static inline  uint16_t LFSR16(uint16_t random);

// static keyword keeps the current function  private to given .c or .h so id doens't cause linker collision if another file has function with same  name .

// inline: Tells the compiler, "Don't do a normal function call (pushing to the stack, jumping to an address, and returning)—just
//  paste the raw bitwise instructions directly where I call it." On an 8-bit AVR running at 16 MHz, this saves precious clock cycles and stack RAM.

// On AVR (Harvard architecture), compiled C code lives in Flash and executes directly from Flash—never loaded into RAM.
// inline means: "Don't branch (CALL/RET) or push a return address onto the RAM stack; paste and execute this sequentially right here in Flash."
// here , we are talking about static ram basically . 

int main(void){
  DDRD = 0xff ; 
  // uint16_t random = 123;  // can't initiatete to 0 other is ok . 
  uint8_t random = 113 ; 

  while(1){
    // random = LFSR16(random) ;   // we are shifting random here by 8 bit sine the output is of 16 bit , so doing <<8 , we shift by 8 bit baically . 
    // PORTD = (random >> 8) ; 

    random = LFSR8_step(random) ;    // this is for 8 bit directly . 
    PORTD = random ; 
    _delay_ms(DELAY) ; 
  }

  return 0; 


}



inline uint8_t LFSR8_step(uint8_t random){
    /*
     Takes an 8-bit number, takes one step in a () LFSR.
     [3, 4, 5, 7] is the set of taps for 8-bits that goes through
     the whole cycle before repeating.

     If you're really serious about randomness, you'll want a different
     algorithm.  In fact, this is a great demo of how "predictable"
     the "pseudo-random" sequence is.

     Note that this is not a very efficient way to code this up,
     but it's meant mostly for teaching and is plenty fast
     because the compiler does an OK job with it.
   */


   uint8_t tap1 = 1 & (random >>  3) ; 
   uint8_t tap2 = 1 & (random  >> 4) ; 
   uint8_t tap3 = 1 &  (random  >> 5) ; 
   uint8_t tap4 = 1 &  (random  >> 7); 

   uint8_t newBit = tap1^tap2^tap3^tap4 ; 
   random = ((random<<1) | newBit) ; 
   return random ;  


}


inline uint16_t LFSR16(uint16_t random){
  // 3 , 12 , 14 , 15 are maximal tap for 16 bits . 
  uint16_t tap1 , tap2 , tap3 , tap4 ; 
  tap4 = 1 & (random >> 15) ; 
  tap1 = 1 & (random >> 3); 
  tap2 = 1 & (random >> 12) ; 
  tap3 = 1 & (random >> 14) ; 

  uint16_t newBit = tap1^tap2^tap3^tap4 ; 
  random = ((random<<1) | newBit) ; 
  return random  ; 
}


// working , let's pass random  = 113 (01110001) 

// in first iteration : 
// in function LFSR8_step(113) 
// tap1 = (1 & (random >> 3)) we right shift by 3 bit so 113 (01110001) becomes 00001110 . 
// 1 & (00001110)  =  0 . 
// tap1 = 0 . 
// tap2 =  1 & (random>>4) gives ( 1 & (01110001 >> 4) ) =  ( 1 & 00000111) = 1 . 
// tap3 =  1 & (random>>5) gives (1 & (01110001 >> 5))  = ( 1 & 00000011) =  1 . 
// tap4 = 1 & (random >> 7) gives (1 & (01110001) >> 7) = ( 1 & 00000000) = 0 . 
// newBit = tap1^tap2^tap3^tap4 = 0^1^1^0 = 0 . 
// random = ((random<<1) | newBit) = (01110001 << 1) | 0 = 11100010 | 0 = 11100010 
// return 11100010 (226) 

// in main function we have random = LFSR_step(113) , main function random now gets 226 
// in main function , random = 226 . and the above process continues . 