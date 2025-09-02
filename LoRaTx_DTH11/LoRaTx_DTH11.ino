/*
  Project:    LoRa Weather Transmitter (Humidity + Temperature)
  Author:     K P Lohit Kumar
  Email:      kplohit@gmail.com
  WhatsApp:   +91 9886582125
  Date:       01/09/2025
  Version:    1.0.0
  Board:      ESP32-WROOM-32E with LoRa module and DHT11

  Description:
  This program reads humidity and temperature from a DHT11 sensor
  and transmits the values over LoRa at 866 MHz using an ESP32.
*/

#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>

// === LoRa Pin Definitions ===
#define LORA_SS    4    // LoRa chip select (NSS)
#define LORA_RST   14   // LoRa reset
#define LORA_DIO0  2    // LoRa IRQ

// === DHT Sensor Definitions ===
#define DHTPIN     15   // Connect DHT11 signal to GPIO 15 (change if needed)
#define DHTTYPE    DHT11
DHT dht(DHTPIN, DHTTYPE);

// === Global Variables ===
int packetCounter = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Initialize DHT sensor
  dht.begin();

  // Initialize LoRa
  Serial.println("\n--- LoRa Weather TX ---");
  Serial.println("Initializing LoRa...");
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  // Start LoRa at 866 MHz (suitable for India)
  if (!LoRa.begin(866E6)) {
    Serial.println("LoRa init failed. Check connections.");
    while (true); // Halt if failed
  }

  LoRa.setSyncWord(0xF3); // Sync word must match receiver
  Serial.println("LoRa init succeeded!");
}

void loop() {
  delay(2000); // Wait between readings

  // Read sensor data
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Celsius

  // Check for read errors
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Error: Failed to read from DHT11!");
    return;
  }

  // Prepare message
  String message = "Packet-" + String(packetCounter) +
                   " | Temp: " + String(temperature, 1) + "°C" +
                   " | Humidity: " + String(humidity, 1) + "%";

  // Send over LoRa
  LoRa.beginPacket();
  LoRa.print(message);
  LoRa.endPacket();

  // Log to Serial Monitor
  Serial.println("Sent: " + message);
  packetCounter++;
}
