#pragma once

#include <Arduino.h>
#include <TinyGPSPlus.h>

// GPS state structure
struct GPSState {
    double latitude = 29.938971327453903;
    double longitude = 77.56449807342506;
    double lastLatitude = 29.938971327453903;
    double lastLongitude = 77.56449807342506;
    bool hasValidFix = false;
    bool hasLastLocation = false;
    unsigned long lastGPSRead = 0;
    
    // GPS time data
    bool hasValidTime = false;
    int gpsHour = 0;
    int gpsMinute = 0;
    int gpsSecond = 0;
    int gpsDay = 1;
    int gpsMonth = 1;
    int gpsYear = 2025;
    
    // Continuous GPS transmission
    bool continuousMode = false;
    uint32_t targetID = 0;
    unsigned long intervalMinutes = 5;
    unsigned long intervalSeconds = 0;
    unsigned long lastTransmission = 0;
};

extern GPSState gpsState;
extern TinyGPSPlus gps;

// GPS functions
void initializeGPS();
void readGPS();
void parseNMEA(String sentence);
void sendGPSLocation(Stream* stream, uint32_t targetID);
void handleContinuousGPS();
String getGPSTimestamp();