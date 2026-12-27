#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <util/delay.h> 


int main(void){
  uint8_t i ; 
  DDRD = 0xff ; 

  while(1){
    for(i = 0 ; i<7 ; i++){
      PORTD = (1<<i) ; 
      _delay_ms(85) ; 

      PORTD |= (1<<(i+1)) ;  // turning on next light bulb  . 
      _delay_ms(85/2);

      PORTD &= ~(1<<i) ;//    turning off led light . 
    }


    for(i = 7 ; i>0 ; i--){
      PORTD = (1<<i) ; 
      _delay_ms(85) ; 

      PORTD |= (1<<(i-1)) ; 
    _delay_ms(85/2) ; 

     PORTD &= ~(1<<i) ;
    }
  }


  
}


// in while(1) inside first for loop . 
// first 0th index gets activated  so it becomes 00000001 . we wait for 85ms
// after 85 ms , we do OR with 1<<(i+1) so it is 00000001 | 00000010 so it becomes 00000011 . both bulb are lit up . 
// we run PORTD &= ~(1<<i) . so it becomes 00000010 , 

// now after 42ms(85/2) ms second loop runs  , now PORTD become 00000010 .  
// after waiting 85ms  , and doing OR with 00000100  it becomes 00000110 . 
// we run PORTD &= ~(1<<i) . so it becomes 00000100 ,

// this process continous , 
// i=2 loop:  00001100 .  and later it becomes 00001000 at end of loop. 
// i=3 loop: 00011000 .    later this becomes 00010000 at end of loop . 
// i=4 loop : 00110000  later this becomes 00100000 at end of loop  
// i = 5: 01100000 .   later this becomes 01000000 at end of loop . 
// i = 6: 11000000.   later this becomes 10000000 at end of loop. 


// in second for loop. 
// at i = 7 , we have basically  10000000. after 85ms . 
// PORTD |= (1<<(i-1) ) this gives us 10000000 | 01000000 = 11000000 . 
//  PORTD &= ~(1<<i) : on running this given sequence of bits bcomes 01000000. 

// at i = 6 . we have PORTD = 01000000. 
// on PORTD |= (<<(1-i)) gives us 01000000 | 00100000 = 01100000. 
//  PORTD &= ~(1<<i) -> this gives us 00100000

// i = 5: 00110000 and at end of loop it becomes 00010000 . 
// i = 4: 00011000 and at end of lopp it becomes 00001000 . 
// i = 3 : 000011000 and at end of loop it becomes 00000100 . 
// i = 2: 00000110 and at end of loop it becomes 00000010 . 
// i = 1: 00000011 and at end of loop it becomes 00000001 . 

