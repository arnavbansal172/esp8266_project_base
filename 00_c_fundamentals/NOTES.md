# Phase 0: Low-Level C Fundamentals

## Lesson 1: The Bitwise Blink (01_bitwise_blink)
Instead of relying on the Arduino function `digitalWrite()`, we are programming the ESP8266 microchip directly. 

### What is happening in C?
In memory, the ESP8266 has specific addresses (Hardware Registers) that are physically wired to the silicon transistors of its GPIO pins. By setting a `1` or `0` at those exact memory addresses, the electricity physically turns on or off!

In ESP8266 C programming, these registers are assigned to macros:
*   `GPOS` = **G**eneral **P**urpose **O**utput **S**et (Writing a 1 here turns the transistor ON).
*   `GPOC` = **G**eneral **P**urpose **O**utput **C**lear (Writing a 1 here turns the transistor OFF).

### The Bitwise Shift Operator (`<<`)
To turn on Pin 2 (the built in LED), we need to place a `1` in the 2nd bit slot of the register.
In binary, the number 1 is `00000001`.
If we "Shift Left" by 2 (`1 << 2`), it becomes `00000100`.

So, the raw C code to turn on the LED without libraries is:
`GPOC = (1 << 2);` // Sends electricity to Pin 2! (Note: ESP-12E built-in LED is Active Low, so clearing it turns it ON!)

### Results Log
* [Pending] Testing Bitwise Blink on hardware.
