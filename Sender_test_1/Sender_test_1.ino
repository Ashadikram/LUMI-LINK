
/*
  LUMILINK - CONTINUOUS LASER TRANSMITTER
  Board: ESP32 WROOM32

  Fixed message: HELLO
  Laser pin: GPIO 25

  Manchester encoding:
  0 = LASER ON  -> OFF
  1 = LASER OFF -> ON

  Complete bit duration = 250 ms
  Each half-bit = 125 ms

  Protocol:
  Start marker + Gap + Preamble + Length
  + Message + XOR Checksum
*/

#define LASER_PIN 25

// Communication timing
const unsigned long HALF_BIT_MS = 125;
const unsigned long START_MARKER_MS = 750;
const unsigned long START_GAP_MS = 100;
const unsigned long FRAME_PAUSE_MS = 1000;

// Protocol
const byte PREAMBLE = 0xD5;

// Fixed message
const char MESSAGE[] = "Ashad";
const byte MESSAGE_LENGTH = sizeof(MESSAGE) - 1;

// Laser controls
void laserON() {
  digitalWrite(LASER_PIN, HIGH);
}

void laserOFF() {
  digitalWrite(LASER_PIN, LOW);
}

// Send one Manchester bit
void sendBit(byte bitValue) {

  if (bitValue == 0) {

    // 0 = ON then OFF
    laserON();
    delay(HALF_BIT_MS);

    laserOFF();
    delay(HALF_BIT_MS);

  } else {

    // 1 = OFF then ON
    laserOFF();
    delay(HALF_BIT_MS);

    laserON();
    delay(HALF_BIT_MS);
  }
}

// Send one byte, MSB first
void sendByte(byte data) {

  for (int i = 7; i >= 0; i--) {

    byte bitValue = (data >> i) & 0x01;

    sendBit(bitValue);
  }
}

// Calculate XOR checksum
byte calculateChecksum() {

  byte checksum = MESSAGE_LENGTH;

  for (int i = 0; i < MESSAGE_LENGTH; i++) {
    checksum ^= (byte)MESSAGE[i];
  }

  return checksum;
}

// Transmit complete frame
void transmitMessage() {

  byte checksum = calculateChecksum();

  // Start marker
  laserON();
  delay(START_MARKER_MS);

  // Start gap
  laserOFF();
  delay(START_GAP_MS);

  // Preamble
  sendByte(PREAMBLE);

  // Message length
  sendByte(MESSAGE_LENGTH);

  // Message data
  for (int i = 0; i < MESSAGE_LENGTH; i++) {
    sendByte((byte)MESSAGE[i]);
  }

  // XOR checksum
  sendByte(checksum);

  // End frame
  laserOFF();
}

void setup() {

  pinMode(LASER_PIN, OUTPUT);

  laserOFF();

  Serial.begin(115200);

  delay(1000);

  Serial.println("==============================");
  Serial.println(" LUMILINK CONTINUOUS SENDER");
  Serial.println("==============================");

  Serial.println("Message: ");
  Serial.println("Laser pin: GPIO 25");
  Serial.println("Complete bit: 250 ms");
  Serial.println("Half-bit: 125 ms");
  Serial.println("Preamble: 0xD5");
  Serial.println("Manchester encoding: ON");
  Serial.println("Automatic transmission: ON");

  Serial.println("==============================");
}

void loop() {

  Serial.println("Transmitting: HELLO");

  transmitMessage();

  Serial.println("Transmission complete.");

  // Pause before next transmission
  laserOFF();
  delay(FRAME_PAUSE_MS);
}
