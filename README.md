# BT Car - Bluetooth Controlled Robot Car

ESP32-based Bluetooth controlled car with ultrasonic obstacle detection.

## Physical build

![Bluetooth-controlled car chassis during assembly, showing the wheels, motor driver board, and wiring](docs/images/bt-car-assembly.jpg)

This photo documents the physical chassis assembly. It is not a test result for Bluetooth control or obstacle detection.

## Hardware Requirements

- ESP32 DevKit V1 (or compatible)
- L298N Motor Driver (or similar dual H-bridge)
- 2x DC Motors (TT gear motors recommended)
- HC-SR04 Ultrasonic Sensor
- 2x 18650 Li-ion batteries (7.4V for motors)
- USB power bank (for ESP32)
- Car chassis + wheels
- Jumper wires

## Pin Connections

### L298N Motor Driver → ESP32

| L298N Pin | ESP32 Pin | Purpose |
|-----------|-----------|---------|
| IN1 | GPIO 26 | Motor A direction |
| IN2 | GPIO 27 | Motor A direction |
| IN3 | GPIO 14 | Motor B direction |
| IN4 | GPIO 12 | Motor B direction |
| ENA | 5V (jumper) | Motor A enable |
| ENB | 5V (jumper) | Motor B enable |
| 12V | Battery + (7.4V) | Motor power |
| GND | Battery - | Ground |

### HC-SR04 Ultrasonic → ESP32

| HC-SR04 | ESP32 Pin | Purpose |
|---------|-----------|---------|
| VCC | 5V (ESP32) | Power |
| Trig | GPIO 32 | Trigger pulse |
| Echo | GPIO 33 | Echo signal |
| GND | GND (ESP32) | Ground |

### Built-in LED

| ESP32 Pin | Purpose |
|-----------|---------|
| GPIO 2 | Blue LED: ON when Bluetooth connected |

## Power Setup

**Use two separate power sources:**

1. **2 x 18650 (7.4V)** → L298N VIN for motors
2. **USB power bank** → ESP32 USB port for logic + sensor
3. **CRITICAL**: Connect GND between ESP32 and L298N

[More details in troubleshooting](troubleshooting.md)

## Software Setup

### 1. Install PlatformIO
```bash
pip install platformio
```

### 2. Build & Upload
```bash
cd bt-car
pio run --target upload
```

### 3. Monitor Serial
```bash
pio device monitor --baud 115200
```

## Commands

| Button | Command | Action |
|--------|---------|--------|
| F | `forward` | Drive forward (blocked if obstacle < 15 cm) |
| B | `backward` | Drive backward |
| L | `left` | Turn left 0.5s then stop |
| R | `right` | Turn right 0.5s then stop |
| S | `stop` | Stop all motors |

Use apps like **Serial Bluetooth Terminal** or **SriTu Hobby** to send commands.

## Safety Features

- **Obstacle Detection**: Stops forward when object < 15 cm ahead
- **Command Timeout**: Auto-stops after 2s with no command
- **Escape Override**: `backward`, `left`, `right` always work

## Project Structure

```
bt-car/
├── src/                     # Source files
│   ├── main.cpp
│   ├── MotorController.cpp
│   ├── Ultrasonic.cpp
│   └── BluetoothHandler.cpp
├── include/                 # Header files
│   ├── config.h
│   ├── MotorController.h
│   ├── Ultrasonic.h
│   └── BluetoothHandler.h
├── platformio.ini
├── README.md
├── troubleshooting.md
└── BT_Car_Documentation.pdf
```

## License

MIT
