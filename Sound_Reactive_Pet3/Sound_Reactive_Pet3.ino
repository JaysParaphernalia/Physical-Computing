#include <Adafruit_NeoPixel.h>

#define PIN 6
#define NUMPIXELS 12

Adafruit_NeoPixel ring(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

int soundPin = A0;
int buzzerPin = 8;

int mood = 0;
unsigned long lastEvent = 0;

// smoothing
const int samples = 10;
int readings[samples];
int index = 0;
long total = 0;

void setup() {
  pinMode(buzzerPin, OUTPUT);

   ring.begin();
   Serial.begin(9600);

  for (int i = 0; i < samples; i++) readings[i] = 0;

}

int getSmoothedValue() {
  total = total - readings[index];
  readings[index] = analogRead(soundPin);
  total = total + readings[index];

  index = (index + 1) % samples;

  return total / samples;
}

void loop() {

  int soundValue = getSmoothedValue();
  Serial.println(soundValue);

  unsigned long now = millis();


  if (soundValue <= 34) {
    mood = 0; // calm

  }
  else if (soundValue <= 37) {
    mood = 1; // alert
    lastEvent = now;

  }
  else {
    mood = 2; // angry
    lastEvent = now;

  }

  // decay back to calm
  if (now - lastEvent > 1200) {
    mood = 0;

  }

  // OUTPUT

  if (mood == 0) {
    setRing(0, 80, 0);
     noTone(buzzerPin);

  }

  else if (mood == 1) {
    setRing(0, 0, 150);
     tone(buzzerPin, 400, 60);
  }

  else {
    setRing(150, 0, 0);
     one(buzzerPin, 900, 120);
  }

  delay(30);
  
}

void setRing(int r, int g, int b) {
  for (int i = 0; i < NUMPIXELS; i++) {
    ring.setPixelColor(i, ring.Color(r, g, b));

  }

  ring.show();
}