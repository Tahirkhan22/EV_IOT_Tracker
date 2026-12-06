#pragma once
#include <Arduino.h>
bool LTE_Init();
bool LTE_ConnectMQTT();
bool LTE_Publish(const String &payload);

bool LTE_AT(const String &command, const char *expected,
            unsigned long timeout, String *response = nullptr);
