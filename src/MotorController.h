#pragma once

#include "config.h"

class MotorController {
public:
    void begin();
    void forward();
    void backward();
    void turnLeft();
    void turnRight();
    void stop();
    bool isMoving() const;
    bool isMovingForward() const;

private:
    bool moving = false;
    bool movingForward = false;
};