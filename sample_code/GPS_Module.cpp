#include <Arduino.h>
#include <stdio.h>
#include "Config.h"
#include "LTE_Module.h"
#include "GPS_Module.h"

bool GPS_Init() {
   
    return LTE_AT("AT+QGPS=1", "\r\nOK\r\n", 5000);
}

bool GPS_Read(double &latitude, double &longitude) {
    
    String response;
    if (!LTE_AT("AT+QGPSLOC=2", "\r\nOK\r\n", 5000, &response)) return false;
    int start = response.indexOf("+QGPSLOC:");
    if (start < 0) return false;
    // Mode 2 returns UTC, decimal latitude, decimal longitude, ...
    double lat, lon;
    if (sscanf(response.c_str() + start, "+QGPSLOC: %*[^,],%lf,%lf", &lat, &lon) != 2)
        return false;
    if (!(lat >= -90 && lat <= 90 && lon >= -180 && lon <= 180)) return false;
    latitude = lat; longitude = lon;
    return true;
}
