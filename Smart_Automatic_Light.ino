#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ESP32 pins
#define PIR_PIN 27
#define LDR_PIN 34
#define LED_PIN 26

// Adjust after checking Serial Monitor
#define DARK_THRESHOLD 1800

void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  // Initialize OLED
  Wire.begin(21, 22);

  if (!display.begin(
    SSD1306_SWITCHCAPVCC, 0x3C)) {

    Serial.println("OLED not found!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("Automatic Light");
  display.setCursor(25, 35);
  display.println("System Starting");
  display.display();

  delay(3000);
}

void loop() {

  // Read sensors
  int motion = digitalRead(PIR_PIN);
  int lightValue = analogRead(LDR_PIN);

  // Check darkness
  bool isDark = lightValue < DARK_THRESHOLD;

  // Automatic light control
  bool ledStatus = isDark && (motion == HIGH);

  digitalWrite(LED_PIN, ledStatus ? HIGH : LOW);

  // Serial Monitor
  Serial.print("LDR Value: ");
  Serial.print(lightValue);

  Serial.print(" | Motion: ");
  Serial.print(motion);

  Serial.print(" | LED: ");
  Serial.println(ledStatus ? "ON" : "OFF");

  // OLED display
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART AUTOMATIC LIGHT");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  display.setCursor(0, 20);
  display.print("Light: ");
  display.println(isDark ? "DARK" : "BRIGHT");

  display.setCursor(0, 32);
  display.print("Motion: ");
  display.println(motion ? "DETECTED" : "NONE");

  display.setCursor(0, 44);
  display.print("LED: ");
  display.println(ledStatus ? "ON" : "OFF");

  display.display();

  delay(300);
}
