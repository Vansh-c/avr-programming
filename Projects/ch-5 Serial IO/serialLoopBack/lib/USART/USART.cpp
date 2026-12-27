/*
  Quick and dirty functions that make serial communications work.

  Note that receiveByte() blocks -- it sits and waits _forever_ for
   a byte to come in.  If you're doing anything that's more interesting,
   you'll want to implement this with interrupts.

   initUSART requires BAUDRATE to be defined in order to calculate
     the bit-rate multiplier.  9600 is a reasonable default.

  May not work with some of the older chips:
    Tiny2313, Mega8, Mega16, Mega32 have different pin macros
    If you're using these chips, see (e.g.) iom8.h for how it's done.
    These old chips don't specify UDR0 vs UDR1.
    Correspondingly, the macros will just be defined as UDR.
*/


#include <avr/io.h> 
#include "USART.h" 
#include <util/setbaud.h> 


void initUSART(void){                // this function requires setbaud.h included above . 
  UBRR0H = UBRRH_VALUE ;   // defined in setBaud.h .  // upper 4 bits of UBRR0 (total 16 bits , first 4 are 0000 and next 4 (11-8 ) are used) . always write this first before setting lower bits .
  UBRR0L = UBRRL_VALUE  ;   // next 8 bits . 

  #if USE_2X  // here USE_2X is compile time 0 or 1 built inside <util/setbaud.h> 
     (UCSR0A |= (1<<U2X0)) ;   // we enable 1st bit in status register ucsr0a . 
  #else  
     (UCSR0A  &= ~(1<< U2X0))   ;   // we are clsoing the 1st bit of ucsr0a which represent normal or double mode speed baud rate .  

  #endif 
       (UCSR0B =  (1<<TXEN0) | (1<<RXEN0));  
       (UCSR0C = (1<< UCSZ01) | (1<< UCSZ00)) ;  // 8 data bits ,1 stop bit . 

}

// what initUSART() function does 
// initUSART() configures the ATmega328P’s hardware serial port (USART0) at the register level 
// so your microcontroller can send and receive bytes over pins PD0 (RX) and PD1 (TX).

// UBRR0 is  (Usart Baud Rate Register 0)  is a 16 bit (actually 12 bit usable ) hardware down counter that divides your CPU_clock (F_CPU) to exact clock speed needed for serial communication. 
// bz  arduino is 8 bit register (0 - 255) , hence we need to store larger values like 16 bit (0- 4095) . 
//  UBRR0 is actually 16 bit register split into 2 layers 
// 1. UBRR0H (high byte) : from bits 8 to 11 , reaminng 4 bits arent used and kept 0000 . 
// 2. UBRR0L(low byte) : holds the lower 8 bits (0- 7) . 

// arduino uno runs at 16 Mhz which is too fast ... to shift out serial bits direclty . 
// for Every cpu clock  tick , usart decrements the counter loaded  with the value stored in UBRR0 . 
//When counter hits 0 ,it generates one baud clock tick and automatically reloads value from UBRR0 . 


// BAUD = F_CPU / (16 x (UBRR0 + 1)) for normal mode . 
// BAUD = F_CPU/ (8 x (UBRR0 + 1)) for double speed mode . 
// Oversampling (16x vs 8x ): reciver doesn't sample the RX once per bit it samples multiple times per bit to find exact sample  of incoming pulse and  reject electrical noise . 
// U2X0 is basically very 2nd bit(1st indexed bit) of UCSR0A register. 
// Normal mode (U2X0 = 0 ) : UBRR0 = (F_CPU) / (16x BAUD) - 1 . the hardware generates 16 baud ticks per serial bit . 
// Double speed mode (U2x0 = 1): UBRR0 = (F_CPU)/ (8 x BAUD) - 1 . The hardware generates 8 baud ticks per serial bit . 
// if for normal mode for baud = 9600  , than UBEE0 =  103 (0 - 103) so aftr basically per time interval 104 bits can be transmitted. 

// Total cpu ticks per 1  bit = 104x16 =  1664 cpu ticks . this means ...  it takes 1664 pulse to transmit 1 bit . 
//  (16000000 ticks/sec) / (1664 ticks/bit )  =  9615.38 bits/sec . so we send total 9615 bits per second .  
// tick: a tick is a single pulse of microcontroller heartbeat (one rising and falling cycle of crystall occilator sitting on arduino's uno board .) 
//   so basically , 16000000 / 104 = 153846 pulses per second or frequency . 


//  --------------- NOTES-----------------------
// let BAUD == 115200 bps . 
// if U2X0 == 0 . normal mode basically 
//     UBRR0 = 16000000/(16*115200) - 1 =  7.68 (rounsd to 8).
// plug 8 in actual baud rate = 16000000/(16 * 9) = 111111 bps ... thats -3.5 % timing error , which causes garbled characters as uart starts falling over ~2% error . 

// if U2X0 == 1 , double mode here 
//    UBRR0 =16000000/(8*115000) = 16.36 rounds to 16 . 
// plug 16 back in actual baud rate = 16000000/(8 * 17) = 117647 , which is +2.1% error . 
// thre tradeoff with double mode is less noise tolerance basically .  



// --------------------------- real InitUsart() explanation ---------------------- 

// UBRR0 is 12 bit number basically it has higher bits (UBRR0H) and lower bits (UBRR0L) . UBRR0H has bits from (11-8) rest are 0000 . while UBRR0L has all 8 bits (7-0). 
//  UBRR0H = UBRRH_VALUE ;   // defined in setBaud.h .  // upper 4 bits of UBRR0 (total 16 bits , first 4 are 0000 and next 4 (11-8 ) are used) . 
// UBRR0L = UBRRL_VALUE  ; // bitsfro 7 - 0 are useful  .
// in <avr/io.h> 


// #if / #else / #endif runs before compilation (in the C preprocessor)
// USE_2x is basically set is by setBaud ... it is 1 for baud rates (ex: 2400 , 4800, 9600 , 19200 , 38400) this baud rates have less than 2% error rates.
// and 0 for high baud rates(like 57200 ,115200) this baud rates have greater than 2% error rates . 
// basically inside <avr/io.h> contains #define U2X0 1  or maybe 0 depending on baud and cpu (for this case , let's assume 1 !) . 
 
// #if USE_2X , here USE_2X is a compile time 0 or 1 craeted inside <util/setbaud.h> . say its 1 than 
//        (UCSR0A |= (1<<U2X0)) ;  // U2X0 is bit used to set normal or double clock speed mode for baud rate we studied above. (u2x0 value is constnat which is 1) .   
//   the 1st indexed bit or 2nd bit of ucsr0a is basically U2X0 basically ..... which is bit repreesnting normal speed mode (16x oversampling) or double clock  speed  mode (8x oversampling) . 

// # else , thhis condition is trigger if USE_2X is false . 
// in this part   (UCSR0A  &= ~(1<< U2X0))   ;   first u2x0 is constant (bit 1 on ucsr0a register) , 1<<1 (U2X0 = 1 , bz first always if condition is triggered.) = 10 or (1b00000010) . 
// negatio gives use 1b11111101 and UCSR0A & (11111101) = (xxxxxx1x) & (11111101) = xxxxxx0x to off the  UCSR0A flag for normal mode.


// about UCSR0B . 
// UCSR0B stands for (usart control and status register 0 B).  its Main ON/OFF switches & interrupts (turns Transmitter/Receiver hardware on, enables interrupts).
// when PD1 and PD0 act as i/o pins . Setting bits in UCSR0B hands control from normal portD to usart hardware . 
// TXEN0 (Transmitter Enable 0): Bit 3. Setting this to 1 turns on the UART transmitter circuitry and takes over pin PD1 (TX).
// RXEN0 (Receiver Enable 0): Bit 4. Setting this to 1 turns on the UART receiver circuitry and takes over pin PD0 (RX).

// UCSR0B = (1 << TXEN0) | (1 << RXEN0);
// Writes 0b00011000 (0x18) -> turns ON both TX and RX, and forces all interrupts & 9-bit mode to 0.
// (1<< TXEN0) = 1 << 3 = 0b00000100 
// (1 << RXEN0) = 1 << 4 = 0b00001000 
// UCSR0B = (1 << TXEN0) | (1 << RXEN0) = (0b00000100 | 0b00001000 ) = 0b00001100 . 


// about UCSR0C : 
// UCSR0C (stand for usart control and status register 0 c) : This line sets the serial data frame rules to 8N1 (8 data bits, No parity, 1 stop bit)—the standard protocol that your computer's Serial Monitor expects.
// When you set UCSZ01 = 1 and UCSZ00 = 1, you aren't sending 8 bytes—you're telling the UART: "Each character I send is 8 bits (1 byte) wide."
// UCSZ01 (2nd bit ) (usart character size 01) , UCSR00(1 bit) (usart character size 0) and together with UCSZ02 (in UCSR0B)  , we set byte width we are telling reciver how much byte to recieve . 
// currently ucsr0b is set t0 0 . 
// so UCSZ02 , UCSZ01 and UCSZ00 forms basically 011 which is saying to reciever that it will be recieving 8 bits . 
// (UCSR0C = (1<< UCSZ01) | (1<< UCSZ00)) 
// (1 << UCSZ01) = 1 << 2 = 0b00000100 , 
// (1 << UCSZ00) = 1 << 1 = 0b00000010 . 
// (UCSR0C = (1<< UCSZ01) | (1<< UCSZ00)) =  ob00000110 . 




void transmitByte(uint8_t data){
  loop_until_bit_is_set(UCSR0A , UDRE0) ;   // wait for empty transmitt buffer . 
  UDR0 = data;     // send data
}

// transmitByte writes each byte basically into UDR0 . 

// Line 1: loop_until_bit_is_set(UCSR0A, UDRE0);
//         - Expands to an empty while loop: while (!(UCSR0A & (1 << UDRE0))) {}
//         - Pauses the CPU until the UDRE0 flag (Bit 5 of UCSR0A) flips to 1.
//         - UDRE0 = 1 means the transmit box (UDR0) is EMPTY and safe to load.
//         - UDRE0 = 0 means the box is still FULL (if we didn't wait, our 16 MHz CPU would
//           overwrite the old byte before it finished shifting out at 9600 baud).
//
// Line 2: UDR0 = data;
//         - Drops our 8-bit byte into the transmit box (UDR0).
//         - Hardware immediately sets UDRE0 = 0 (box full), moves the byte into the hidden
//           Transmit Shift Register (which flips UDRE0 back to 1 so the next byte can queue up),
//           wraps it in [Start bit + 8 Data bits + Stop bit] per UCSR0C, and shifts it out pin PD1.




uint8_t receiveByte(void){
  loop_until_bit_is_set(UCSR0A , RXC0) ;   // wait for incoming data . 
  return UDR0 ;     // return register value . 
}

// Line 1: loop_until_bit_is_set(UCSR0A, RXC0);
//         - Expands to: while (!(UCSR0A & (1 << RXC0))) {}
//         - Pauses the CPU until the RXC0 flag (Bit 7 of UCSR0A) flips to 1.
//         - RXC0 = 1 ("Receive Complete") means a full byte has arrived on pin PD0 (RX), passed
//           the Start/Stop bit checks, and is sitting inside the receive box (UDR0).
//         - RXC0 = 0 means nothing new has arrived yet (blocking function — CPU waits here forever
//           until a byte arrives).
//
// Line 2: return UDR0;
//         - Reads and returns the 8-bit byte from the receive box (UDR0).
//         - Reading UDR0 automatically clears RXC0 back to 0 so the hardware knows you grabbed it
//           and is ready to catch the next incoming byte.


// here are bunch of useful printing commands . 

void printString(const char myString[]){
  uint8_t i = 0 ; 

  while(myString[i] != '\0'){
    transmitByte(myString[i]) ; 
    i++ ; 
  }
}

// its simple .. basically while myString[i] doenst reach end transmitByte . 
// transmitByte writes back each byte into udr0 register .


void readString(char myString[] , uint8_t maxLength){
  char response ; 
  uint8_t i ; 

  i = 0 ; 

  while(i<(maxLength - 1)){
    response = receiveByte() ; 
    transmitByte(response) ; 

    if(response == '\r' || response == '\n') break ;     // enter button pressed , than it marks the end . 
    else{
      myString[i] = response ;   // adding response t myString . 
      i++ ; 
    }
  }

  myString[i] = 0 ; 
}

// inside while loop ... cpu sends byte over usb to arduio do pd0  which response stores it and also  stored inside udr0. 
// than given byte is transmitted back to cpu from pd1 . 



void printByte(uint8_t byte) {
              /* Converts a byte to a string of decimal text, sends it */
  transmitByte('0' + (byte / 100));                        /* Hundreds */
  transmitByte('0' + ((byte / 10) % 10));                      /* Tens */
  transmitByte('0' + (byte % 10));                             /* Ones */
}

// ex" 'A' is basically 065 
// trasnmitByte('0' + (065/100)) = '0' is transmitted . 
// than  transmitByte('0'+ (065/10)%10) than 6 is transmitted . 
// transmitByte('0' + (065%10)) hence 5 is  transmitted .  

void printWord(uint16_t word) {
  transmitByte('0' + (word / 10000));                 /* Ten-thousands */
  transmitByte('0' + ((word / 1000) % 10));               /* Thousands */
  transmitByte('0' + ((word / 100) % 10));                 /* Hundreds */
  transmitByte('0' + ((word / 10) % 10));                      /* Tens */
  transmitByte('0' + (word % 10));                             /* Ones */
}

// 12345 / 10000 = 1       -> '0' + 1 = '1' (ASCII 49)
// (12345 / 1000) % 10 = 2 -> '0' + 2 = '2' (ASCII 50)
// (12345 / 100) % 10 = 3  -> '0' + 3 = '3' (ASCII 51)
// (12345 / 10) % 10 = 4   -> '0' + 4 = '4' (ASCII 52)
// 12345 % 10 = 5          -> '0' + 5 = '5' (ASCII 53)
// Note: If you pass a smaller number like printWord(42), it pads with zeros and prints "00042"


void printBinaryByte(uint8_t byte){
  uint8_t bit  ; 

  for(bit = 7 ; bit< 255 ;  bit--){
       if(bit_is_set(bit , byte)) transmitByte('1') ; 
       else transmitByte('0') ;
  }
}

// bit_is_set is helper micro which checks whether single bit inside byte or register is 1 or not . 
// under the hood it runs byte & (1 << bit) . 
// ex: this act as bit mask ... say bit goes from 7..... 0 .
// here .. say 'A' is there which is 065 .
//  bit_is_set(7 , 65) = byte & (1 << 7) = 01000001 & (0b10000000) = 0 , 
// net bit becomes 1 . ...and so one its basically bitmasking so bits are passed from here. 

char nibbleToHexCharacter(uint8_t nibble){  // this function converts 4 bits into hexadecimal . 
  if(nibble  < 10) return ('0' +  nibble) ; 
  else return ('A' + nibble - 10) ; 

}

// ex: 1000 is there than nibble is basically less than 10 , so we return '0' + 8 = '8' . 
// say 1100 (12) than we go to else condition . 'A' + 1100(12) - 10 = 065 + 2 = 067 = 'C' is returned . 

void printHexByte(uint8_t byte){   // this funtion prints a  byte as its hexadecimal equivalent .
  uint8_t nibble ; 
  nibble = (byte & 0b11110000) >> 4 ; 
  transmitByte(nibbleToHexCharacter(nibble)); 
  nibble = (byte & 0b00001111) ; 
  transmitByte(nibbleToHexCharacter(nibble)) ; 
}

uint8_t getNumber(uint8_t byte){
    // Gets a numerical 0-255 from the serial port.
  // Converts from string to number

  char hundreds = '0' ; 
  char tens = '0' ; 
  char ones = '0' ; 
  char thisChar = '0' ; 


  // doing shiftover . 

  do{
    hundreds = tens ; 
    tens = ones ; 
    ones = thisChar ; 
    thisChar = receiveByte() ; 
    transmitByte(thisChar) ; 

  }while(thisChar != '\r' || thisChar != '\n') ; 

   return (100 * (hundreds - '0') + 10 * (tens - '0') + ones - '0');
}

// --- PASS 1: shifts ['0', '0', '0'] -> reads '1' -> not '\r', loops again ---
    // --- PASS 2: shifts ['0', '0', '1'] -> reads '3' -> not '\r', loops again ---
    // --- PASS 3: shifts ['0', '1', '3'] -> reads '7' -> not '\r', loops again ---
    // --- PASS 4: shifts ['1', '3', '7'] -> reads '\r' -> matches '\r', EXITS! ---

    // Now: hundreds = '1', tens = '3', ones = '7'
  // Subtracting '0' (48) converts ASCII chars to real math digits:
  // 100 * ('1' - '0')  +  10 * ('3' - '0')  +  ('7' - '0')
  // = 100 * 1          +  10 * 3          +  7
  // = 137!