// about UCSR0A and other notes . ...... 

 // BAUD is communicatio speed  basically . on on ardunoi we have 2 wires (pd1/TX sends data out ) and (PD0/RX to reciver data) 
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
// You never have to calculate or type 103 yourself—writing #define BAUD 9600 lets <util/setbaud.h> do that exact math automatically. 


// -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------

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



// ------------------------------------   KNOW MORE ABOUT BAUD RATES AND CPU CYCLES ... READ THIS FIRST , READ ABOVE IF YOU WANNA REVISE ------------------

// --------------------------- UCSR0A (USART Control and Status Register 0 A) ---------------------------
// UCSR0A is an 8-bit register (Bits 7 down to 0) that acts as the live status scoreboard for UART0,
// plus two configuration switches at the bottom (U2X0 and MPCM0).
//
// Bit 7 - RXC0 (USART Receive Complete 0) [Read-Only Flag]:
//         1 = A new unread byte is sitting in UDR0 waiting for you (used in receiveByte()).
//         0 = Receive buffer is empty (automatically clears to 0 as soon as you read UDR0).
//
// Bit 6 - TXC0 (USART Transmit Complete 0) [Flag]:
//         1 = The entire frame (including the Stop bit) has finished shifting out of pin PD1.
//         0 = Transmission is still in progress (cleared automatically by TX ISR, or by writing 1 to it).
//
// Bit 5 - UDRE0 (USART Data Register Empty 0) [Read-Only Flag]:
//         1 = The transmit buffer (UDR0) is empty and ready to accept your next byte (used in transmitByte()).
//         0 = UDR0 still holds a byte waiting to move into the shift register (do NOT overwrite it yet!).
//
// Bit 4 - FE0 (Frame Error 0) [Read-Only Error Flag]:
//         1 = The Stop bit was read as 0 instead of 1 (classic sign of a baud rate mismatch or noise).
//         0 = Frame stop bit looked normal.
//
// Bit 3 - DOR0 (Data OverRun 0) [Read-Only Error Flag]:
//         1 = A new byte arrived before your code read the previous byte from UDR0 (data was lost!).
//         0 = No data overrun.
//
// Bit 2 - UPE0 (USART Parity Error 0) [Read-Only Error Flag]:
//         1 = Incoming parity bit didn't match (only active if parity checking is enabled in UCSR0C).
//         0 = No parity error.
//
// Bit 1 - U2X0 (Double the USART Transmission Speed 0) [Config Bit]:
//         1 = Double-Speed Mode (8x oversampling — finer baud divisor steps for high baud rates like 115200).
//         0 = Normal Mode (16x oversampling — better noise rejection for standard baud rates like 9600).
//
// Bit 0 - MPCM0 (Multi-processor Communication Mode 0) [Config Bit]:
//         1 = Ignores incoming frames that don't contain address info (for multi-MCU networks).
//         0 = Normal single-device communication (keep 0 for standard PC-to-Arduino serial).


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

// --------------- HOW RECEIVER DETECTS BITS (NORMAL MODE: 16x) ---------------
// In UART, the RX line sits IDLE at HIGH (5V / logic 1) when nothing is being sent.
// Because there is no shared clock wire, the receiver uses a 16-tick counter to lock onto incoming bits:
//
// 1. IDLE & EDGE DETECTION (Waiting for Start Bit):
//    - The receiver watches the RX pin (PD0) on every baud tick.
//    - The moment RX drops from HIGH (1) to LOW (0) (falling edge), the hardware starts counting baud ticks: 1, 2, 3...
//
// 2. START BIT VERIFICATION (Ticks 8, 9, 10):
//    - At the dead center of the Start Bit (ticks 8, 9, and 10), the hardware takes 3 voltage samples.
//    - Majority Vote: At least 2 out of 3 samples must be LOW (0) to confirm it's a real Start Bit (not a random voltage spike/noise).
//    - If it was just a noise glitch (samples are HIGH), the counter resets to 0 and goes back to IDLE.
//
// 3. DATA BIT SAMPLING (Every +16 Ticks After Start Center):
//    - Once the Start Bit center (tick 9) is locked in, every data bit arrives exactly 16 baud ticks later.
//    - The hardware resets its 16-tick counter and samples at ticks 8, 9, and 10 of EACH incoming bit (Bit 0 through Bit 7).
//    - Majority voting (2 of 3 samples) decides whether each bit is 0 or 1, shifting it into the receive shift register.
//
// 4. STOP BIT CHECK:
//    - After 8 data bits, the hardware samples ticks 8, 9, and 10 of the Stop Bit, expecting HIGH (1).
//    - Moves the assembled byte into UDR0 and sets RXC0 = 1 in UCSR0A so receiveByte() can grab it.







// =============================== UCSR0b =========================================== 

// =============================== UCSR0B (The Main Power & Interrupt Switches) ===============================
// Think of UCSR0B as the main breaker box for UART0.
// While UCSR0A is the status scoreboard and UCSR0C is the frame rulebook,
// UCSR0B actually TURNS ON the TX/RX pins and controls whether UART uses interrupts.
//
// Here is what the 8 switches inside UCSR0B do (from Bit 7 down to Bit 0):
//
// --- THE 3 INTERRUPT SWITCHES (Bits 7, 6, 5) ---
// Leave all three at 0 when using basic polling (loop_until_bit_is_set).
// Set to 1 only when you want the CPU to jump automatically to an ISR function instead of waiting around.
//
// Bit 7 - RXCIE0 (RX Complete Interrupt):
//         1 = Automatically triggers an interrupt the instant a byte finishes arriving.
//         0 = Off. Your code has to manually check RXC0 in receiveByte().
//
// Bit 6 - TXCIE0 (TX Complete Interrupt):
//         1 = Automatically triggers an interrupt after the entire frame (including Stop bit) leaves the pin.
//         0 = Off.
//
// Bit 5 - UDRIE0 (Data Register Empty Interrupt):
//         1 = Automatically triggers an interrupt whenever UDR0 becomes empty and wants another byte.
//         0 = Off. Your code has to manually check UDRE0 in transmitByte().
//
// --- THE 2 HARDWARE ON/OFF SWITCHES (Bits 4, 3) ---
// By default on boot, pins PD0 and PD1 are normal digital GPIO pins (PORTD).
// Flipping these two bits to 1 disconnects them from PORTD and hands them over to the UART hardware:
//
// Bit 4 - RXEN0 (Receiver Enable):
//         1 = Turns ON the UART receiver circuit and claims pin PD0 (RX) for listening.
//         0 = Receiver is dead; PD0 acts like a normal digital pin.
//
// Bit 3 - TXEN0 (Transmitter Enable):
//         1 = Turns ON the UART transmitter circuit and claims pin PD1 (TX) for talking.
//         0 = Transmitter is dead; PD1 acts like a normal digital pin.
//
// --- THE 9-BIT MODE SWITCHES (Bits 2, 1, 0) ---
// Almost nobody uses 9-bit serial anymore (standard serial is 8-bit). Keep these 0 for normal work:
//
// Bit 2 - UCSZ02 (Character Size Bit 2):
//         The 3rd bit of the character-size setting (pairs with UCSZ01 and UCSZ00 in UCSR0C).
//         0 = Normal 5-to-8 bit data (leave 0 for standard 8N1).
//         1 = Turns on 9-bit data mode (when UCSZ01=1 and UCSZ00=1).
//
// Bit 1 - RXB80 (Receive Bit 8):
//         Read-only storage bucket for the 9th incoming bit if 9-bit mode is turned on.
//
// Bit 0 - TXB80 (Transmit Bit 8):
//         Write-only storage bucket for the 9th outgoing bit if 9-bit mode is turned on.
//
// --- WHAT OUR LINE IN initUSART() DOES ---
// UCSR0B = (1 << TXEN0) | (1 << RXEN0);
// Since TXEN0 = 3 and RXEN0 = 4, this writes 0b00011000 (0x18) into UCSR0B:
//   - Bits 7, 6, 5 = 0 -> All interrupts OFF (we are polling manually).
//   - Bits 4, 3    = 1 -> Both RX (PD0) and TX (PD1) hardware turned ON.
//   - Bits 2, 1, 0 = 0 -> 9-bit mode OFF (sticking to standard 8-bit bytes).


//
// In initUSART():
// UCSR0B = (1 << TXEN0) | (1 << RXEN0);
// Writes 0b00011000 (0x18) -> turns ON both TX and RX, and forces all interrupts & 9-bit mode to 0.





// --------------------------- UCSR0C (USART Control and Status Register 0 C) ---------------------------
// =============================== UCSR0C (The Frame Packaging Rulebook) ===============================
// Think of UCSR0C as the shipping label rules for every single byte sent over the wire.
// Both the Arduino and your PC must agree on these exact 4 rules, or the data turns into gibberish.
// Standard serial uses "8N1": 8 Data bits, No parity, 1 Stop bit.
//
// Here is what the 8 switches inside UCSR0C do (from Bit 7 down to Bit 0):
//
// --- RULE 1: WIRE MODE (Bits 7 and 6) ---
// Bits 7:6 - UMSEL01 : UMSEL00 (USART Mode Select):
//            Tells the hardware whether we are using a separate clock wire or not.
//            00 = Asynchronous UART (NO clock wire — standard serial over USB to your PC).
//            01 = Synchronous mode (uses an extra clock pin XCK — rarely used).
//            10 = Reserved (do not use).
//            11 = Master SPI mode (turns the UART hardware into an extra SPI port).
//
// --- RULE 2: ERROR-CHECK BIT (Bits 5 and 4) ---
// Bits 5:4 - UPM01 : UPM00 (Parity Mode — the "N" in 8N1):
//            Optionally adds 1 extra math-check bit before the Stop bit to catch corrupted bits.
//            00 = Disabled / No Parity (the "N" in 8N1 — USB cables are short, so we don't need it).
//            01 = Reserved (do not use).
//            10 = Even Parity (hardware adds a 0 or 1 so total '1' bits is always even).
//            11 = Odd Parity  (hardware adds a 0 or 1 so total '1' bits is always odd).
//
// --- RULE 3: END-OF-BYTE PAUSE (Bit 3) ---
// Bit 3 - USBS0 (Stop Bit Select — the "1" in 8N1):
//         How long the wire stays HIGH (1) at the end of a byte before the next byte can start.
//         0 = 1 Stop bit  (the "1" in 8N1 — standard speed).
//         1 = 2 Stop bits (gives a slow receiver extra breathing room between bytes).
//
// --- RULE 4: DATA WIDTH PER CHARACTER (Bits 2 and 1) ---
// Bits 2:1 - UCSZ01 : UCSZ00 (Character Size — the "8" in 8N1):
//            Pairs with UCSZ02 (Bit 2 in UCSR0B) to pick how many data bits are inside 1 character:
//            [UCSZ02 : UCSZ01 : UCSZ00]
//               0    :   0    :   0   = 5-bit data (ancient teletypes)
//               0    :   0    :   1   = 6-bit data
//               0    :   1    :   0   = 7-bit data (old-school 128-symbol ASCII)
//               0    :   1    :   1   = 8-bit data (the "8" in 8N1 — 1 full byte, 0 to 255)
//               1    :   1    :   1   = 9-bit data (8 bits + 1 address marker bit)
//
// --- CLOCK EDGE POLARITY (Bit 0) ---
// Bit 0 - UCPOL0 (Clock Polarity):
//         Only matters if you turned on Synchronous mode (Bits 7:6 = 01).
//         0 = Leave at 0 for normal Asynchronous UART.
//
// --- WHAT OUR LINE IN initUSART() DOES ---
// UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
// Since UCSZ01 = 2 and UCSZ00 = 1, this writes 0b00000110 (0x06) into UCSR0C:
//   - Bits 7:6 = 00 -> Asynchronous UART (no clock wire)
//   - Bits 5:4 = 00 -> No parity ("N")
//   - Bit 3    = 0  -> 1 Stop bit ("1")
//   - Bits 2:1 = 11 -> 8 Data bits ("8", paired with UCSZ02 = 0 in UCSR0B)
//   - Bit 0    = 0  -> Clock polarity off

// NOTE: 
// : UCSR0C does not actually send the frame itself—it is just the rulebook that tells the UART transmitter hardware how to build 
// the frame when you later write a byte into UDR0.


// ===================================== short summary of what all 3 register do ========================================= 
// UCSR0A (Status Scoreboard): Live status flags (UDRE0, RXC0) that tell your C code when UDR0 is empty to send or full to read (plus error flags and the U2X0 double-speed switch).

// UCSR0B (Power & Interrupts): The main ON/OFF switches (TXEN0, RXEN0) that wake up the UART pins (PD1/PD0) and enable or disable hardware interrupts.

// UCSR0C (Frame Rulebook): Sets the packaging blueprint (8N1 — 8 data bits, no parity, 1 stop bit) that the hardware controller uses to wrap every byte.





// --------------- HOW RECEIVER DETECTS BITS (DOUBLE SPEED MODE: 8x, U2X0 = 1) ---------------
// Same idea as 16x Normal Mode, except the receiver only gets 8 baud ticks per bit instead of 16.
// Because the bit window is cut into 8 slices (ticks 1..8), the dead center is ticks 4, 5, and 6.
//
// 1. IDLE & EDGE DETECTION (Waiting for Start Bit):
//    - RX pin (PD0) sits IDLE at HIGH (5V / logic 1).
//    - The moment RX drops from HIGH (1) to LOW (0), the 8-tick counter starts: 1, 2, 3...
//
// 2. START BIT VERIFICATION (Ticks 4, 5, 6):
//    - At the center of the Start Bit (ticks 4, 5, and 6), the hardware takes 3 voltage samples.
//    - Majority Vote: At least 2 out of 3 samples must be LOW (0) to confirm a real Start Bit.
//    - If it was a noise spike (mostly HIGH), the counter resets and goes back to IDLE.
//
// 3. DATA BIT SAMPLING (Every +8 Ticks After Start Center):
//    - Once the Start Bit center (tick 5) is locked in, every data bit arrives 8 baud ticks later.
//    - The hardware resets its 8-tick counter and samples at ticks 4, 5, and 6 of EACH bit (Bit 0..7).
//    - Majority voting (2 of 3) decides 0 or 1 and shifts it into the receive shift register.
//
// 4. STOP BIT CHECK (Ticks 4, 5, 6):
//    - After 8 data bits, it samples ticks 4, 5, and 6 of the Stop Bit, expecting HIGH (1).
//    - Loads the finished byte into UDR0 and sets RXC0 = 1 in UCSR0A.
//
// --------------- WHY 8x HAS LESS NOISE & TIMING TOLERANCE THAN 16x ---------------
// 1. Wider sample footprint:
//    - 16x mode samples ticks 8, 9, 10 -> covers 3/16 (18.75%) of the bit, right in the safest middle.
//    - 8x mode samples ticks 4, 5, 6  -> covers 3/8  (37.5%) of the bit, much closer to the noisy edges.
//
// 2. Coarser edge-lock precision:
//    - Detecting the falling edge can be off by up to 1 baud tick.
//    - In 16x mode, 1 tick off = 6.25% timing error.
//    - In 8x mode,  1 tick off = 12.5% timing error (half the margin for clock drift between PC and Arduino).
//
// Rule of thumb:
//    - Use 16x (U2X0 = 0) whenever the baud error is low (e.g. 9600 baud).
//    - Use 8x  (U2X0 = 1) only when 16x can't divide F_CPU cleanly (e.g. 115200 baud at 16 MHz).
