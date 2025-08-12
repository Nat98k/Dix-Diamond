#include <FastLED.h>  // LED library
#include <Adafruit_TiCoServo.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>


//hint
bool givingHint = true;
//LEDs
#define NUM_LEDS 15
#define DATA_PIN 11
#define LED_TYPE WS2812
#define COLOR_ORDER GRB
uint8_t max_bright = 50;
CRGB leds[NUM_LEDS];
int ledCounter = 0;
unsigned long lastLedAction = 0;
int ledIntervalTime = 40;  //ms

//MP3
SoftwareSerial mySoftwareSerial(6, 7); // RX, TX
DFRobotDFPlayerMini myDFPlayer;

// sensor
int piezo = A0;
int sensorReading = 0;      // variable to store the value read from the sensor pin
const int threshold = 100;  // threshold value to decide when the detected sound is a knock or not
bool woodHasBeenKnocked = false;
bool showingHoles = false;
unsigned long lastPiezoKnocked = 0;
const int knockInterval = 200;

// feedback
Adafruit_TiCoServo myservo;
#define servoPin 9
int angleClosed = 0;
//int angleOpen = 90;

void setup() {
  Serial.begin(115200);
  LEDS.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.setBrightness(max_bright);
  myservo.attach(servoPin);
  myservo.write(angleClosed);  // servo goes back to looking right - the yellow thingy on it
  //MP3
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

  myDFPlayer.volume(30);  //Set volume value. From 0 to 30
  myDFPlayer.play(1);  //Play the first mp3
}

void loop() {
  if (givingHint) {
    ledTinyLoop();
    soundHint();
    piezoSensing();
    servofeedback();
  } else {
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
  for (int i = 0; i <= NUM_LEDS; i++) {
    leds[i] = CRGB::OrangeRed;
    FastLED.show();
  }
  delay(100);
  for (int i = 0; i <= NUM_LEDS; i++) {
    leds[i] = CRGB::Black;
    FastLED.show();
  }
  delay(100);
  for (int i = 0; i <= NUM_LEDS; i++) {
    leds[i] = CRGB::OrangeRed;
    FastLED.show();
  }
  delay(100);
  for (int i = 0; i <= NUM_LEDS; i++) {
    leds[i] = CRGB::Black;
    FastLED.show();
  }
    delay(100);
  for (int i = 0; i <= NUM_LEDS; i++) {
    leds[i] = CRGB::OrangeRed;
    FastLED.show();
  }
  delay(1000);
  for (int i = 0; i <= NUM_LEDS; i++) {
    leds[i] = CRGB::Black;
    FastLED.show();
  }
}
void piezoSensing() {                 //Sensing: Piezo
  sensorReading = analogRead(piezo);  // read the sensor and store it in the variable sensorReading
  if (sensorReading >= threshold) {
    if (millis() - lastPiezoKnocked > knockInterval) {
      Serial.println(sensorReading);
      Serial.println("knock");
      woodHasBeenKnocked = true;
      lastPiezoKnocked = millis();
    }
  }
}

void servofeedback() {  //Actuator: Servo motor
  if (woodHasBeenKnocked && !showingHoles) {
    givingHint = false;
    for (int i = 0; i < NUM_LEDS; i++) {  // allemaal uit
      leds[i] = CRGB::Black;
    }
    FastLED.show();
    int pos = 0;
    Serial.println("I am showing holes");
    for (pos = 0; pos <= 90; pos += 1) {  // goes from 0 degrees to 180 degrees
      myservo.write(pos);                  // tell servo to go to position in variable 'pos'
      delay(15);
    }
    showingHoles == true;  // servo ends up looking left
  }
}


void reset() {
  Serial.println("wait 15s");
  delay(240000);                       //add delay, then restart 4 demoday purposes
  int pos = 0;
  for (pos = 90; pos >= 0; pos--) {  // goes from 180 degrees to 0 degrees // servo goes back to looking right - the yellow thingy on it
    myservo.write(pos);               // tell servo to go to position in variable 'pos'
    delay(15);                        // waits 15ms for the servo to reach the position
  }
  givingHint = true;
  showingHoles = false;
  woodHasBeenKnocked = false;

  Serial.println("Restarted exercise");
}
