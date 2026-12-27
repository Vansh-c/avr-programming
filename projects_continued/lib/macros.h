/* Standard Macros */
/* You can totally get by without these, but why? */

/* Make sure we've already got io / sfr / pindefs loaded */



#include <avr/io.h> 

/* Reminder: the following useful bit-twiddling macros are
   always included in avr/sfr_defs.h, which is called from
   avr/io.h 

 bit_is_set(sfr, bit)
 bit_is_clear(sfr, bit)
 loop_until_bit_is_set(sfr, bit)
 loop_until_bit_is_clear(sfr, bit)

*/


/* Define up the full complement of bit-twiddling macros */

#define BV(bit) (1<<bit)  // say bit = 3 , 1<<3 = 1000 = 8 . 
#define set_bit(sfr , bit) (_SFR_BYTE(sfr) |= (1<<bit)) ; 
// sfr stands for special function register (hardware control registers  like UCSR0A , UCSR0B or C , PORTB , DDRD , UDR0 ... etc) . 
// *(volatile uint8_t *)(...) = _SFR_BYTE(...) . 

// 0xC1 (sfr) $\rightarrow$ The address of the hardware register in memory (for example, UCSR0B lives at memory location 0xC1).

//(volatile uint8_t *) $\rightarrow$ Typecasting that raw number into a pointer to an 8-bit unsigned byte (uint8_t),
// while telling the compiler: "This location is volatile—the hardware can flip bits here at any moment, so always read/write the real memory address
// and never optimize it away."

// * (the outer asterisk) $\rightarrow$ Dereferencing that pointer,
// which hands you the actual 8-bit byte sitting 
//inside that hardware register (so you can read from it or write to it like a normal variable).


#define clear_bit(sfr , bit)  (_SFR_BYTE(sfr) &= ~(1 << bit)) 
#define  toggle_bit(sfr , bit)  (_SFR_BYTE(sfr) ^= (1 << bit)) 