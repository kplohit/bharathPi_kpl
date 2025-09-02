/*
  Project:    LoRa Weather Receiver (Humidity + Temperature)
  Author:     K P Lohit Kumar
  Email:      kplohit@gmail.com
  WhatsApp:   +91 9886582125
  Date:       01/09/2025
  Version:    1.0.0
  Board:      ESP32-WROOM-32E with LoRa module

  Description:
  This receiver listens on 866 MHz LoRa and prints
  incoming humidity and temperature data to Serial Monitor.
*/

#include <SPI.h>
#include <LoRa.h>

// === LoRa Pin Definitions ===
#define LORA_SS    4    // LoRa chip select (NSS)
#define LORA_RST   14   // LoRa reset
#define LORA_DIO0  2    // LoRa IRQ

void setup() {
  Serial.begin(115200);
  while (!Serial); // Wait for serial monitor

  Serial.println("\n--- LoRa Weather RX ---");
  Serial.println("Initializing LoRa...");

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(866E6)) {
    Serial.println("LoRa init failed. Check connections.");
    while (true); // Halt if failed
  }

  LoRa.setSyncWord(0xF3); // Must match the transmitter
  Serial.println("LoRa init succeeded!");
  Serial.println("Waiting for incoming data...\n");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    Serial.print("[LoRa] Received packet: ");

    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }

    Serial.println(received);

    int rssi = LoRa.packetRssi();
    Serial.print("Signal Strength (RSSI): ");
    Serial.print(rssi);
    Serial.println(" dBm\n");
  }
}
