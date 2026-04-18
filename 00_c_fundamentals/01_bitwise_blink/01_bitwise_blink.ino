/**
 * Phase 0 | Lesson 1: Low-Level Bitwise Blink (Troubleshooting Version)
 * 
 * We found out the hard way that not all NodeMCU boards are built identically!
 * The hardware register code failed, which likely means your specific board's 
 * LED is wired to GPIO 16, a special RTC pin that ignores GPOS/GPOC registers!
 */

// Let the compiler dynamically pick the correct LED pin for your specific board
int correct_led_pin = LED_BUILTIN; 

void setup() {
  Serial.begin(9600);
  pinMode(correct_led_pin, OUTPUT); 

  Serial.println("\n--- Starting Hardware Register Blink ---");
  Serial.print("DEBUG: The compiler says your LED is on PIN: ");
  Serial.println(correct_led_pin);
}

void loop() {
  // If your LED is on pin 16, the previous GPOS bitwise logic would fail.
  // We will test if the standard digitalWrite works first, which has complex 
  // background logic specifically designed to catch the GPIO 16 edge-case.
  
  Serial.println("Turning LED OFF");
  // Built in LEDs are Active Low, so HIGH turns it OFF.
  digitalWrite(correct_led_pin, HIGH); 
  
  // Also try the raw register just in case it is GPIO 2.
  if(correct_led_pin < 16) {
      GPOS = (1 << correct_led_pin); // Set bit to 1 (OFF)
  }
  
  delay(1000); 

  Serial.println("Turning LED ON");
  digitalWrite(correct_led_pin, LOW); // LOW turns it ON.
  
  if(correct_led_pin < 16) {
      GPOC = (1 << correct_led_pin); // Clear bit to 0 (ON)
  }
  
  delay(1000);
}
