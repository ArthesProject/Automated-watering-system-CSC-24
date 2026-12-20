// Wokwi simulation build: Wokwi has no HC-05 module, so the Bluetooth port
// is replaced by the USB serial port. App commands (A, M, P1, P0) are typed
// into the Serial Monitor; status lines appear there.

// =====================================
// AUTOMATED WATERING SYSTEM - TEAM D003
// Arduino UNO + AutoWatering v10
// =====================================

// PIN CONFIGURATION
const byte SOIL_PIN  = A0;
const byte WATER_PIN = A1;
const byte RELAY_PIN = 6;

#define bt Serial   // simulation only: real build uses SoftwareSerial bt(2, 3)

// SETTINGS
const int SOIL_THRESHOLD = 440;

const unsigned long CONTROL_MS = 500;
const unsigned long REPORT_MS = 1000;
const unsigned long COMMAND_TIMEOUT = 100;

// Change to false if your relay is active LOW.
const bool RELAY_ACTIVE_HIGH = true;

// SYSTEM STATE
bool autoMode = true;
bool pumpOn = false;

int soilValue = 0;
int waterValue = 0;

unsigned long lastControl = 0;
unsigned long lastReport = 0;
unsigned long lastCommandChar = 0;

char commandBuffer[32];
byte commandLength = 0;

// =====================================
// PUMP CONTROL
// =====================================

void setPump(bool on) {
  pumpOn = on;

  bool outputLevel = RELAY_ACTIVE_HIGH ? on : !on;

  digitalWrite(RELAY_PIN, outputLevel ? HIGH : LOW);
}

// =====================================
// COMMAND HANDLER
// =====================================

void handleCommand(String cmd) {

  cmd.trim();
  cmd.toUpperCase();

  if (cmd.length() == 0) return;

  Serial.print("Received command: ");
  Serial.println(cmd);

  if (cmd == "A" || cmd == "AUTO") {

    autoMode = true;

    Serial.println("Automatic mode enabled");

  }

  else if (cmd == "M" || cmd == "MANUAL") {

    autoMode = false;

    Serial.println("Manual mode enabled");

  }

  else if (cmd == "P1" || cmd == "PUMPON") {

    autoMode = false;
    setPump(true);

    Serial.println("Pump ON");

  }

  else if (cmd == "P0" || cmd == "PUMPOFF") {

    autoMode = false;
    setPump(false);

    Serial.println("Pump OFF");

  }

  else {

    Serial.println("Unknown command");

  }
}

// =====================================
// BLUETOOTH INPUT
// =====================================

void readBluetooth() {

  while (bt.available()) {

    char c = bt.read();

    lastCommandChar = millis();

    if (c == '\n' || c == '\r') {

      if (commandLength > 0) {

        commandBuffer[commandLength] = '\0';

        handleCommand(String(commandBuffer));

        commandLength = 0;

      }

    }

    else if (commandLength < sizeof(commandBuffer) - 1) {

      commandBuffer[commandLength++] = c;

    }

    else {

      commandLength = 0;

    }

  }

  // Process commands that arrive without a newline.
  if (commandLength > 0 &&
      millis() - lastCommandChar >= COMMAND_TIMEOUT) {

    commandBuffer[commandLength] = '\0';

    handleCommand(String(commandBuffer));

    commandLength = 0;

  }

}

// =====================================
// SENSOR READING
// =====================================

void readSensors() {

  soilValue = analogRead(SOIL_PIN);

  waterValue = analogRead(WATER_PIN);

  Serial.print("Soil: ");
  Serial.print(soilValue);

  Serial.print(" | Water: ");
  Serial.println(waterValue);

}

// =====================================
// AUTOMATIC WATERING
// =====================================

void automaticControl() {

  if (autoMode) {

    if (soilValue > SOIL_THRESHOLD) {

      setPump(true);

    }

    else {

      setPump(false);

    }

  }

}

// =====================================
// SEND STATUS TO ANDROID APP
// =====================================

void sendStatus() {

  String status = "S,";

  status += String(soilValue);
  status += ",";

  status += String(waterValue);
  status += ",";

  status += String(autoMode ? 1 : 0);
  status += ",";

  status += String(pumpOn ? 1 : 0);
  status += ",";

  bt.println(status);

  Serial.print("STATUS: ");
  Serial.println(status);

}

// =====================================
// SETUP
// =====================================

void setup() {

  // Set the relay's inactive level before enabling output.
  digitalWrite(
    RELAY_PIN,
    RELAY_ACTIVE_HIGH ? LOW : HIGH
  );

  pinMode(RELAY_PIN, OUTPUT);

  setPump(false);

  pinMode(SOIL_PIN, INPUT);
  pinMode(WATER_PIN, INPUT);

  Serial.begin(9600);


  Serial.println("==============================");
  Serial.println("AUTOMATED WATERING SYSTEM");
  Serial.println("TEAM D003");
  Serial.println("==============================");

  Serial.println("Soil sensor: A0");
  Serial.println("Water sensor: A1");
  Serial.println("Relay: D6");
  Serial.println("Bluetooth: D2 / D3");

  Serial.println("System ready!");

}

// =====================================
// MAIN LOOP
// =====================================

void loop() {

  readBluetooth();

  unsigned long now = millis();

  // Read both sensors every 500 ms.
  if (now - lastControl >= CONTROL_MS) {

    lastControl = now;

    readSensors();

    automaticControl();

  }

  // Send status every second.
  if (now - lastReport >= REPORT_MS) {

    lastReport = now;

    sendStatus();

  }

}
