#include "BluetoothHandler.h"
#include "config.h"

void BluetoothHandler::begin() {
    bt.begin(BT_NAME);
}

bool BluetoothHandler::available() {
    return bt.available();
}

String BluetoothHandler::readCommand() {
    command = bt.readString();
    command.trim();
    command.toLowerCase();
    return command;
}

bool BluetoothHandler::isConnected() {
    return bt.connected();
}