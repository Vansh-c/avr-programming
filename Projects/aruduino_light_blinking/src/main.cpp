#define F_CPU 16000000UL // 16 MHz external crystal on standard Uno.there is specific crystal called quartz crystan on arduino uno which basically vibrates.
// the virbation creats steday electric pulse acting like metronome for electrical circuit . This is the oscillator.  
// by saying above line we are telling cpu compiler that this chip inside arduino uno runs for 15Mhz . 
// in 16000000UL(unsigned long) we use UL as our so called arduino register can take 8 bytes  , 16Mhz is long so we forcefully allocate it inide . 
// in short " we are telling cpu to match it's clock cycle with arduino" . if we do no do this , cpu don't know how to make dealy properly . 
#include <avr/io.h>  
#include <util/delay.h> //to freeze execution for an exact number of milliseconds (_delay_ms) or microseconds (_delay_us)
#include <stdint.h>

// #include <avr/io.h>  it gives basiclaly human reaable names to microcontrollers memroy addresses.  defines hardwaare registers (DDRB , PORTB) and bit positions (PB4 , PB5)   


#define LED PB0   // bit position 0 arduino position bit 8 . 
#define LED_DDR DDRB // direction register for PORTB (address 0x24) controls input / output mode . DDRB stands for data direction register B .  
#define LED_PORT PORTB   // output register for PORTB (address 0x25) sets  HIGH(5v) or LOW(0v) . 


// now PB0 to PB5  handles pin from 8 to pin 13 (PB0 is 8 , PB1 is 9 .... PB5 is 13) 
// PD0 to PD7 handles pin from 0 to 7 . (PD) is 0 , PD1 is 1 ... PD7 is 7th pin) . 


#define DELAY_TIME 200 

#define setBit(sfr  , bit)    (_SFR_BYTE(sfr) |=  (1<<bit))  
// what above lines says . 
// sfr: this is special function register . it takes addrss you want to manipulae like from PORTB or DDRB . sfr variable represents address 0x24.
// bit: bit position from 0 to 7 (like PB4 or PD2 ) 
// _SFR_BYTE(...) : typecaset to be dereferenced .Forces the hardware address sfr to be read/written as a volatile 8-bit memory location: *(volatile uint8_t *)(sfr).
// note: sfr is 0x24 which is 36 which is number ,hence we typecast it into   (volatile uint8_t *) . volatile means telling cpu 
// volatile measn "teh data at this addrss can change outside of cpu's direct execution flow via external pins/hardware and writes to it must happen immediately. Dont optimize  read or cache write in registers"
// *(volatile uint8_t  *)(sfr): this tells to derefence this address and get the byte value stored at this address. 

// 1<<bit : bit mask shifts bits to left position like if I do 1<<4 than it becomes  00010000

// What is sfr?
// sfr stands for Special Function Register.
// In C on a computer, memory addresses hold variables. 
//In a microcontroller, the CPU uses certain memory addresses to control physical peripherals (pins, timers, serial ports). These dedicated memory locations are called Special Function Registers.
// DDRB is an SFR (address 0x24 on ATmega328P).
// PORTB is an SFR (address 0x25).
// PINB is an SFR (address 0x23).
// DDRD is an SFR (address 0x2A).

#define clearBit(sfr, bit)    (_SFR_BYTE(sfr)) &= ~(1<<bit) 
#define togglebit(sfr , bit)    (_SFR_BYTE(sfr)) ^= (1<<bit)  



int main(void){

    uint8_t countdown = 10 ;   // this is embedded system equivalent of int countdown = 10 , int here consumes 2 bytes , uint8_t consumes 1 byte with having max character till 255. 
    setBit(LED_DDR , LED) ; 

    while(countdown>0){
    setBit(LED_PORT , LED) ; 
    _delay_ms(DELAY_TIME) ; 

    clearBit(LED_PORT , LED) ; 
    _delay_ms(DELAY_TIME) ;
    countdown-- ; 
    }

    return 0 ;
}


// concept 
// #define setBit(sfr  , bit)    (_SFR_BYTE(sfr) |=  (1<<bit))  
// here , atmega328 is  8 bit microcontroller , hence we have bits from -> 7 6 5 4 3 2 1 0 . 
// if bit = 7 , if causes 1<<7 which affect 7th position of basiclaly as it produces binary 10000000. 
// if bit>=8, it causes undefined behaviour.  

// WALKTHROUGH. 
// step 1. 
// now since we defined our setBit(LED_DDR , LED) ;  
// about DDRB DDRB (Data Direction Register B): This strictly controls the Direction (Input or Output).
// Writing a 1 makes the pin an Output (it pushes electricity out).
// Writing a 0 makes the pin an Input (it listens for electricity coming in).
// LED_DDR is basically register which is used to find the byte from DDR. 
// now LED is bit which is LED is defined above as PB0 which is 0th bit.. 
// now setBit does is cpu of my computer read DDRB , perform or operation and writes back as 00000001 . 

// Physical Result: Bit 0 of DDRB becomes 1. In hardware, setting a DDR bit to 1 connects the output driver transistors to physical pin PB0 (Arduino Pin 8).
// The pin is now an OUTPUT. All other pins (PB1–PB7) remain in whatever input/output state they were before.

// step 2: setBit(LED_PORT , LED) ; 
// about PORB: PORTB (Port Data Register B): This strictly controls the Voltage State (High or Low).
// If DDRB made the pin an Output, writing a 1 to PORTB blasts 5 Volts out of the pin (turns the LED ON).
// Writing a 0 drops it to 0 Volts (turns the LED OFF).
// inside this setBit , cpu performs 1<<0 which is 00000001 . 
//cpu performs PORTB != 00000001 . 
// Physical Result: Bit 0 of PORTB becomes 1. The chip connects physical pin PB0 (Arduino Pin 8) to $V_{CC}$ (+5V).
// Current flows through the LED, and the LED turns ON


// step3 :    _delay_ms(DELAY_TIME);
// The CPU executes a precise calibrated loop of empty clock cycles (NOPs) for 200 milliseconds. Pin PB0 stays held at +5V during this entire pause.


// step4: clearBit(LED_PORT, LED);
// inside clearBit functio , 1<<0 is 00000001 . 
// than we do negation 11111110 . 
// than we perform and operation , from step 2 we have inside PORTB addres value 00000001 . and on doing and operation with 11111110 it  becomes 00000000. 


// step5: _delay_ms(DELAY) the loop basically plays again like that. 