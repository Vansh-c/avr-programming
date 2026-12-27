#include <avr/io.h> 
#include <util/delay.h> 

#define DELAY_TIME 85 
#define LED_PORT PORTD 
#define LED_DDR DDRD 
#define LED_PIN PIND

int main(){
  uint8_t i = 0 ; 
  LED_DDR = 0xff ; 


while(1){
  while(i<7){
    LED_PORT = (1<<i) ; 
    _delay_ms(DELAY_TIME); 
    i += 1; 
  }


  while(i>0){
    LED_PORT = (1<<i) ; 
    _delay_ms(DELAY_TIME); 
    i-=1 ; 
  }
}


  return 0 ; 
}