#include <Wire.h>
#include <RH_ASK.h>
#include <SPI.h> 

// Setup RF Transmitter: Speed 2000bps, RX Pin 11 (unused), TX Pin D12, PTT Pin 10 (unused)
RH_ASK rf_driver(2000, 11, 12, 10);
#define ADXL345_ADDRESS 0x53
int X_out, Y_out, Z_out;

void setup() {
  Serial.begin(9600);
  Wire.begin(); 
  
  // Initialize the RF Transmitter
  if (!rf_driver.init()) {
    Serial.println("RF Transmitter Initialization Failed!");
  } else {
    Serial.println("RF Transmitter Ready.");
  }

  // Wake up the ADXL345 Sensor via raw I2C
  Wire.beginTransmission(ADXL345_ADDRESS);
  Wire.write(0x2D); // Access the POWER_CTL Register
  Wire.write(8);    // Enable measurement mode (Bit D3 High)
  Wire.endTransmission();
  delay(10);
}

void loop() {
  // === 1. Pull Raw Data from Sensor ===
  Wire.beginTransmission(ADXL345_ADDRESS);
  Wire.write(0x32); // Start reading at register 0x32 (DATAX0)
  Wire.endTransmission(false);
  Wire.requestFrom(ADXL345_ADDRESS, 6, true); // Request 6 bytes (2 for each axis)
  
  if(Wire.available() <= 6) {
    X_out = (Wire.read() | Wire.read() << 8);
    Y_out = (Wire.read() | Wire.read() << 8);
    Z_out = (Wire.read() | Wire.read() << 8);
  }

  // === 2. Evaluate Gesture Thresholds ===
  const char *msg = "Stop"; // Default state
  
  if (Y_out > 60) {
    msg = "Forward";
  } else if (Y_out < -60) {
    msg = "Backward";
  } else if (X_out > 60) {
    msg = "Right";
  } else if (X_out < -60) {
    msg = "Left";
  } else {
    msg = "Stop";
  }

  // === 3. Print locally for debugging ===
  Serial.println(msg);

  // === 4. Transmit the command to the Robot ===
  rf_driver.send((uint8_t *)msg, strlen(msg));
  rf_driver.waitPacketSent(); // Block until the transmission is complete

  // 100ms delay to prevent overwhelming the RF frequency band
  delay(100); 
}
