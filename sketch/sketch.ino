#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LDR_PIN 34
#define PIR_PIN 27

#define LED_LIVING 25
#define LED_BEDROOM 26
#define LED_CORRIDOR 33

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);

  pinMode(LED_LIVING, OUTPUT);
  pinMode(LED_BEDROOM, OUTPUT);
  pinMode(LED_CORRIDOR, OUTPUT);

  digitalWrite(LED_LIVING, LOW);
  digitalWrite(LED_BEDROOM, LOW);
  digitalWrite(LED_CORRIDOR, LOW);
  
  Wire.begin(21, 22);

if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
  Serial.println("OLED not detected");
}

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART LIGHTING");
  display.println("System Starting...");
  display.display();

  delay(2000);
}

void loop() {
  int lightValue = analogRead(LDR_PIN);
  int motion = digitalRead(PIR_PIN);

  bool dark = lightValue < 2000;
  bool personDetected = motion == HIGH;

  bool lightsOn = dark && personDetected;

  digitalWrite(LED_LIVING, lightsOn);
  digitalWrite(LED_BEDROOM, lightsOn);
  digitalWrite(LED_CORRIDOR, lightsOn);

  Serial.print("LDR: ");
  Serial.print(lightValue);
  Serial.print(" | Motion: ");
  Serial.print(personDetected ? "DETECTED" : "NONE");
  Serial.print(" | Lights: ");
  Serial.println(lightsOn ? "ON" : "OFF");

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART LIGHTING");

  display.setCursor(0, 15);
  display.print("Light: ");
  display.println(dark ? "DARK" : "BRIGHT");

  display.setCursor(0, 28);
  display.print("Motion: ");
  display.println(personDetected ? "YES" : "NO");

  display.setCursor(0, 41);
  display.print("Lights: ");
  display.println(lightsOn ? "ON" : "OFF");

  display.setCursor(0, 54);
  display.println("Mode: AUTO");

  display.display();

  delay(500);
}