
/*
  Exercise - collect moist
  hint: LED strip will show blue color and water pattern
        water sounds are playing
  sensor: moisture sensor will meaasure moisture
  actuator: vibration motor will vibrate in heart beat pattern
*/
#include <FastLED.h> // LED library 
#include <DFRobotDFPlayerMini.h>
#include <SoftwareSerial.h>
#include <Wire.h>

//hint
//LEDs
#define NUM_LEDS 30// CHANGE
#define DATA_PIN 9
#define LED_TYPE WS2812
#define COLOR_ORDER GRB
uint8_t max_bright = 50; 
CRGB leds[NUM_LEDS];
int ledCounter = 0;
unsigned long lastLedAction = 0;
int ledIntervalTime = 40;  //ms
bool givingHint = true;

//MP3
SoftwareSerial mySoftwareSerial(10, 11); // RX, TX
DFRobotDFPlayerMini myDFPlayer;

// rain sensor
int moistPin = A0;
int j = 0;
bool isMoist = false;

// feedback
int motorPin = 12;

void setup() {
  Serial.begin(115200);
  pinMode(motorPin, OUTPUT);
  LEDS.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(max_bright);
  pinMode(moistPin, INPUT);
  // sounds
  mySoftwareSerial.begin(9600);
  Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));

  if (!myDFPlayer.begin(mySoftwareSerial)) {  //Use softwareSerial to communicate with mp3.
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while (true);
  }
  Serial.println(F("DFPlayer Mini online."));

  myDFPlayer.volume(10);  //Set volume value. From 0 to 30
  myDFPlayer.play(1);  //Play the first mp3
}

void loop() {
    if (givingHint) {
      Serial.println("I am hinting");
      ledTinyLoop();
      soundHint();
      Serial.println("I am sensing");
      moistSensing();
      Serial.println("I am reacting");
      vibrationfeedback();
    }  else {
      reset();
    }
}

void soundHint() {
  static unsigned long timer = millis();
  if (millis() - timer > 8000) {
    timer = millis();
    myDFPlayer.next();  //Play next mp3 every 8 second.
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
      leds[ledCounter - 15] = CRGB::DeepSkyBlue;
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

void moistSensing() { // Sensing: moist sensor
  int data = analogRead(moistPin);
  j = 1023 - data;
  Serial.println(j);

  if (j > 900) {
    int i;
    for (i = 0; i < 256; i++) {
      isMoist = true;
    }
  } else {
    isMoist = false;
  }
}

void vibrationfeedback() { // actuator: Vibration
  if (isMoist == true) {
    givingHint = false;
    myDFPlayer.pause();  //pause the mp3
    for (int i = 0; i < NUM_LEDS; i++) {  // allemaal uit
      leds[i] = CRGB::Black;
    }
    FastLED.show();
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(100);
    digitalWrite(motorPin, HIGH);
    delay(100);
    digitalWrite(motorPin, LOW);
    delay(1000);
  }
}

void reset() {
  Serial.println("I am waiting 15s");
  delay(240000);   //add delay, then restart 4 demoday purposes
  isMoist = false;
  givingHint = true;
  Serial.println("Restarted exercise");
}
