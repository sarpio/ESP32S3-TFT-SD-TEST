#include <Arduino.h>

#include <TFT_eSPI.h>
#include <SD.h>
#include <SPI.h>
#include <FS.h>
#include "Encoder.h"

#define SD_CS 9
#define SPI_SCK 12
#define SPI_MISO 13
#define SPI_MOSI 11

Encoder enc(38, 39, 40, true, 4, 80);
TFT_eSPI tft = TFT_eSPI();
SPIClass hspi(HSPI);

#define SD_CS 9

struct Station {
    String name;
    String url;
};
static const int MAX_STATIONS = 200;
Station stations[MAX_STATIONS];
String SELECTED = "/selectedStation.txt";
String STATIONS_FILE = "/stations.csv";
int currentStation = 0;
int selectedStation = 0;
int stationCount = 0;

void loadStationsFromFile() {
    if (!SD.begin(SD_CS, hspi)) {
        Serial.println("SD mount failed / no card");
        tft.fillScreen(TFT_BLACK);
        tft.drawCentreString("SD ERROR", tft.width()/2, tft.height()/2, 4);
        return;
    }

    if (!SD.exists(STATIONS_FILE.c_str())) {
        Serial.println("stations.csv does not exist");
        tft.fillScreen(TFT_BLACK);
        tft.drawCentreString("No stations.csv", tft.width()/2, tft.height()/2, 4);
        return;
    }

    File file = SD.open(STATIONS_FILE.c_str(), FILE_READ);
    if (!file) {
        Serial.println("Failed to open stations.csv");
        tft.fillScreen(TFT_BLACK);
        tft.drawCentreString("Open failed", tft.width()/2, tft.height()/2, 4);
        return;
    }

    while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() == 0) continue;

        int sep = line.indexOf(',');
        if (sep == -1) continue;

        if (stationCount >= MAX_STATIONS) break;

        stations[stationCount].name = line.substring(0, sep);
        stations[stationCount].url  = line.substring(sep + 1);
        stations[stationCount].name.trim();
        stations[stationCount].url.trim();
        stationCount++;
    }
    file.close();
}

void readDefaultStation() {
    if (!SD.begin(SD_CS, hspi)) {
        Serial.println("SD mount failed / no card");
        tft.fillScreen(TFT_BLACK);
        tft.drawCentreString("SD ERROR", tft.width()/2, tft.height()/2, 4);
        return;
    }
    if (!SD.exists(SELECTED.c_str())) {
        File f = SD.open(SELECTED.c_str(), FILE_WRITE);
        if (f) {
            f.println(0);
            f.close();
        } else {
            Serial.println("Failed to create selectedStation.txt");
        }
    } else {
        File f = SD.open(SELECTED.c_str(), FILE_READ);
        if (f) {
            String content = f.readStringUntil('\n');
            content.trim();
            currentStation = content.toInt();
            Serial.printf("Current station index read from SD: %d\n", currentStation);
            f.close();
        } else {
            Serial.println("Failed to open selectedStation.txt");
        }
    }
}

void saveSelectedStation(int index) {
    if (!SD.begin(SD_CS, hspi)) {
        Serial.println("SD mount failed / no card");
        tft.fillScreen(TFT_BLACK);
        tft.drawCentreString("SD ERROR", tft.width()/2, tft.height()/2, 4);
        return;
    }
    File f = SD.open(SELECTED.c_str(), FILE_WRITE);
    if (f) {
        f.println(index);
        f.close();
        Serial.printf("Saved current station index to SD: %d\n", index);
    } else {
        Serial.println("Failed to open selectedStation.txt for writing");
    }
}

void setup() {
    Serial.begin(115200);
    delay(200);

    // Start HSPI
    hspi.begin(TFT_SCLK, TFT_MISO, TFT_MOSI, -1);

    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    delay(1000);
    loadStationsFromFile();
    tft.drawString("Stations: " + String(stationCount), 100, 110, 4);
    readDefaultStation();
    tft.drawString("Selected: " + String(currentStation), 100, 150, 4);
}

void loop() {
    Encoder::Event e = enc.read();
    if (e == Encoder::RIGHT) {
        currentStation = (currentStation + 1) % stationCount;
        tft.fillScreen(TFT_BLACK);
        tft.drawString("Current: " + String(currentStation + 1) + ". " + String(stations[currentStation].name), 10, 40, 4);

    }

    if (e == Encoder::LEFT) {
        currentStation = (currentStation - 1 + stationCount) % stationCount;
        tft.fillScreen(TFT_BLACK);
        tft.drawString("Current: " + String(currentStation + 1) + ". " + String(stations[currentStation].name), 10, 40, 4);
    }

    if (e == Encoder::BUTTON) {
        selectedStation = currentStation;
        tft.fillScreen(TFT_BLACK);
        tft.drawString("Selected: " + String(selectedStation + 1) + ". " + String(stations[selectedStation].name), 10, 40, 4);
        saveSelectedStation(selectedStation);
    }
}