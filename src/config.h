#pragma once

#include <cstdint>
#include <cstddef>

// Current
constexpr uint8_t PIN_IN1 = 26;
constexpr uint8_t PIN_IN2 = 27;
constexpr uint8_t PIN_IN3 = 14;
constexpr uint8_t PIN_IN4 = 12;

// Swapped (forward ↔ backward)
// constexpr uint8_t PIN_IN1 = 27;  // swapped
// constexpr uint8_t PIN_IN2 = 26;  // swapped
// constexpr uint8_t PIN_IN3 = 12;  // swapped
// constexpr uint8_t PIN_IN4 = 14;  // swapped


constexpr uint8_t PIN_TRIG = 32;
constexpr uint8_t PIN_ECHO = 33;
constexpr uint8_t PIN_BT_LED = 2;

constexpr uint16_t OBSTACLE_CM = 15;
constexpr uint16_t LOOP_DELAY_MS = 50;
constexpr uint16_t CMD_TIMEOUT_MS = 2000;

constexpr char BT_NAME[] = "ESP32_Voice_Car";
constexpr size_t CMD_BUF_SIZE = 32;
