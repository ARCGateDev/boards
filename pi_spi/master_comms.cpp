// EXAMPLE CODE
// Here to be a patch fix for the lost code to demo
#pragma once
#include <SPI.h>
#include <Arduino.h>

constexpr int PIN_SCK  = 6;
constexpr int PIN_MISO = 2;
constexpr int PIN_MOSI = 7;
constexpr int PIN_CS   = 10;

// Master
void setup() {
    Serial.begin(115200);
    
    pinMode(PIN_CS, OUTPUT);
    digitalWrite(PIN_CS, HIGH);
    
    SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
}

void loop() {
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));

    digitalWrite(PIN_CS, LOW);
    uint16_t message = SPI.transfer(0x55, sizeof(0x55));
    digitalWrite(PIN_CS, HIGH);

    SPI.endTransaction();

    delay(500);
}


// Slave
void setup() {

}

void loop() {

}