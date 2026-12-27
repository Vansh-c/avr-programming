cmake_minimum_required(VERSION 3.16)
project(avr_programs C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Hardware Settings (change COM_PORT if needed) ---
set(MCU "atmega328p" CACHE STRING "Target AVR MCU")
set(F_CPU "16000000UL" CACHE STRING "CPU clock in Hz")
set(COM_PORT "COM3" CACHE STRING "Arduino COM port")
set(FLASH_BAUD "115200" CACHE STRING "Bootloader baud rate for avrdude")
set(UART_BAUD "9600" CACHE STRING "Serial Monitor baud rate for USART")

# --- Active Program (any .cpp or .c file inside projects_continued) ---
set(SOURCE_FILE "ch5_serialIO/serialLoopBack2/serialLoopBack.cpp" CACHE STRING "Relative path to main file")

# --- Build .elf ---
add_executable(app.elf
    "${SOURCE_FILE}"
    "lib/USART.cpp"
)

target_include_directories(app.elf PRIVATE "${CMAKE_SOURCE_DIR}/lib")

target_compile_options(app.elf PRIVATE
    -mmcu=${MCU}
    -DF_CPU=${F_CPU}
    -DBAUD=${UART_BAUD}
    -Os
    -Wall
    -Wextra
)

target_link_options(app.elf PRIVATE -mmcu=${MCU})

# --- Convert .elf -> .hex and print Flash/RAM usage ---
add_custom_command(TARGET app.elf POST_BUILD
    COMMAND avr-objcopy -O ihex -R .eeprom app.elf app.hex
    COMMAND avr-size app.elf
    BYPRODUCTS app.hex
)

# --- Flash to Arduino Uno ---
add_custom_target(flash
    COMMAND avrdude -c arduino -p m328p -P ${COM_PORT} -b ${FLASH_BAUD} -U flash:w:app.hex:i
    DEPENDS app.elf
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
