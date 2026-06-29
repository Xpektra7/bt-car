#include "Ultrasonic.h"
#include "config.h"
#include <Arduino.h>

void Ultrasonic::begin() {
    pinMode(PIN_TRIG, OUTPUT);
    pinMode(PIN_ECHO, INPUT);
}

int Ultrasonic::getDistance() {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);

    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);

    long duration = pulseIn(PIN_ECHO, HIGH, 30000);

    if (duration == 0) return 999;

    int distanceCm = duration * 0.034 / 2;
    return distanceCm;
}