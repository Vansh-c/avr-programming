/* Binary constant generator macro
By Tom Torfs - donated to the public domain
*/

/* All macro's evaluate to compile-time constants */

/* *** helper macros *** /

/* turn a numeric literal into a hex constant
(avoids problems with leading zeroes)
8-bit constants max value 0x11111111, always fits in unsigned long
*/

#define Hex__(n)  0x##n##LU 
// Hex__(n) is function like parameter ... with n or something passed into it . 
// 0x##n##LU : 0x is basically hexadecimal  notation . ## means it removes extra space around n 
// LU is suffix telling compiler to store the n as unsigned long integer . 
// ex:  let it be Hex__(10111011) than it becomes basically 0x + (10111011) + L = 0x10111011LU . 



// 8 bit conversion function . 
// it takes 32 bit input we are deliberately shrinking 32 bit to scale of 8 bits . 
#define B8__(x) ((x & 0x0000000FLU)?1:0)	\
+((x & 0x000000F0LU)?2:0)	\
+((x & 0x00000F00LU)?4:0)	\
+((x & 0x0000F000LU)?8:0)	\
+((x & 0x000F0000LU)?16:0)	\
+((x & 0x00F00000LU)?32:0)	\
+((x & 0x0F000000LU)?64:0)	\
+((x & 0xF0000000LU)?128:0) // note '\' symbols tells compier that given line comtinous below . 


// BB__(x) is macros function ... where x is  binary number passed.  
// (x & 0x0000000FLU)?1:0) x is hexadecinam numbeer or basically (32 bit number passed.) 
// than we did and operation 
// 0000000F = (0000 0000 0000 0000 0000 0000 0000 1111) unsigned long basically . 
// we check either the and operation done with x is either 0 or 1 fully basically 
// if and operaiton yeilds non 0 value than 1 else 0 . 

// similarly (x & 0x000000F0LU) is (x & (0000 0000 0000 0000 0000 0000 1111 0000)) LU basically . 


/* for upto 8-bit binary constants */
#define B8(d) ((unsigned char)B8__(HEX__(d))) 
/* for upto 8-bit binary constants */
// B8(d) is a function-like macro that converts up to 8 binary digits into an 8-bit byte.
// Execution order (inside-out):
// 1. HEX__(d) pastes '0x' in front and 'LU' at the end (e.g., 01000001 -> 0x01000001LU)
//    so C treats it as a 32-bit hex constant instead of an octal number.
// 2. B8__(...) inspects each hex nibble and sums the bit weights (0 to 255).
// 3. (unsigned char) casts/shrinks the 32-bit result down into a pure 8-bit (1-byte)
//    unsigned integer (0-255) ready for an 8-bit hardware register. 



/* for upto 16-bit binary constants, MSB first */
#define B16(dmsb,dlsb) (((unsigned short)B8(dmsb)<<8) + B8(dlsb))
// dmsb and dlsb is data most significant bit and data less significant bits respectivlely . 
// B8(dmsb) spits unsinged char (8 bits) so as we shift 8 bit left .. .. w give unsigned short to make space for 16 bits . ( 0 - 65535) . 
// B8(dlsb) returns basically unsigned char making space for 8bit characer (0 - 255)


/* for upto 32-bit binary constants, MSB first */
#define B32(dmsb,db2,db3,dlsb) (((unsigned long)B8(dmsb)<<24)	 \
+ ((unsigned long)B8(db2)<<16) \
+ ((unsigned long)B8(db3)<<8)	 \
+ B8(dlsb))

// unsinged lon is used to dente 32 bits basically . 
// dmsh -> data most significant bits . 
// db2 -> next 8 bits . 
// db3 ->  other next bits basicaly . 
// dlsb -> least significant bit .


/* Sample usage:
B8(01010101) = 85
B16(10101010,01010101) = 43605 -> mxb(10101010) = 170 shifting 8 bit left gives us 43520 . lxb is (01010101) which is 35 . 
// msb + lsb = 43605 . 


B32(10000000,11111111,10101010,01010101) = 2164238933  -> same explanation as B16 . 
*/
