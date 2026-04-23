#include <RH_ASK.h>
#include <SPI.h>

// Setup RF Receiver: Speed 2000bps, RX Pin 16, TX Pin 12 (unused), PTT Pin 10 (unused)
RH_ASK rf_driver(2000, 16, 12, 10);

// --- L298N Motor Driver Pins ---
const int IN1 = 26; // Left Motor Forward
const int IN2 = 27; // Left Motor Backward
const int IN3 = 14; // Right Motor Forward
const int IN4 = 12; // Right Motor Backward

void setup() {
  Serial.begin(9600);
  
  // Set motor pins as outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  // Initialize Receiver
  if (!rf_driver.init()) {
    Serial.println("RF Receiver Initialization Failed!");
  } else {
    Serial.println("RF Receiver Ready. Listening for commands...");
  }
}

void loop() {
  uint8_t buf[10]; // Buffer to hold incoming text
  uint8_t buflen = sizeof(buf);

  // Check if a message has arrived
  if (rf_driver.recv(buf, &buflen)) {
    // Convert received bytes into a String
    String command = "";
    for (int i = 0; i < buflen; i++) {
      command += (char)buf[i];
    }
    
    Serial.print("Received Command: ");
    Serial.println(command);

    // Execute Motor Movements based on the command
    if (command == "Forward") {
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
    } 
    else if (command == "Backward") {
      digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
    } 
    else if (command == "Left") {
      digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); // Left backwards
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);  // Right forwards
    } 
    else if (command == "Right") {
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  // Left forwards
      digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); // Right backwards
    } 
    else if (command == "Stop") {
      digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
    }
  }
}
