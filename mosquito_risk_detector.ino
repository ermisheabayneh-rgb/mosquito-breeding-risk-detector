
 /**Wiring
Sensor	    Sensor pin	Arduino
Ultrasonic	VCC	        5V
	          GND	        GND
	          TRIG        Pin 9
	          ECHO	      Pin 10
Soil	      VCC	        5V
	          GND	        GND
	          SIG	        A0
Water	      VCC	        5V
	          GND	        GND
	          SIG	        A1 
  **/
 
// Mosquito Breeding Risk Detector
// Arduino Uno + HC-SR04 + soil moisture sensor + water level sensor

// ===== PINS =====
const int TRIG = 9, ECHO = 10;
const int SOIL = A4, WATER = A0;

// ===== CHANGE THESE AFTER CALIBRATION =====
const int SOIL_THRESHOLD = 600;
const bool SOIL_LOWER_WHEN_WET = true;     // false if wet soil gives a HIGHER number
const int WATER_THRESHOLD = 300;

const float TOLERANCE = 02.0;               // allowed level change in cm
const float MAX_DISTANCE = 100.0;          // cm
const unsigned long STILL_TIME = 10000UL;  // 10 seconds for the demo
// ==========================================

float reference = -1;
unsigned long stillSince = 0;

int readAverage(int pin) {
  long total = 0;
  for (int i = 0; i < 10; i++) {
    total += analogRead(pin);
    delay(10);
  }
  return total / 10;
}

float singleDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 30000);
  if (duration == 0) return -1;
  float d = duration * 0.0343 / 2;
  if (d < 2 || d > 400) return -1;
  return d;
}

// Median of 5 readings, to ignore random spikes
float getDistance() {
  float r[5];
  int n = 0;
  for (int i = 0; i < 5; i++) {
    float d = singleDistance();
    if (d > 0) r[n++] = d;
    delay(60);
  }
  if (n < 3) return -1;

  for (int i = 0; i < n - 1; i++) {
    for (int j = i + 1; j < n; j++) {
      if (r[j] < r[i]) {
        float t = r[i];
        r[i] = r[j];
        r[j] = t;
      }
    }
  }
  return r[n / 2];
}

bool isStagnant(bool hasWater, float d) {
  if (!hasWater || d < 0 || d > MAX_DISTANCE) {
    reference = -1;
    return false;
  }
  if (reference < 0 || abs(d - reference) > TOLERANCE) {
    reference = d;
    stillSince = millis();
    return false;
  }
  return millis() - stillSince >= STILL_TIME;
}

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  digitalWrite(TRIG, LOW);
  Serial.begin(9600);
  Serial.println("Mosquito Risk Detector started");
}

void loop() {
  int soil = readAverage(SOIL);
  int water = readAverage(WATER);
  float d = getDistance();

  bool wet = SOIL_LOWER_WHEN_WET ? soil < SOIL_THRESHOLD : soil > SOIL_THRESHOLD;
  bool hasWater = water > WATER_THRESHOLD;
  bool stagnant = isStagnant(hasWater, d);
  int score = wet + hasWater + stagnant;

  Serial.println("------------------------");
  Serial.print("Soil: ");
  Serial.print(soil);
  Serial.println(wet ? " (WET)" : " (DRY)");

  Serial.print("Water: ");
  Serial.print(water);
  Serial.println(hasWater ? " (PRESENT)" : " (NOT PRESENT)");

  Serial.print("Distance: ");
  if (d < 0) Serial.println("no reading, check the ultrasonic sensor");
  else {
    Serial.print(d);
    Serial.println(" cm");
  }

  Serial.print("Stagnant: ");
  Serial.println(stagnant ? "YES" : "NO");

  if (score == 0)     Serial.println(">> LOW RISK");
  else if (score < 3) Serial.println(">> MEDIUM RISK");
  else                Serial.println(">> HIGH RISK: possible mosquito breeding area");

  delay(500);
}