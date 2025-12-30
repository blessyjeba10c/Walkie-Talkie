// Call during system initialization to enable GSM SMS queueing
void initializeGsmSmsQueueAndTask();
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

typedef struct {
    char phoneNumber[20];
    char message[160];
} GSM_SMS_Request;

extern QueueHandle_t gsmSmsQueue;
#pragma once

#include <Arduino.h>

// GSM state structure
struct GSMState {
    bool initialized = false;
    bool networkRegistered = false;
    String operatorName = "";
    int signalStrength = 0;
    String phoneNumber = "";
};

extern GSMState gsmState;

// GSM functions
void initializeGSM();
bool waitForGSMResponse(String expectedResponse, unsigned long timeout);
void checkGSMNetwork();
void getGSMSignalStrength();
// Queue an SMS to be sent by the GSM task (non-blocking)
void queueGSMFallbackSMS(String phoneNumber, String message);
void checkIncomingGSMSMS();
void readGSMSMS(int index);