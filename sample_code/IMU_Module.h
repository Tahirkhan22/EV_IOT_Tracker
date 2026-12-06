#pragma once
bool IMU_Init();
bool IMU_Read(float &x, float &y, float &z);
const char *IMU_Detect(float x, float y, float z, bool parked);

