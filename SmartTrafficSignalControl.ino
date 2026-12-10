

#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// ------------ WIFI CONFIGURATION ------------

const char* ssid = "wifiname";
const char* pass = "wifipassword";

// ------------ KIWISIOT CONFIGURATION ------------

const char* topic = "dash_ID";

KiwisIoT kiwisiot(ssid, pass, topic);

// ------------ PIN CONFIGURATION ------------

#define TRIG_PIN D5
#define ECHO_PIN D6

#define GREEN_LED D1
#define YELLOW_LED D2
#define RED_LED D7

// ------------ BIN CONFIGURATION ------------

// Adjust this according to your actual bin height
const float BIN_HEIGHT_CM = 30.0;

// Garbage level thresholds
const float MEDIUM_LEVEL = 50.0;
const float FULL_LEVEL = 80.0;

// ------------ TIMING ------------

unsigned long previousMillis = 0;
const unsigned long SEND_INTERVAL = 3000;

// ------------ VARIABLES ------------

float distanceCM = 0;
float garbageLevel = 0;

int binStatus = 0;

bool sensorValid = false;

// ------------ READ ULTRASONIC SENSOR ------------

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2.0;

  if (distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

// ------------ CALCULATE GARBAGE LEVEL ------------

void calculateGarbageLevel() {

  distanceCM = readDistance();

  if (distanceCM < 0) {

    sensorValid = false;

    Serial.println("ERROR: Ultrasonic Sensor Reading Failed!");

    return;
  }

  sensorValid = true;

  garbageLevel =
    ((BIN_HEIGHT_CM - distanceCM) / BIN_HEIGHT_CM) * 100.0;

  garbageLevel = constrain(garbageLevel, 0, 100);

  // Determine bin status
  if (garbageLevel >= FULL_LEVEL) {

    binStatus = 2;

  }
  else if (garbageLevel >= MEDIUM_LEVEL) {

    binStatus = 1;

  }
  else {

    binStatus = 0;
  }
}

// ------------ CONTROL LED INDICATORS ------------

void controlLEDs() {

  // Turn OFF all LEDs first
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  if (!sensorValid) {
    // Sensor error: all LEDs remain OFF
    return;
  }

  if (binStatus == 0) {

    // LOW garbage level
    digitalWrite(GREEN_LED, HIGH);

    Serial.println("BIN STATUS: LOW");

  }
  else if (binStatus == 1) {

    // MEDIUM garbage level
    digitalWrite(YELLOW_LED, HIGH);

    Serial.println("BIN STATUS: MEDIUM");

  }
  else {

    // FULL garbage level
    digitalWrite(RED_LED, HIGH);

    Serial.println("BIN STATUS: FULL - COLLECTION REQUIRED!");

  }
}

// ------------ SEND DATA TO KIWISIOT ------------

void sendToKiwisIoT() {

  if (!sensorValid) {

    Serial.println("Invalid sensor reading. Upload skipped.");

    return;
  }

  // Channel 0: Distance
  String distanceData = String(distanceCM, 2);

  kiwisiot.send("0", distanceData);

  // Channel 1: Garbage percentage
  String levelData = String(garbageLevel, 2);

  kiwisiot.send("1", levelData);

  // Channel 2: Bin status
  String statusData = String(binStatus);

  kiwisiot.send("2", statusData);

  Serial.println();
  Serial.println("------ KIWISIOT UPLOAD ------");

  Serial.print("Distance: ");
  Serial.print(distanceData);
  Serial.println(" cm");

  Serial.print("Garbage Level: ");
  Serial.print(levelData);
  Serial.println(" %");

  Serial.print("Bin Status: ");
  Serial.println(statusData);

  Serial.println("Data sent to KiwisIoT!");
}

// ------------ DISPLAY SENSOR DATA ------------

void displayData() {

  Serial.println();
  Serial.println("================================");

  Serial.println(" SMART GARBAGE MONITORING");

  Serial.println("================================");

  if (!sensorValid) {

    Serial.println("Sensor Status: ERROR");

  }
  else {

    Serial.print("Distance: ");
    Serial.print(distanceCM);
    Serial.println(" cm");

    Serial.print("Garbage Level: ");
    Serial.print(garbageLevel);
    Serial.println(" %");

    Serial.print("Bin Status: ");

    if (binStatus == 0) {
      Serial.println("LOW");
    }
    else if (binStatus == 1) {
      Serial.println("MEDIUM");
    }
    else {
      Serial.println("FULL");
    }
  }

  Serial.println("================================");
}

// ------------ SETUP ------------

void setup() {

  Serial.begin(115200);

  // Configure ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Configure LEDs
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  // Turn OFF all LEDs
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  Serial.println();
  Serial.println("================================");
  Serial.println(" SMART GARBAGE COLLECTION");
  Serial.println(" NODEMCU ESP8266 + KIWISIOT");
  Serial.println("================================");

  // Initialize KiwisIoT
  Serial.println("Connecting to KiwisIoT...");

  kiwisiot.begin();

  Serial.println("KiwisIoT Initialized!");
  Serial.println("System Started Successfully!");
}

// ------------ MAIN LOOP ------------

void loop() {

  // Maintain KiwisIoT connection
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= SEND_INTERVAL) {

    previousMillis = currentMillis;

    // Read sensor and calculate level
    calculateGarbageLevel();

    // Update LED indicators
    controlLEDs();

    // Display readings
    displayData();

    // Upload readings
    sendToKiwisIoT();
  }

  delay(10);
}
