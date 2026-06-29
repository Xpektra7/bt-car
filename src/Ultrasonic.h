#pragma once

#include "config.h"

class Ultrasonic {
public:
    void begin();
    int getDistance();
};