#define F_CPU 16000000UL 
#include <avr/io.h> 
#include <util/delay.h> 

int main(void){

  DDRD = 0b11111111  ; 
  PORTD = 0 ; 
  uint8_t i = 0 ; 

  while(1){
    for( i = 0 ; i<7 ; i++){
      PORTD = (1<<i) ; 
      _delay_ms(100) ; 
    }

    for( i = 7 ; i>0 ; i--){
      PORTD = (1<<i) ;
      _delay_ms(100) ; 

    }
  }

  return 0 ;
}