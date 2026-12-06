#include <Arduino.h>
#include "Config.h"
#include "CAN_Module.h"
#include "IMU_Module.h"
#include "GPS_Module.h"
#include "LTE_Module.h"
#include "Power_Module.h"

int soc = -1;
float speed = -1;
float x = 0, y = 0, z = 0;
double latitude = 0, longitude = 0;
bool gpsValid = false, imuValid = false;
bool mainPower = true, parked = true, lastPower = true;
bool modemReady = false, gpsReady = false;
String lastEvent = "normal";
unsigned long lastReport = 0;

void setup() {
    Serial.begin(115200);
    delay(500);
  
    Power_Init();
    Serial.println(CAN_Init() ? "CAN ready" : "CAN failed");
    Serial.println(IMU_Init() ? "IMU ready" : "IMU failed");
    modemReady = LTE_Init();
    if (modemReady) {
        gpsReady = GPS_Init();
        Serial.println(gpsReady ? "GNSS started" : "GNSS start failed");
        Serial.println(LTE_ConnectMQTT() ? "MQTT ready" : "MQTT failed");
    }
    mainPower = Power_MainAvailable();
    parked = Power_IsParked();
    lastPower = mainPower;
    if (!mainPower) Serial.println("Booted without main power; backup expected");
    
}



void sendTelemetry(const char *event) {
    // null for unavailable values 
    String payload = {" "};

    payload += ",\"soc\":"; payload += soc >= 0 ? String(soc) : String("null");
    payload += ",\"speed_kmh\":"; payload += speed >= 0 ? String(speed, 1) : String("null");
    payload += ",\"lat\":"; payload += gpsValid ? String(latitude, 6) : String("null");
    payload += ",\"lon\":"; payload += gpsValid ? String(longitude, 6) : String("null");
    payload += ",\"gps_valid\":"; payload += gpsValid ? "true" : "false";
    payload += ",\"main_power\":"; payload += mainPower ? "true" : "false";
    payload += ",\"parked\":"; payload += parked ? "true" : "false";
    payload += ",\"imu_valid\":"; payload += imuValid ? "true" : "false";
    payload += ",\"event\":\""; payload += event; payload += "\"}";
     Serial.println(payload);
    if (!LTE_Publish(payload)) Serial.println("MQTT not sent (demo has no retry queue)");
}

void loop() {
    
    mainPower = Power_MainAvailable();
    parked = Power_IsParked();
    CAN_Read(soc, speed);
   
    if (!mainPower) { soc = -1; speed = -1; } // assumes vehicle CAN stops on loss
    imuValid = IMU_Read(x, y, z);
    String event = imuValid ? IMU_Detect(x, y, z, parked) : "imu_unavailable";
    bool periodic = millis() - lastReport >= REPORT_MS;
    if (periodic) {
        gpsValid = gpsReady && GPS_Read(latitude, longitude);
        Serial.printf("X=%.2f Y=%.2f Z=%.2f g | %s\n", x, y, z, parked ? "PARKED" : "DRIVING");
    }
    if (mainPower != lastPower) {
        sendTelemetry(mainPower ? "main_power_restored" : "main_power_lost");
        lastPower = mainPower;
    }
    if (event != lastEvent) {
        Serial.println("IMU event: " + event);
        sendTelemetry(event.c_str());
        lastEvent = event;
    }
    if (periodic) {
        sendTelemetry(event.c_str());
        lastReport = millis();
    }
    delay(100);
}
