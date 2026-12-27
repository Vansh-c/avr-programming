#include <avr/io.h>
#include <avr/wdt.h> // Include the Watchdog Timer library

void trigger_hardware_reset(void) {
    // 1. Arm the Watchdog Timer to strike in 15 milliseconds
    wdt_enable(WDTO_15MS); 
    
    // 2. Walk into a dead loop and wait for the execution
    while(1) {
        // The CPU is trapped. 
        // In 15ms, the Watchdog will hardware-reset the entire chip.
    }
}

int main(void) {
    // Your code here...
    
    // Call this whenever you want to wipe the slate clean
    trigger_hardware_reset(); 
    
    return 0;
}


    