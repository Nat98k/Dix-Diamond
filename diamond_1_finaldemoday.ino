/*
  Exercise - burying diamond in soil, placing hand on ground
  hint: LED strip will guide downwards
  sensor: LDR will sense darkness under earth
       moisture sensor will meaasure moisture to determine its under earth
  actuator: vibration motor will give vibration
*/
#include <FastLED.h> // LED library 

//hint
#define NUM_LEDS 15
#define DATA_PIN 12
#define LED_TYPE WS2812
#define COLOR_ORDER GRB
uint8_t max_bright = 50;
CRGB leds[NUM_LEDS];

int ledCounter = 0;
unsigned long lastLedAction = 0;
int ledIntervalTime = 40;  //ms


bool givingHint = true;

// sensors
const int ldrPin = A0;
bool dark = false;
bool inEarth = false;
int period = 50;
unsigned long oldtime = 0;
int darkCounter = 0;

// feedback
int motorPin = 3;

void setup() {
  Serial.begin(9600);
  pinMode(motorPin, OUTPUT);
  pinMode(ldrPin, INPUT); // setup LDR
  LEDS.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(max_bright);
}

void loop() {
  //delay(240000); // wait 4min
  //givingHint = true;
  if (givingHint) {
    ledTinyLoop();
    LdrSensing();
    vibrationfeedback();
  }
  else {
    Serial.println(givingHint);
    reset();
  }
}

void ledTinyLoop() {
  if (millis() - lastLedAction > ledIntervalTime) {
    if (ledCounter == 15) {  // als alle 15 uit, dan eerst nog extra 500 ms wachten
      if (millis() - lastLedAction < 500) {
        return;
      }
    }
    if (ledCounter == 30) {  // als alle 15 aan, dan eerst nog extra 500 ms wachten
      if (millis() - lastLedAction < 500) {
        return;
      }
    }
    lastLedAction = millis();
    if (ledCounter < 15) {
      // stel volgende led in op zwart
      leds[ledCounter] = CRGB::Black;
    } else if (ledCounter < 30) {
      // stel volgende led in op rood
      leds[ledCounter - 15] = CRGB::LawnGreen;
    } else if (ledCounter < 45) {
      // stel volgende led in op zwart
      leds[ledCounter - 30] = CRGB::Black;
    }
    FastLED.show();

    ledCounter++;
    if (ledCounter > 44) {  // uit, aan, uit == 1 cycle, dus dan weer opnieuw beginnen
      ledCounter = 0;
    }
  }
}

void LdrSensing() { // Sensing:
  Serial.print("initial counter: ");
  Serial.println(darkCounter);
  if ((millis() - oldtime) > 50) {
    oldtime = millis();
    int ldrStatus = analogRead(ldrPin);
    Serial.print("I am measuring");
    if (ldrStatus <= 40) { // calibration to fit the light level
      Serial.print("Its DARK,you are under earth: ");
      Serial.println(ldrStatus);
      darkCounter ++;
      Serial.println(darkCounter);
    } else {
      Serial.print("Its BRIGHT,you are over earth: ");
      Serial.println(ldrStatus);
    }
  }
  if (darkCounter > 5) { // added to avoid errors from outliers
    dark = true;
    Serial.println("DAAARRRRKKKK");
  }
}
void vibrationfeedback() { // actuator: Vibration, now LED tho
  if (dark == true) {
    givingHint = false;
    for (int i = 0; i < NUM_LEDS; i++) {  // allemaal uit
      leds[i] = CRGB::Black;
    }
    FastLED.show();
    digitalWrite(motorPin, HIGH);
    delay(1000);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(1000);
    digitalWrite(motorPin, LOW);
    digitalWrite(motorPin, HIGH);
    delay(1000);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(1000);
    digitalWrite(motorPin, LOW);
    digitalWrite(motorPin, HIGH);
    delay(1000);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(1000);
    digitalWrite(motorPin, LOW);
  } else {
    digitalWrite(motorPin, LOW);
  }
}

void reset() {
  Serial.println("I am waiting 4min");
  delay(240000);   //add delay, then restart 4 demoday purposes
  inEarth = false;
  givingHint = true;
  dark = false;
  darkCounter = 0;
  Serial.println("Restarted exercise");
}
