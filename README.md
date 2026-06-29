# BT Car - Voice Controlled Robot Car

ESP32-based Bluetooth voice-controlled car with ultrasonic obstacle avoidance.

## Hardware Requirements

- ESP32 DevKit V1 (or compatible)
- L298N Motor Driver (or similar dual H-bridge)
- 2x DC Motors (TT gear motors recommended)
- HC-SR04 Ultrasonic Sensor
- 2x 18650 Li-ion batteries (7.4V) or 6x AA batteries
- Chassis + wheels
- Jumper wires

## Pin Connections

### Motor Driver (L298N) → ESP32

| L298N Pin | ESP32 Pin | Function |
|-----------|-----------|----------|
| IN1 | GPIO 26 | Motor A Direction 1 |
| IN2 | GPIO 27 | Motor A Direction 2 |
| IN3 | GPIO 14 | Motor B Direction 1 |
| IN4 | GPIO 12 | Motor B Direction 2 |
| ENA | 5V (or PWM) | Motor A Enable (connect to 5V for full speed) |
| ENB | 5V (or PWM) | Motor B Enable (connect to 5V for full speed) |
| 12V/VIN | Battery + | Motor power (7-12V) |
| GND | Battery - / ESP32 GND | Common ground |
| 5V OUT | ESP32 5V | Power ESP32 (if regulator present) |

### Ultrasonic Sensor (HC-SR04) → ESP32

| HC-SR04 Pin | ESP32 Pin |
|-------------|-----------|
| VCC | 5V |
| Trig | GPIO 5 |
| Echo | GPIO 18 |
| GND | GND |

### Power Supply

```
Battery Pack (7.4V) → L298N VIN + GND
                    → L298N 5V OUT → ESP32 5V pin (or USB for programming)
                    → Common GND everywhere
```

## Wiring Diagram

```
         ESP32 DevKit V1
    ┌─────────────────────┐
    │  GPIO 26 ──→ IN1    │
    │  GPIO 27 ──→ IN2    │     L298N Motor Driver
    │  GPIO 14 ──→ IN3    │    ┌─────────────────┐
    │  GPIO 12 ──→ IN4    │    │ IN1  IN2  IN3  IN4 │
    │  GPIO 5  ──→ Trig   │    │ ENA      ENB     │───→ Motor A
    │  GPIO 18 ──← Echo   │    │ 12V  GND  5V     │───→ Motor B
    │  5V ────────────────┼────┤                 │
    │  GND ───────────────┼────┘                 │
    └─────────────────────┘
              │
              ▼
    ┌─────────────────┐
    │  HC-SR04        │
    │  VCC → 5V       │
    │  GND → GND      │
    └─────────────────┘
```

## Software Setup

### 1. Install PlatformIO
```bash
# VS Code extension recommended, or CLI:
pip install platformio
```

### 2. Build & Upload
```bash
cd bt-car
pio run --target upload
```

### 3. Monitor Serial (optional)
```bash
pio device monitor --baud 115200
```

## Usage

1. Power on the car
2. Pair phone/PC with Bluetooth device: **"ESP32_Voice_Car"**
3. Use a Bluetooth terminal app (Serial Bluetooth Terminal, BlueTerm, etc.)
4. Send commands (newline terminated):
   - `forward` - Move forward (blocked if obstacle < 15cm)
   - `backward` - Move backward
   - `left` - Turn left 300ms then stop
   - `right` - Turn right 300ms then stop
   - `stop` - Stop immediately

## Safety Features

- **Obstacle Avoidance**: Ultrasonic sensor blocks `forward` when object < 15cm ahead
- **Command Timeout**: Auto-stops after 2 seconds of no commands
- **Escape Commands**: `backward`, `left`, `right` always work (even with obstacle ahead)

## Project Structure

```
src/
├── main.cpp              # Main loop, state machine
├── config.h              # Pin definitions, constants
├── MotorController.h/.cpp # Motor control (digital on/off)
├── Ultrasonic.h/.cpp     # HC-SR04 distance reading
└── BluetoothHandler.h/.cpp # BT command parsing
```

## Troubleshooting

| Issue | Solution |
|-------|----------|
| "BluetoothSerial.h not found" | Run `pio run` to fetch dependencies |
| Motors don't turn | Check ENA/ENB jumpered to 5V on L298N |
| Car moves backward on `forward` | Swap IN1/IN2 or IN3/IN4 on one motor |
| Ultrasonic reads 999 | Check wiring, ensure common GND |
| BT won't pair | Reset ESP32, ensure no other device connected |

## License

MIT