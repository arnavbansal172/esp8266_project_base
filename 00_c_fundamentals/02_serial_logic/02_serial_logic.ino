/**
 * Phase 0 | Lesson 2: Running a Generic C Program
 * 
 * Goal: Prove that the ESP8266 is fundamentally just a C/C++ computer. 
 * We will read text from the Serial Monitor (UART), store it in a C struct,
 * process mathematical logic using raw C pointers, and print the results back!
 */

// 1. Defining a raw C Struct to hold data
typedef struct {
  long uncomputed_value;
  long squared_value;
  char status[20];
} ProcessorState;

// 2. Creating our global state in RAM
ProcessorState esp_memory;

void setup() {
  Serial.begin(9600);
  
  // Clean memory initialization (Standard C practice)
  esp_memory.uncomputed_value = 0;
  esp_memory.squared_value = 0;
  snprintf(esp_memory.status, 20, "IDLE");

  Serial.println("\n\n--- C Logic Processor Initialized ---");
  Serial.println("Type a number in the Serial Monitor and hit Enter:");
}

// 3. A pure C function using Pointers to modify our struct directly in memory
void computeMath(ProcessorState* state, long incoming_number) {
    state->uncomputed_value = incoming_number;
    state->squared_value = incoming_number * incoming_number;
    snprintf(state->status, 20, "COMPUTED");
}

void loop() {
  // Check if your laptop sent bytes over the USB UART Hardware
  if (Serial.available() > 0) {
    
    // Read the incoming characters until the user hits 'Enter' (\n)
    String incomingString = Serial.readStringUntil('\n');
    incomingString.trim(); // Remove any invisible carriage returns

    // Convert string to raw C Long Integer
    long received_number = incomingString.toInt();

    // Pass the MEMORY ADDRESS (&) of our struct into the processing function
    computeMath(&esp_memory, received_number);

    // Print the results back to the screen
    Serial.println("\n[SYSTEM] Received new input!");
    Serial.printf("Raw Memory Location of Struct: %p\n", &esp_memory);
    Serial.printf("Input Value: %ld\n", esp_memory.uncomputed_value);
    Serial.printf("Squared Value: %ld\n", esp_memory.squared_value);
    Serial.printf("Struct Status Flags: %s\n", esp_memory.status);
    Serial.println("-------------------------------------");
  }
}
