
/*
  LumiLink - ESP32 Optical Communication Transmitter

  ESP32 WROOM32
  Laser module signal -> GPIO 25

  Protocol:
  Start marker -> OFF gap -> 0xD5 preamble
  -> Message length -> Message -> XOR checksum

  Manchester encoding:
  0 = ON then OFF
  1 = OFF then ON
*/

#define LASER_PIN 25

const int HALF_BIT_MS = 50;
const int START_MARKER_MS = 700;
const int GAP_MS = 100;

const byte PREAMBLE = 0xD5;

// Send one Manchester half-bit
void sendHalf(bool lightOn) {
  digitalWrite(LASER_PIN, lightOn ? HIGH : LOW);
  delay(HALF_BIT_MS);
}

// Send one Manchester bit
void sendBit(bool bitValue) {

  if (bitValue) {
    // 1 = OFF then ON
    sendHalf(false);
    sendHalf(true);
  } 
  else {
    // 0 = ON then OFF
    sendHalf(true);
    sendHalf(false);
  }
}

// Send one complete byte, MSB first
void sendByte(byte value) {

  for (int i = 7; i >= 0; i--) {
    sendBit((value >> i) & 1);
  }
}

// Calculate XOR checksum
byte calculateChecksum(String message) {

  byte checksum = message.length();

  for (int i = 0; i < message.length(); i++) {
    checksum ^= (byte)message[i];
  }

  return checksum;
}

// Transmit a complete message
void sendMessage(String message) {

  byte checksum = calculateChecksum(message);

  Serial.println();
  Serial.println("----------------------------");
  Serial.print("Sending: ");
  Serial.println(message);

  // Start marker
  digitalWrite(LASER_PIN, HIGH);
  delay(START_MARKER_MS);

  // Gap before data
  digitalWrite(LASER_PIN, LOW);
  delay(GAP_MS);

  // Preamble
  sendByte(PREAMBLE);

  // Message length
  sendByte((byte)message.length());

  // Message characters
  for (int i = 0; i < message.length(); i++) {
    sendByte((byte)message[i]);
  }

  // Checksum
  sendByte(checksum);

  // Laser OFF after transmission
  digitalWrite(LASER_PIN, LOW);

  Serial.println("Transmission complete");
  Serial.println("----------------------------");
}

void setup() {

  Serial.begin(115200);

  pinMode(LASER_PIN, OUTPUT);
  digitalWrite(LASER_PIN, LOW);

  Serial.println("============================");
  Serial.println("     LumiLink TX Ready");
  Serial.println("============================");
}

void loop() {

  String message = "HELLO";

  sendMessage(message);

  delay(3000);
}
