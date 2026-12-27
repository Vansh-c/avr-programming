/* Functions to initialize, send, receive over USART

   initUSART requires BAUD to be defined in order to calculate
     the bit-rate multiplier.
 */

 #define BAUD 9600  // BAUD is communicatio speed  basically . on on ardunoi we have 2 wires (pd1/TX sends data out ) and (PD0/RX to reciver data) 
 // there is no third wire to eep PD1 and PD0 in sync. 
//  Why BAUD 9600 is mandatory: Imagine your Arduino sends eight 1s in a row (11111111). On the wire, 
//that just looks like one long continuous 5V high voltage signal—there are no gaps or pulses between the bits.
//The hardware timer problem: Your Arduino's CPU ticks at 16,000,000 times per second (F_CPU = 16000000UL), which is way too fast for 9,600 baud. 
//The UART hardware needs to divide that 16 MHz clock down so it sends 1 bit every 9,600th of a second.

// What <util/setbaud.h> calculates: Inside USART.c, <util/setbaud.h> plugs 16000000 and 9600 into the hardware datasheet formula: 
// UBRR0 = 16000000/ (16x9600) - 1. 

// why in above formula 16 x .... in denominator ? 
// - The ATmega328P UART receiver hardware operates at 16x the baud rate (16 internal clock ticks per bit).
// - On a falling edge (Start bit), the hardware counts 8 ticks to verify the Start bit at its center (ticks 7, 8, 9).
// - Afterward, it samples every subsequent data bit and Stop bit once every 16 ticks (at the center of each bit).
// - If Double Speed Mode is enabled (U2X0 = 1 in UCSR0A), the hardware uses 8x sampling instead, changing 16 to 8.
// it takess total 104 ticks(104 us) basiclaly to transmit 1 baud (OR bit) out of 9600 

// if uart tried to push bits out at raw 16 Mhz the signal would change so fast that wire capacitance , electrical noise and  slight timing difference turn the bits into unreadable mush . 
// By slowing the rate down to 9,600 bits per second (bundling ~1,667 fast CPU ticks into one $104\ \mu\text{s}$ bit window), you increase the duration of each bit so the voltage settles cleanly and the receiver has plenty of time to sample the dead center with high accuracy
// we divide by 16 bz uart hardware limitable it clicks 16 times to register 1 bit . 
// so instead of transmitting 1mbps ((160000000/16) - 1)  we basically transmit 9615 bps ((16 Mhz)/(16x 9600) - 1 )

// in this above formula: The 16 × in the denominator: The UART receiver hardware samples every incoming bit 16 times (instead of once) to filter out electrical noise and find the exact center of the bit. 
// So the clock has to tick 16 times faster than 9600 (16 × 9600 = 153,600 ticks per second).
// The - 1 at the end: Hardware counters count starting from 0 instead of 1 (0 up to 103 equals 104 total ticks). 
// You never have to calculate or type 103 yourself—writing #define BAUD 9600 lets <util/setbaud.h> do that exact math automatically and load 103 into UBRR0.

#define USART_HAS_DATA bit_is_set(UCSR0A, RXC0) 
// UCSR0A (usart control and status regisetre 0A) : it is 8 bit hardware status regiter inside  atmega328A just like PORTB and DDRD . instead of physically controling physical pins its bit report what uart hardware is currently doing . 
// RXC0(recieve complete 0) : The bit number 7 (inside UCSR0A) the hardware automatically flips to 1 the instant full byte finishes arriving on 
//                            PD0  (RX)  and is sitting on UDR0 waiting to be read . RXC0 is constant numbr representing bit position its value is 7. (constant)

// bit_is_set() is a built-in <avr/sfr_defs.h> macro (automatically included by <avr/io.h>) that expands to a bitwise AND check: (UCSR0A & (1 << RXC0)) = (ucsr0a & (1<<7)) = (01..... && (10000000)) = 10000000. 
// If no data arrived yet: Bit 7 (RXC0) of UCSR0A is 0, so the expression evaluates to 0 (false).
// If a byte arrived: The UART hardware sets bit 7 (RXC0) of UCSR0A to 1, so the expression evaluates to non-zero (true).


// //In UCSR0A (8 status flags / mode switches):
// Bit 7 (RXC0): Receive Complete (1 = new byte arrived in UDR0)
// Bit 6 (TXC0): Transmit Complete (1 = finished pushing the byte out on PD1)
// Bit 5 (UDRE0): Data Register Empty (1 = UDR0 is empty and ready for your next byte)
// Bits 4, 3, 2 (FE0, DOR0, UPE0): Hardware error flags (framing error, data overrun, parity error)
// Bit 1 (U2X0): Double-speed mode (1 = run baud rate at 2x speed)
// Bit 0 (MPCM0): Multi-processor communication mode


#define   USART_READY      bit_is_set(UCSR0A, UDRE0)  // checks whether the Arduino's transmit mailbox (UDR0) is empty and safe to load with the next character to send.
// UCSR0A is explained above . 
// UDRE0 (USART Data Register Empty 0) is bit 5 of that exact same UCSR0A register for transmitting
//  UDRE0 == 1 (xx1xxxxx): The transmit mailbox (UDR0) is empty and ready for your code to write a new byte into it.
//UDRE0 == 0 (xx0xxxxx): The UART hardware is still busy pushing the previous byte out over PD1 (TX) at 9,600 baud—do not write new data yet, or you will overwrite and corrupt the character currently being sent.

// NOTE: UDR0 is actuall data register which holds data . 


/* Takes the defined BAUD and F_CPU,
   calculates the bit-clock multiplier,
   and configures the hardware USART */

void initUSART(void) ; 


/* Blocking transmit and receive functions.
   When you call receiveByte() your program will hang until
   data comes through.  We'll improve on this later. */

void transmitByte(uint8_t data) ; 
uint8_t receiveByte(void) ; 

void printString(const char myString[]) ;    // utility function to transmit entire string from ram . 
void readString( char myString[] , uint8_t maxLength) ;   // define  a string variable and pass it to this function. The string will contain whatever you typed over serial. 

void printByte(uint8_t byte) ;   // prints byte as its 3-digit ascii equivalent . if 'A' is passed printByte('A') sends 3 characters '0' , '6' , '5' and our screen outputs 065 . 
// in printByte('A') its dont like . here bytee = 65 ('A') 
// transmitByte('0' + (byte / 100));        // '0' + 0 = '0'
// transmitByte('0' + ((byte / 10) % 10));  // '0' + 6 = '6'
// transmitByte('0' + (byte % 10));         // '0' + 5 = '5'
void printWord(uint16_t byte) ; // prints a word (16 bits) out as it s 5-digit ascii equivalent . it do same as above .... for printWord('A') 
// In printWord('A') 
// transmitByte('0' + (65 / 10000)); = 0 
// transmitByte('0' + ((65 / 1000) % 10)); = 0 
// transmitByte('0' + ((65 / 100) % 10)) ; = 0 
// transmitByte('0' + ((65 / 10) % 10)); = 6 
// transmitByte('0' + (65 % 10)); = 6  (value of 'A' in ascii is 65) 
// output on serial monitor = 00065 . 

void printBinaryByte(uint8_t byte) ;   // prints byte out in 1s and 0s . printBinaryByte('A') = 01000001
// in printBinaryByte function , At each position, bit_is_set(byte, bit) checks whether that bit is 1 or 0: 
// If 1 -> transmitByte('1'); 
// If 0 ->  transmitByte('0');  

char nibbleToHex(uint8_t nibble) ; // nibble is basically half a byte here (4 bits)  one 8 bit byte splits into 2 4-bits nibble. 
 // this nibbleTOHex is unused prototype its explanation is givenin nibbleTOHexCharacter. 
char nibbleToHexCharacter(uint8_t nibble) ; // same explanation a nibbleToHex(uint9_t nibble) 
// nibbletoHex basically takes 4 bit numeric value (0-15) and converts it to printable ascii character . ('0' - '9' and 'A' - 'F') 
// ex: input 8 (0b1000) = '8' (ascii 56) 
// input 10 (1010) = 'A' (ascii 65) 
// input 15 (0b1111) = 'F' (ascii 70)

void printHexByte(uint8_t byte) ; // prints a byte out in hexadecimal . 
// ex: suppose byte is 11111010 (250)
// in upperbyte 1111 , via nibbleToHexCHaracter we convert it to 'F' 
// for lower byte 1010 , we convert it to 'A' 
// henc 250 becomes 'FA' in hex . 

uint8_t getNumber(void) ;   // takes in upto 3 ascii digits converts them to bytes when press enter . 


