#include "MotorController.h"
#include "Ultrasonic.h"
#include "BluetoothHandler.h"
#include "config.h"

MotorController motors;
Ultrasonic ultrasonic;
BluetoothHandler bt;

unsigned long lastCommandTime = 0;
bool isMoving = false;

void handleCommand(String cmd, bool obstacleAhead);

void setup() {
    Serial.begin(115200);
    motors.begin();
    ultrasonic.begin();
    bt.begin();
    pinMode(PIN_BT_LED, OUTPUT);
    digitalWrite(PIN_BT_LED, HIGH);
    Serial.print("System ready. Bluetooth: ");
    Serial.println(BT_NAME);
}

void loop() {
    int distanceForward = ultrasonic.getDistance();
    bool obstacleAhead = (distanceForward > 0 && distanceForward <= OBSTACLE_CM);

    static unsigned long lastLog = 0;
    if (millis() - lastLog > 500) {
        Serial.print("Dist: ");
        Serial.print(distanceForward);
        Serial.print("cm ");
        Serial.println(obstacleAhead ? "BLOCKED" : "CLEAR");
        lastLog = millis();
    }

    if (bt.available()) {
        String cmd = bt.readCommand();
        lastCommandTime = millis();
        handleCommand(cmd, obstacleAhead);
    }

    if (lastCommandTime > 0 && millis() - lastCommandTime > CMD_TIMEOUT_MS) {
        motors.stop();
        isMoving = false;
        lastCommandTime = 0;
    }

    if (obstacleAhead && motors.isMovingForward()) {
        motors.stop();
        isMoving = false;
        Serial.printf("Obstacle at %dcm - stopped\n", distanceForward);
    }

    delay(LOOP_DELAY_MS);

    digitalWrite(PIN_BT_LED, bt.isConnected() ? HIGH : LOW);
}

void handleCommand(String cmd, bool obstacleAhead) {
    Serial.println("Received command: " + cmd);

    if (cmd == "forward") {
        if (!obstacleAhead) {
            motors.forward();
            isMoving = true;
        } else {
            Serial.println("Blocked: obstacle ahead");
        }
    }
    else if (cmd == "backward") {
        motors.backward();
        isMoving = true;
    }
    else if (cmd == "left") {
        motors.turnLeft();
        delay(500); // to make it turn a liitle longer, 300 is too small
        motors.stop();
        isMoving = false;
    }
    else if (cmd == "right") {
        motors.turnRight();
        delay(500); // to make it turn a liitle longer, 300 is too small
        motors.stop();
        isMoving = false;
    }
    else if (cmd == "stop") {
        motors.stop();
        isMoving = false;
    }
    else {
        Serial.println("Unknown command: " + cmd);
    }
}
