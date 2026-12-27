#define F_CPU 16000000UL
#include  <avr/io.h> 
#include <util/delay.h>  

int main(void){
  DDRD = 0xff ; 
  PORTD = 0 ; 

  while(1){
    PORTD = PORTD + 1; 
    _delay_ms(100) ; 
  }

  return 0 ;
  
}


//  8-Bit Binary Increment (Ripple Counter):
        // Adding 1 propagates carry bits from LSB (PD0) to MSB (PD7).
        // Each higher pin toggles at half the frequency (double the period) of the previous pin:
        //   PD0 (Bit 0): toggles every 100 ms  (full ON+OFF cycle = 200 ms)
        //   PD1 (Bit 1): toggles every 200 ms  (full ON+OFF cycle = 400 ms)
        //   PD2 (Bit 2): toggles every 400 ms  (full ON+OFF cycle = 800 ms)
        //   ...
        //   PD7 (Bit 7): toggles every 12.8 s  (full ON+OFF cycle = 25.6 s)
        //
        // 4. Unsigned 8-Bit Wrap-Around:
        // At 0b11111111 (255), adding 1 sets the 9th Carry Flag (C) in SREG and wraps PORTD back to 0b00000000.