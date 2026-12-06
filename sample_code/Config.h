#pragma once



constexpr bool CAN_BENCH_MODE = false; 

constexpr int CAN_TX = 25, CAN_RX = 33;
constexpr int IMU_SDA = 21, IMU_SCL = 22;
constexpr int MODEM_TX = 17, MODEM_RX = 16;
constexpr int POWER_PIN = 27, PARK_PIN = 26;
constexpr int MODEM_BAUD = 115200;
constexpr float THEFT_THRESHOLD = 0.35f, CRASH_THRESHOLD = 3.0f;
constexpr unsigned long REPORT_MS = 5000;


constexpr char APN[] = "YOUR_APN";
constexpr char MQTT_HOST[] = "YOUR_BROKER_HOST";
constexpr char MQTT_CLIENT[] = "tracker-demo-001";
constexpr char MQTT_TOPIC[] = "demo/tracker001/telemetry";
