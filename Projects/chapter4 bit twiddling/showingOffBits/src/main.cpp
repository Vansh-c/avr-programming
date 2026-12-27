#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <avr/power.h> 
#include <util/delay.h> 


#define DELAY_TIME 85 
#define LED_PORT PORTD 
#define LED_DDR DDRD 


int main(){

  uint8_t i ; 
  uint8_t repetations;  
  uint8_t whichLed ; 
  uint16_t randomNumber ; 

  LED_DDR  = 0xff ;   // all  leds configured  for output . 

  while(1){

    for(i =0 ; i<8 ; i++){
      LED_PORT |= (1<< i) ;   // turning on the i'th  pin . 
      _delay_ms(DELAY_TIME) ;   // wait . 
    }


    for(i = 0 ; i<8 ; i++){
      LED_PORT &= ~(1<<i) ;     // shutting i'th  pin . 
      _delay_ms(DELAY_TIME) ; 
    }

    _delay_ms(5*DELAY_TIME) ; 

   for(i = 7  ; i<255 ; i--){
    LED_PORT |= (1<<i) ; 
    _delay_ms(DELAY_TIME) ; 
   }



   for(i= 7 ; i<255 ; i--){
    LED_PORT &= ~(1<<i); 
    _delay_ms(DELAY_TIME) ; 
   }

   _delay_ms(5*DELAY_TIME) ; 


   for(repetations = 0 ; repetations < 75; repetations++){
     randomNumber = 2053*randomNumber + 13849 ; // some english uncle theorem , it should be a*x +  c where a-1 should be divisible by 4 and c is any odd number(coprime of 2  , which measn gcd of 2 and odd number shold be 1 which is always true. )
     // for sanity , in  formulay ax +c , c can be any odd number that's it . 
     // you can pick a = 4097 (a-1= 4096 divisible by 4 !) and  c = 15433 it works same . 

     whichLed = (randomNumber >> 8)  &  (0b00000111) ;  // here ....  we take basically last 3 bits which are random between 0 - 7 . 
     LED_PORT ^= (1 << whichLed) ;  // we on the  led with this basically ...... 
     _delay_ms(DELAY_TIME) ; 
   }

   LED_PORT  = 0 ;   
   _delay_ms(5*DELAY_TIME) ; 


  }

  return 0 ;
}


// --- INITIAL STATE ENTERING ONE PASS OF while (1) ---
// Assume:
// LED_DDR  = 0b11111111;   // All 8 pins on PORTD/PORTB configured as outputs
// LED_PORT = 0b00000000;   // All 8 LEDs currently OFF
// uint16_t randomNumber = 0x1234; // (4660 in decimal)
// uint8_t i, repetitions, whichLed;

// =========================================================================
// LOOP 1: Sweep Left (Bit 0 -> Bit 7)
// Moves a single lit LED from pin 0 up to pin 7 one step at a time.
// =========================================================================

// in second loop we still have basiclaly all leds on lik 0b11111111. 
//  in iteration 1we turn off 1th bit so it becomes 0b11111110 . 
// and so on ....... 

// next 3rd loop beahve same here for(i = 7 , i<255 , i--) it means   we basically on the 7th bit , than 6bit and so on ..... 
// when we hit i = -1 ,  LED_PORT  |= (1<<-1) = LEDPORT = (00000000 | 11111111) = 255 hence loop breaks . 
// note:  here 11111111 is 2's compleemnt of -1 ..... computer alu read unsigned interger . 


// 4th  loop baiclaly closes light from 7th bit back to 0 . 


// 5th loop is interst ing in  first loop first of all we have initialy random number 0x1234( we can take any other number like 0x5678) 
// here 0x1234 = (0001 0010 0011 0100) 
// now we do in  first iteration below  steps 
// step1: randomnumbre = 2053*randomnumber + 13849 ... 
// step2: whichLed = (randomnumber>> 8) & 0b00000111 to get the random bit we wnt to light up  . 
// PORTD ^= randomNumber ( we want to preserve the number basically  so we dont here do or operation we use xor) . 
//  this happens  75 times , LED_PORT (PORTD) cahnces  75 ims after that we keep PORTD to 0 . 