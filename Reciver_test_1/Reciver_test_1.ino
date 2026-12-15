
/*
  LUMILINK V2 - CONTINUOUS LASER RECEIVER
  Board: ESP32 WROOM32

  Sensor: LM393 light sensor
  Sensor output: GPIO 34

  Sensor polarity:
  LOW  = Laser detected
  HIGH = No laser detected

  Manchester encoding:
  0 = LASER ON  -> OFF
  1 = LASER OFF -> ON

  Complete bit duration = 250 ms
  Half-bit duration = 125 ms

  Protocol:
  Start marker + Gap + Preamble + Length
  + Message + XOR Checksum

  Android USB OTG serial output: 115200 baud
*/

#define SENSOR_PIN 34

// Communication timing
const unsigned long HALF_BIT_MS = 125;

const unsigned long START_MARKER_MIN_MS = 600;
const unsigned long START_MARKER_MAX_MS = 1000;

const unsigned long START_GAP_MS = 100;

// Protocol settings
const byte PREAMBLE = 0xD5;
const int MAX_MESSAGE_LENGTH = 50;

// Sensor detection
bool lightDetected() {
  return digitalRead(SENSOR_PIN) == LOW;
}

// Wait for a valid start marker
bool waitForStartMarker() {

  unsigned long overallStart = millis();

  while (millis() - overallStart < 60000) {

    // Wait for the sensor to return to dark state
    while (lightDetected()) {

      if (millis() - overallStart >= 60000) {
        return false;
      }
    }

    // Wait for laser to turn ON
    while (!lightDetected()) {

      if (millis() - overallStart >= 60000) {
        return false;
      }
    }

    // Measure continuous laser ON duration
    unsigned long pulseStart = millis();

    while (lightDetected()) {

      if (millis() - overallStart >= 60000) {
        return false;
      }
    }

    unsigned long pulseDuration = millis() - pulseStart;

    // Accept only expected start-marker duration
    if (pulseDuration >= START_MARKER_MIN_MS &&
        pulseDuration <= START_MARKER_MAX_MS) {

      Serial.print("Start marker detected: ");
      Serial.print(pulseDuration);
      Serial.println(" ms");

      return true;
    }
  }

  return false;
}

// Read one Manchester byte
bool readByte(byte &receivedByte) {

  receivedByte = 0;

  bool valid = true;

  for (int i = 7; i >= 0; i--) {

    // Sample first half-bit
    bool firstHalf = lightDetected();

    delay(HALF_BIT_MS);

    // Sample second half-bit
    bool secondHalf = lightDetected();

    byte bitValue = 0;

    if (!firstHalf && secondHalf) {

      // First half OFF, second half ON
      // Sensor: HIGH then LOW
      bitValue = 1;

    }
    else if (firstHalf && !secondHalf) {

      // First half ON, second half OFF
      // Sensor: LOW then HIGH
      bitValue = 0;

    }
    else {

      // Invalid Manchester transition
      valid = false;
    }

    receivedByte = (receivedByte << 1) | bitValue;

    // Move to the next complete bit
    delay(HALF_BIT_MS);
  }

  return valid;
}

// Calculate XOR checksum
byte calculateChecksum(byte length, const char message[]) {

  byte checksum = length;

  for (int i = 0; i < length; i++) {

    checksum ^= (byte)message[i];
  }

  return checksum;
}

// Receive and decode complete frame
void receiveMessage() {

  byte receivedPreamble = 0;

  byte messageLength = 0;

  byte receivedChecksum = 0;

  char message[MAX_MESSAGE_LENGTH + 1];

  // Start marker has ended.
  // Wait through the start gap and reach the
  // center of the first Manchester half-bit.
  delay(START_GAP_MS + HALF_BIT_MS / 2);

  // 1. Read preamble
  if (!readByte(receivedPreamble)) {

    Serial.println("Manchester error while reading preamble.");
    return;
  }

  Serial.print("Received preamble: 0x");
  Serial.println(receivedPreamble, HEX);

  if (receivedPreamble != PREAMBLE) {

    Serial.println("Preamble error!");
    Serial.println("Expected: 0xD5");

    return;
  }

  Serial.println("Preamble verified!");

  // 2. Read message length
  if (!readByte(messageLength)) {

    Serial.println("Manchester error in message length.");
    return;
  }

  Serial.print("Message length: ");
  Serial.println(messageLength);

  if (messageLength == 0 ||
      messageLength > MAX_MESSAGE_LENGTH) {

    Serial.println("Invalid message length!");
    return;
  }

  // 3. Read message characters
  for (int i = 0; i < messageLength; i++) {

    byte receivedCharacter = 0;

    if (!readByte(receivedCharacter)) {

      Serial.println("Manchester error in message data.");
      return;
    }

    message[i] = (char)receivedCharacter;

    // Display each character immediately
    Serial.print("RX = ");
    Serial.println((char)receivedCharacter);
  }

  message[messageLength] = '\0';

  // 4. Read XOR checksum
  if (!readByte(receivedChecksum)) {

    Serial.println("Manchester error in checksum.");
    return;
  }

  // 5. Calculate expected checksum
  byte expectedChecksum =
      calculateChecksum(messageLength, message);

  // 6. Display received message
  Serial.println();
  Serial.println("========== LUMILINK RECEIVER ==========");

  Serial.print("Received message: ");
  Serial.println(message);

  Serial.print("Expected checksum: 0x");
  Serial.println(expectedChecksum, HEX);

  Serial.print("Received checksum: 0x");
  Serial.println(receivedChecksum, HEX);

  // 7. Verify checksum
  if (expectedChecksum == receivedChecksum) {

    Serial.println();
    Serial.println("TRANSMISSION SUCCESSFUL!");
    Serial.println("CHECKSUM VERIFIED!");

  }
  else {

    Serial.println();
    Serial.println("CHECKSUM ERROR!");
  }

  Serial.println("=======================================");
}

// Setup
void setup() {

  pinMode(SENSOR_PIN, INPUT);

  Serial.begin(115200);

  delay(1000);

  Serial.println();
  Serial.println("=================================");
  Serial.println("      LUMILINK V2 RECEIVER");
  Serial.println("=================================");

  Serial.println("Sensor pin: GPIO 34");
  Serial.println("Sensor polarity: Active LOW");

  Serial.println("Complete bit: 250 ms");
  Serial.println("Half-bit: 125 ms");

  Serial.println("Preamble: 0xD5");
  Serial.println("Manchester encoding: Enabled");

  Serial.println("USB OTG serial: 115200 baud");

  Serial.println("=================================");
}

// Main loop
void loop() {

  Serial.println();
  Serial.println("Waiting for laser transmission...");

  if (waitForStartMarker()) {

    receiveMessage();

  } else {

    Serial.println("Start marker timeout.");
  }

  Serial.println();
  Serial.println("Waiting for next transmission...");
}
