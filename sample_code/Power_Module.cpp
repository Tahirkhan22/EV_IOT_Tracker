#include <Arduino.h>
#include "Config.h"
#include "Power_Module.h"



void Power_Init() {
   
    pinMode(POWER_PIN, INPUT_PULLUP);
    pinMode(PARK_PIN, INPUT_PULLUP);
}

bool Power_MainAvailable() {
   
    return digitalRead(POWER_PIN) == LOW; // PC817 conducts when main power is present
}

bool Power_IsParked() {
    
    return digitalRead(PARK_PIN) == LOW; // Switch closed to GND = parked
}


