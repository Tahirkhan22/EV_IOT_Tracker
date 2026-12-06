
#include <Arduino.h>
#include <math.h>

/**
#define POWER_PIN  18
#define GREEN_LED  19
#define RED_LED    21
#define BUZZER     22


#define X_PIN 34
#define Y_PIN 35
#define Z_PIN 32

#define BATTERY_PIN 33
#define SPEED_PIN   25

#define PARK_PIN 23


#define THEFT_THRESHOLD 0.35
#define CRASH_THRESHOLD 3.0


#define ADC_MAX 4095


float refX = 0;
float refY = 0;
float refZ = 1;

bool previousParked = false;


#define BUZZER_CHANNEL 0
#define BUZZER_FREQ 1000
#define BUZZER_RESOLUTION 8


float readAcceleration(int pin)
{
    int adc = analogRead(pin);

    return (adc / (float)ADC_MAX) * 8.0 - 4.0;
}


void buzzerOn()
{
    ledcWriteTone(BUZZER_CHANNEL, BUZZER_FREQ);
}

void buzzerOff()
{
    ledcWriteTone(BUZZER_CHANNEL, 0);
}


void updatePowerMode(bool mainPower)
{
    digitalWrite(GREEN_LED, mainPower);
    digitalWrite(RED_LED, !mainPower);

    if (mainPower)
    {
        buzzerOff();

        Serial.println("Main power available");
        Serial.println("Mode: NORMAL");
    }
    else
    {
        buzzerOn();

        Serial.println("ALERT: Main power lost!");
        Serial.println("Mode: BACKUP");
    }

    Serial.println();
}

void setup()
{
    Serial.begin(115200);

    pinMode(POWER_PIN, INPUT);

    pinMode(GREEN_LED, OUTPUT);
    pinMode(RED_LED, OUTPUT);
    pinMode(BUZZER, OUTPUT);

    pinMode(X_PIN, INPUT);
    pinMode(Y_PIN, INPUT);
    pinMode(Z_PIN, INPUT);

    pinMode(BATTERY_PIN, INPUT);
    pinMode(SPEED_PIN, INPUT);

    pinMode(PARK_PIN, INPUT_PULLUP);

    
    analogReadResolution(12);

    
    ledcAttach(BUZZER, BUZZER_FREQ, BUZZER_RESOLUTION);

    Serial.println("Smart Vehicle IoT Tracker - ESP32");
    Serial.println("--------------------------------");
}

void loop()
{
    
    bool mainPower = digitalRead(POWER_PIN);

    updatePowerMode(mainPower);

    
    int battery = map(
        analogRead(BATTERY_PIN),
        0, ADC_MAX, 0, 100
    );

    int speed = map(
        analogRead(SPEED_PIN),
        0, ADC_MAX, 0, 80
    );

    Serial.print("Battery: ");
    Serial.print(battery);
    Serial.println("%");

    Serial.print("Speed: ");
    Serial.print(speed);
    Serial.println(" km/h");

    Serial.println("Location: 23.54 N 34.56 E");
    Serial.println();

    
    float x = readAcceleration(X_PIN);
    float y = readAcceleration(Y_PIN);
    float z = readAcceleration(Z_PIN);

    
    bool parked = digitalRead(PARK_PIN) == LOW;

    
    if (parked && !previousParked)
    {
        refX = x;
        refY = y;
        refZ = z;

        Serial.println("Vehicle parked");
        Serial.println("Reference position saved");
    }

    previousParked = parked;

   
    float magnitude = sqrt(
        x * x + y * y + z * z
    );

   
    float dx = x - refX;
    float dy = y - refY;
    float dz = z - refZ;

    float movement = sqrt(
        dx * dx + dy * dy + dz * dz
    );

    
    Serial.print("X: ");
    Serial.print(x, 2);

    Serial.print("g | Y: ");
    Serial.print(y, 2);

    Serial.print("g | Z: ");
    Serial.print(z, 2);

    Serial.print("g | Total: ");
    Serial.print(magnitude, 2);

    Serial.print("g | Movement: ");
    Serial.print(movement, 2);

    Serial.println("g");

    Serial.print("Status: ");
    Serial.println(parked ? "PARKED" : "DRIVING");

    Serial.println();

   
    if (magnitude >= CRASH_THRESHOLD)
    {
        buzzerOn();

        Serial.println("ALERT: CRASH DETECTED!");
        Serial.println("Sending crash alert...");
    }

    
    else if (parked && movement > THEFT_THRESHOLD)
    {
        buzzerOn();

        Serial.println("ALERT: THEFT DETECTED!");
        Serial.println("Sending theft alert...");
    }

    else
    {
        if (mainPower)
        {
            buzzerOff();
        }

        Serial.println("Vehicle condition normal");
    }

    Serial.println("--------------------------------");

    delay(2000);
}

**/
