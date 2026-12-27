/*
  Space Invaders POV demo by Elliot Williams
  This version stores the displays in arrays,
  loops over their elements in a function.
*/

#include <avr/io.h> 
#include <util/delay.h> 
#define DELAY_TIME 10 

#define LED_PORT PORTD 
#define LED_DDR DDRD 



  uint8_t invaderData1[] = {
  0b01110000,
  0b00011000,
  0b11111101,
  0b10110110,
  0b00111100,
  0b00111100,
  0b00111100,
  0b10110110,
  0b11111101,
  0b00011000,
  0b01110000
};

uint8_t invaderData2[] = {
  0b00001110,
  0b00011000,
  0b10111101,
  0b01110110,
  0b00111100,
  0b00111100,
  0b00111100,
  0b01110110,
  0b10111101,
  0b00011000,
  0b00001110
};


void pause(void){
    
    for(int i = 0 ; i<5 ; i++){
      _delay_ms(DELAY_TIME) ; 
    }
}



void POVDisplay(uint8_t POVdata[] , uint8_t numberRows){
  
  for(int i = 0 ; i<numberRows ; i++){
    LED_PORT = POVdata[i] ; 
    _delay_ms(DELAY_TIME) ; 
  }

  pause() ; 
}


int main(void){
  LED_DDR = 0xff ;


  while(1){
    POVDisplay(invaderData1 , sizeof(invaderData1)/sizeof(uint8_t)) ; 
    POVDisplay(invaderData2 , sizeof(invaderData2)/sizeof(uint8_t)) ; 

  }

  return 0 ; 
}



/*
====================================================================
  FRAME 1: invaderData1 (Arms Down / Walking Pose 1)
====================================================================
Bit / Pin    Col: 0   1   2   3   4   5   6   7   8   9  10
--------------------------------------------------------------------
Bit 7 (PD7):      0   0   🟩  🟩  0   0   0   🟩  🟩  0   0
Bit 6 (PD6):      🟩  0   🟩  0   0   0   0   0   🟩  0   🟩
Bit 5 (PD5):      🟩  0   🟩  🟩  🟩  🟩  🟩  🟩  🟩  0   🟩
Bit 4 (PD4):      🟩  🟩  🟩  🟩  🟩  🟩  🟩  🟩  🟩  🟩  🟩
Bit 3 (PD3):      0   🟩  🟩  0   🟩  🟩  🟩  0   🟩  🟩  0
Bit 2 (PD2):      0   0   🟩  🟩  🟩  🟩  🟩  🟩  🟩  0   0
Bit 1 (PD1):      0   0   0   🟩  0   0   0   🟩  0   0   0
Bit 0 (PD0):      0   0   🟩  0   0   0   0   0   🟩  0   0
--------------------------------------------------------------------
Hex / Bin:       0x70 0x18 0xFD 0xB6 0x3C 0x3C 0x3C 0xB6 0xFD 0x18 0x70
*/

/*
====================================================================
  FRAME 2: invaderData2 (Arms Up / Walking Pose 2)
====================================================================
Bit / Pin    Col: 0   1   2   3   4   5   6   7   8   9  10
--------------------------------------------------------------------
Bit 7 (PD7):      0   0   🟩  0   0   0   0   0   🟩  0   0
Bit 6 (PD6):      0   0   0   🟩  0   0   0   🟩  0   0   0
Bit 5 (PD5):      0   0   🟩  🟩  🟩  🟩  🟩  🟩  🟩  0   0
Bit 4 (PD4):      0   🟩  🟩  🟩  🟩  🟩  🟩  🟩  🟩  🟩  0
Bit 3 (PD3):      🟩  🟩  🟩  0   🟩  🟩  🟩  0   🟩  🟩  🟩
Bit 2 (PD2):      🟩  0   🟩  🟩  🟩  🟩  🟩  🟩  🟩  0   🟩
Bit 1 (PD1):      🟩  0   0   🟩  0   0   0   🟩  0   0   🟩
Bit 0 (PD0):      0   0   🟩  0   0   0   0   0   🟩  0   0
--------------------------------------------------------------------
Hex / Bin:       0x0E 0x18 0xBD 0x76 0x3C 0x3C 0x3C 0x76 0xBD 0x18 0x0E
*/




