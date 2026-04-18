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

### Results & Testing Log
* **[Test 1]** Bitwise Blink on GPIO 2. **Result: FAILED**. The blue light did not flash for the user.
* **[Troubleshooting Hypothesis]** Different manufacturers of the "NodeMCU v3" wire their LEDs differently. Some use GPIO 2 (The metallic ESP-12E antenna LED), but many clones use **GPIO 16** (The CH340 USB chip LED). GPIO 16 is a special Real-Time-Clock (RTC) pin and **cannot** be controlled by the standard `GPOS` / `GPOC` registers! 
* **[Test 1.1]** Modifying the code to use the compiler's dynamic `LED_BUILTIN` definition, and using a mixture of standard `digitalWrite` (as a fallback) and bitwise logging to identify exactly which pin we have. **Result: PASSED.**

---

## Lesson 2: Running a Generic C Program (02_serial_logic)
We have proven that we can blink an LED. Next, we need to prove that the ESP8266 is not just a flashing toy—it is a 32-bit computer capable of running generic C tasks.

### What is happening in C?
In this lesson, we dive into:
1.  **C Structs (`typedef struct`)**: We define custom memory wrappers to pack data neatly. This is heavily used in networking (like packing our 2.4GHz Gamepad data later on!).
2.  **Hardware UART (Universal Asynchronous Receiver-Transmitter)**: When you type into the Serial Monitor and hit enter, the laptop sends those ASCII characters over the USB cable. The ESP8266's hardware UART catches them byte-by-byte.
3.  **C Pointers (`*` and `&`)**: We intercept the hardware UART buffer and pass the *memory address* (`&`) of our state struct to a computing function, which alters the data directly in RAM (`*`).

### Results & Testing Log
* **[Pending]** Testing Serial Logic program.
