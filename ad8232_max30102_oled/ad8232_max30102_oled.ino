#include <Wire.h>
#include "MAX30105.h"
#include "Adafruit_GFX.h"
#include "Adafruit_SSD1306.h"
#include "spo2_algorithm.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

MAX30105 particleSensor;

// Change buffer type from uint16_t to uint32_t
uint32_t irBuffer[100];  // Now uint32_t, as required by the library
uint32_t redBuffer[100]; // Now uint32_t, as required by the library
int32_t spo2;
int8_t validSPO2;
int32_t heartRate;
int8_t validHeartRate;

void setup() {
    pinMode(10, INPUT); // Setup for leads off detection LO +
    pinMode(11, INPUT); // Setup for leads off detection LO -
    Serial.begin(115200);
    Wire.begin();

    // Initialize OLED
    if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("SSD1306 allocation failed");
        while (1);
    }
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(WHITE);
    oled.setCursor(10, 10);
    oled.println("Initializing...");
    oled.display();

    // Initialize MAX30102
    Serial.println("Initializing MAX30102...");
    if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
        Serial.println("MAX30102 NOT found! Check wiring.");
        oled.clearDisplay();
        oled.setCursor(10, 10);
        oled.println("MAX30102 NOT found!");
        oled.display();
        while (1);
    }

    Serial.println("MAX30102 found!");
    particleSensor.setup();
    particleSensor.setPulseAmplitudeRed(0x30);
    particleSensor.setPulseAmplitudeIR(0x30);

    oled.clearDisplay();
    oled.setCursor(10, 10);
    oled.println("MAX30102 Ready!");
    oled.display();
    delay(1000);
}

void loop() {
    // Fill buffers with 100 samples
    for (int i = 0; i < 100; i++) {
        irBuffer[i] = particleSensor.getIR();
        redBuffer[i] = particleSensor.getRed();
        delay(10);
    }

    // Compute heart rate & SpO₂
    maxim_heart_rate_and_oxygen_saturation(irBuffer, 100, redBuffer, &spo2, &validSPO2, &heartRate, &validHeartRate);

    // Display on OLED
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setCursor(10, 10);
    oled.print("Heart Rate: ");
    if (validHeartRate) oled.print(heartRate);
    else oled.print("--");
    oled.println(" BPM");

    oled.setCursor(10, 30);
    oled.print("SpO2: ");
    if (validSPO2) oled.print(spo2);
    else oled.print("--");
    oled.println(" %");

    // Fake body temperature estimation (replace with actual sensor)
    float temperature = 36.5 + (random(-10, 10) / 10.0);  
    oled.setCursor(10, 50);
    oled.print("Temp: ");
    oled.print(temperature, 1);
    oled.println(" C");

    oled.display();

    Serial.print("Heart Rate: ");
    Serial.print(validHeartRate ? heartRate : -1);
    Serial.print(" BPM, SpO2: ");
    Serial.print(validSPO2 ? spo2 : -1);
    Serial.print(" %, Temp: ");
    Serial.print(temperature, 1);
    Serial.println(" C");

// AD8232 Redings
    if((digitalRead(10) == 1)||(digitalRead(11) == 1)){
    Serial.println('!');
  }
  else{
    // send the value of analog input 0:
    Serial.println(analogRead(A0));
  }
  //Wait for a bit to keep serial data from saturating
  delay(100);
}
