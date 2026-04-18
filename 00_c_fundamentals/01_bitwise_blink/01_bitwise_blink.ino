/**
 * Phase 0 | Lesson 1: Low-Level Bitwise Blink 
 * 
 * Goal: Learn how C manipulates hardware memory registers directly using 
 * bitwise layout rather than relying on abstract libraries.
 */

// We define our LED PIN. On ESP-12E NodeMCU, the built in blue LED is wired to GPIO 2.
const int LED_PIN = 2; 

void setup() {
  // We initialize the serial monitor just so we can read it on the laptop (9600 bps)
  Serial.begin(9600);
  
  // Set the pin as an output. 
  // (We use pinMode here for simplicity, but even this actually just edits the GPE [GPIO Enable] register!)
  pinMode(LED_PIN, OUTPUT); 

  Serial.println("\n--- Starting Hardware Register Blink ---");
}

void loop() {
  // 1. High-Level Arduino Way (Abstracted, slower, you don't know what it does)
  // digitalWrite(LED_PIN, HIGH);
  
  // -------------------------------------------------------------
  // 2. The Low-Level C Way (Direct hardware memory mapped registers)
  // 
  // GPOS = GPIO Output Set Register.
  // We use the bitwise shift operator (<<) to move a binary '1' into the slot for the LED_PIN.
  // Example: 1 << 2 results in binary `00000100`. 
  // When the CPU reads this at the GPOS address, it opens the transistor for Pin 2!
  //
  // **Note on ESP8266:** The built-in LED is wired backwards (Active Low). 
  // So 'Setting' it HIGH actually turns the LED OFF.
  // -------------------------------------------------------------
  
  GPOS = (1 << LED_PIN); // Turn OFF the LED (Set transistor HIGH)
  Serial.println("GPOS shifted: LED OFF");
  
  // Wait 1 second (1000 milliseconds)
  delay(1000); 

  
  // -------------------------------------------------------------
  // Now we use the Clear Register.
  // GPOC = GPIO Output Clear Register.
  // Writing a 1 to the second bit here forces the transistor LOW, turning our LED ON!
  // -------------------------------------------------------------
  
  GPOC = (1 << LED_PIN); // Turn ON the LED (Clear transistor LOW)
  Serial.println("GPOC shifted: LED ON");
  
  // Wait 1 second
  delay(1000);
}
