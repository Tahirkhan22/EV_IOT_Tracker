#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include "Config.h"
#include "IMU_Module.h"

static const uint8_t ADDRESS = 0x68;
static bool ready = false, wasParked = false;
static float refX = 0, refY = 0, refZ = 1;

static bool writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(ADDRESS);
    Wire.write(reg);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool IMU_Init() {
   
    Wire.begin(IMU_SDA, IMU_SCL);
    ready = writeRegister(0x6B, 0x00) && // Wake up
            writeRegister(0x1C, 0x18);   // +/-16g, 2048 LSB/g
    return ready;
}



bool IMU_Read(float &x, float &y, float &z) {
    
    if (!ready) return false;
    Wire.beginTransmission(ADDRESS);
    Wire.write(0x3B); 
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(ADDRESS, (uint8_t)6) != 6) return false;
    int16_t raw[3];
    for (int i = 0; i < 3; i++) {
        uint8_t high = Wire.read();
        uint8_t low = Wire.read();
        raw[i] = (int16_t)(((uint16_t)high << 8) | low);
    }
    x = raw[0] / 2048.0f;
    y = raw[1] / 2048.0f;
    z = raw[2] / 2048.0f;
    return true;
}

const char *IMU_Detect(float x, float y, float z, bool parked) {
    if (parked && !wasParked) { refX = x; refY = y; refZ = z; }
    wasParked = parked;
    float magnitude = sqrtf(x*x + y*y + z*z);
    float dx = x-refX, dy = y-refY, dz = z-refZ;
    float movement = sqrtf(dx*dx + dy*dy + dz*dz);
    if (magnitude >= CRASH_THRESHOLD) return "possible_impact";
    if (parked && movement > THEFT_THRESHOLD) return "possible_theft";
    return "normal";
}
