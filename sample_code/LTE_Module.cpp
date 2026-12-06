#include <Arduino.h>
#include <stdio.h>
#include "Config.h"
#include "LTE_Module.h"

static HardwareSerial &modem = Serial2;
static bool connected = false;

static bool waitFor(const char *expected, unsigned long timeout, String *out = nullptr) {
    String response;
    unsigned long start = millis();
    while (millis() - start < timeout) {
        while (modem.available()) {
            response += (char)modem.read();
            if (response.indexOf(expected) >= 0) {
                if (out) *out = response;
                return true;
            }
            if (response.indexOf("\r\nERROR\r\n") >= 0 ||
                response.indexOf("+CME ERROR:") >= 0) {
                if (out) *out = response;
                return false;
            }
        }
        delay(10);
    }
    if (out) *out = response;
    return false;
}

bool LTE_AT(const String &command, const char *expected,
            unsigned long timeout, String *response) {

    while (modem.available()) modem.read();
    modem.print(command);
    modem.print('\r');
    return waitFor(expected, timeout, response);
}

bool LTE_Init() {
   
    modem.begin(MODEM_BAUD, SERIAL_8N1, MODEM_RX, MODEM_TX);

    delay(1000);
    if (!LTE_AT("AT", "\r\nOK\r\n", 3000)) return false;
    return LTE_AT("ATE0", "\r\nOK\r\n", 3000);
}

bool LTE_ConnectMQTT() {
   
    if (String(APN) == "YOUR_APN" || String(MQTT_HOST) == "YOUR_BROKER_HOST") {
        Serial.println("Configure APN and MQTT_HOST in Config.h first.");
        return false;
    }
    String reply;
    if (!LTE_AT("AT+CPIN?", "\r\nOK\r\n", 3000, &reply) ||
        reply.indexOf("+CPIN: READY") < 0) return false;
    bool registered = false;
    for (int i = 0; i < 15; i++) {
        if (LTE_AT("AT+CEREG?", "\r\nOK\r\n", 3000, &reply)) {
            int mode, status;
            int pos = reply.indexOf("+CEREG:");
            if (pos >= 0 && sscanf(reply.c_str()+pos, "+CEREG: %d,%d", &mode, &status) == 2 &&
                (status == 1 || status == 5)) { registered = true; break; }
        }
        delay(2000);
    }
    if (!registered) return false;
    String apn = String("AT+QICSGP=1,1,\"") + APN + "\",\"\",\"\",0";
    if (!LTE_AT(apn, "\r\nOK\r\n", 3000)) return false;
    
    if (!LTE_AT("AT+QIACT?", "\r\nOK\r\n", 3000, &reply)) return false;
    if (reply.indexOf("+QIACT: 1,1,") < 0 &&
        !LTE_AT("AT+QIACT=1", "\r\nOK\r\n", 150000)) return false;
    String open = String("AT+QMTOPEN=0,\"") + MQTT_HOST + "\",1883";
    if (!LTE_AT(open, "+QMTOPEN: 0,0\r\n", 75000)) return false;
    String conn = String("AT+QMTCONN=0,\"") + MQTT_CLIENT + "\"";
    connected = LTE_AT(conn, "+QMTCONN: 0,0,0\r\n", 30000);
    return connected;
}

bool LTE_Publish(const String &payload) {
    
    if (!connected) return false;
    String command = String("AT+QMTPUBEX=0,1,1,0,\"") + MQTT_TOPIC + "\"," + payload.length();
    if (!LTE_AT(command, ">", 5000)) { connected = false; return false; }
    modem.print(payload); // Exact byte length; no extra newline.
    bool ok = waitFor("+QMTPUBEX: 0,1,0\r\n", 20000);
    if (!ok) connected = false;
    return ok;
}
