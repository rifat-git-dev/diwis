/*
 * Water Level Indicator with Alarm
 * Pins:
 * - Ultrasonic Trig: D9
 * - Ultrasonic Echo: D10
 * - OLED SDA: A4
 * - OLED SCL: A5
 * - Alarm/Buzzer: A3 (Beeps when FULL or EMPTY)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Pin Definitions ---
#define TRIG_PIN 9
#define ECHO_PIN 10
#define ALARM_PIN A3   // The 5th pin you mentioned

// --- OLED Configuration ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C 

// --- Tank Settings (Calibrate these!) ---
const int TANK_DEPTH = 20; // Total depth in cm (Sensor to bottom)
const int FULL_GAP = 2;    // Distance in cm (Sensor to water when full)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // Initialize Serial for debugging
  Serial.begin(9600);

  // Initialize Pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(ALARM_PIN, OUTPUT); // Set A3 as output for Buzzer/LED

  // Initialize OLED
  // Note: on Arduino Nano, Wire library automatically uses A4 (SDA) and A5 (SCL)
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed. Check A4/A5 connections."));
    for(;;);
  }

  // Startup Screen
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.println("System Starting...");
  display.display();
  delay(1000);
}

void loop() {
  // 1. Measure Distance
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.034 / 2;

  // 2. Calculate Percentage
  int waterHeight = TANK_DEPTH - distance;
  int percentage = map(waterHeight, 0, TANK_DEPTH - FULL_GAP, 0, 100);

  // Clamp values between 0 and 100
  if (percentage < 0) percentage = 0;
  if (percentage > 100) percentage = 100;

  // 3. Logic for Pin A3 (Alarm)
  // Beep if Tank is very LOW (<10%) or very FULL (>95%)
  if (percentage < 10 || percentage > 95) {
    digitalWrite(ALARM_PIN, HIGH); // Turn Buzzer/LED ON
  } else {
    digitalWrite(ALARM_PIN, LOW);  // Turn Buzzer/LED OFF
  }

  // 4. Update OLED Display
  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Water Level:");

  // Percentage Text
  display.setTextSize(3);
  display.setCursor(30, 25);
  display.print(percentage);
  display.print("%");

  // Status Message at bottom
  display.setTextSize(1);
  display.setCursor(0, 55);
  if (percentage > 95) {
    display.print("STATUS: FULL!");
  } else if (percentage < 10) {
    display.print("STATUS: EMPTY!");
  } else {
    display.print("STATUS: Normal");
  }

  display.display();

  delay(500); // Update every half second
}