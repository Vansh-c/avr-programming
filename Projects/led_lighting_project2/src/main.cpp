#define F_CPU 16000000UL  

#include <avr/io.h> 
#include <util/delay.h> 
#include <stdint.h> 

#define LED1 PD0    // 0th pin
#define LED2 PB0   // 8th pin 


#define LED_DDR1 DDRD
#define LED_DDR2 DDRB
#define LED_PORT1 PORTD
#define LED_PORT2 PORTB
#define DELAY_TIME 500 

#define setBit(sfr , bit)       _SFR_BYTE(sfr) |= (1<<bit)  // this is purset form instead of using __SFE_BYTE(sfr) |= 1<<bit . 
#define clearBit(sfr , bit)    _SFR_BYTE(sfr)  &= ~(1<<bit)  
#define ToggleBit(sfr , bit)   _SFR_BYTE(sfr)  ^= (1<<bit)  


int main(void){

    uint8_t countdown= 20 ; 
    setBit(LED_DDR1 , LED1) ; 
    setBit(LED_DDR2 , LED2) ;

    while(countdown > 0){
        setBit(LED_PORT1 , LED1) ; 
        clearBit(LED_PORT2 , LED2) ; 

        _delay_ms(DELAY_TIME) ; 

        clearBit(LED_PORT1 , LED1) ; 
        setBit(LED_PORT2  , LED2) ; 

        _delay_ms(DELAY_TIME); 

        countdown-- ; 
    }

    clearBit(LED_PORT1 , LED1) ; 
    clearBit(LED_PORT2 , LED2) ; 


    return 0 ; 
}


// above is industry grade . the below code is pure form of above code . 

// #define F_CPU 16000000UL  

// #include <util/delay.h> 
// #include <stdint.h> 
// // Notice: We don't even need <avr/io.h> anymore because you are doing it yourself!

// #define LED1 0    // PD0 is bit 0 of Port D
// #define LED2 0    // PB0 is bit 0 of Port B

// // RAW MEMORY ADDRESSES (From the ATmega328P Datasheet)
// #define RAW_DDRB  0x24 
// #define RAW_PORTB 0x25 
// #define RAW_DDRD  0x2A 
// #define RAW_PORTD 0x2B 

// #define DELAY_TIME 500 

// // Your purest form macros (Added parentheses around sfr for macro safety)
// #define setBit(sfr, bit)       (*(volatile uint8_t *)(sfr) |= (1<<(bit)))  
// #define clearBit(sfr, bit)     (*(volatile uint8_t *)(sfr) &= ~(1<<(bit)))  
// #define toggleBit(sfr, bit)    (*(volatile uint8_t *)(sfr) ^= (1<<(bit)))  

// int main(void){

//     uint8_t countdown = 10; 
    
    // //  Setup Phase: Correctly matching the pins to their raw ports
    // setBit(RAW_DDRD, LED1); 
    // setBit(RAW_DDRB, LED2); 

    // while(countdown > 0){
    //     setBit(RAW_PORTD, LED1); 
    //     clearBit(RAW_PORTB, LED2); 

    //     _delay_ms(DELAY_TIME); 

    //     clearBit(RAW_PORTD, LED1); 
    //     setBit(RAW_PORTB, LED2); 

    //     _delay_ms(DELAY_TIME); 

//         countdown--; 
//     }

//     // Turn both off at the end
//     clearBit(RAW_PORTD, LED1);
//     clearBit(RAW_PORTB, LED2);

//     return 0; 
// }