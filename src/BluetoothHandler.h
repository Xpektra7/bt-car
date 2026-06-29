#pragma once

#include "config.h"
#include <BluetoothSerial.h>

class BluetoothHandler {
public:
    void begin();
    bool available();
    String readCommand();
    bool isConnected();

private:
    BluetoothSerial bt;
    String command;
};