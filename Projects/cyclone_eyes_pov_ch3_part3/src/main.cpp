/*

Cylon eyes actually turns out to be a decent POV routine.
The only change here is in DELAYTIME.
// change delaytime to 100ms you will see the leds turning on while going to left and coming back . 

 */


 #include <avr/io.h> 
 #include <util/delay.h> 

 int main(void){

  uint8_t i = 0 ; 
  DDRD = 0xff ; 

  while(1){
    while(i<7){
      
      PORTD =   (1<<i)   ; // illuminate only ith pin . 
      _delay_ms(10) ;
      i = i+1 ; 
    }


    while(i>0){

      PORTD = (1<<i) ; 
      _delay_ms(10) ;
      i = i-1 ;
    }
  }


  return 0 ;
 }


