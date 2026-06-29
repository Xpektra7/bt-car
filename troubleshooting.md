# Troubleshooting Guide

## Bluetooth Issues

### Cannot connect to "ESP32_Voice_Car"

| Cause | Fix |
|-------|-----|
| Not paired yet | Go to phone Bluetooth settings, tap "ESP32_Voice_Car" to pair |
| Phone cached old pairing | Forget/Unpair device in Bluetooth settings, then re-scan |
| ESP32 not powered | Check blue LED: if off, ESP32 isn't running |
| Wrong app type | This car uses **Classic Bluetooth (SPP)**, not BLE. Use Serial Bluetooth Terminal or SriTu Hobby app |

### Disconnects when motors run

**Cause:** Power brownout. Motors draw current → voltage drops → ESP32 resets.

**Fix:** Use **two separate power sources:**
- USB power bank → ESP32 (stable power for logic + sensor)
- 7.4V battery pack → L298N VIN (power for motors)
- **Must share ground**: Connect a wire between ESP32 GND and L298N GND

### Phone shows "ESP32_Voice_Car" but can't connect

1. Forget device in phone Bluetooth settings
2. Power cycle the ESP32
3. Re-pair from phone settings (not from app)
4. Open app and select the device

---

## Ultrasonic Sensor Issues

### Distance always reads 999

The sensor isn't responding. Common causes:

| Cause | Fix |
|-------|-----|
| No common ground | Connect GND wire between ESP32 and L298N |
| Wrong VCC | Power HC-SR04 from **ESP32 5V pin**, not L298N 5V |
| Wrong pins | Check: Trig→GPIO 32, Echo→GPIO 33 |
| Loose wires | Re-seat all jumper wires on sensor and ESP32 |

**Quick test:** Open Serial Monitor (`pio device monitor --baud 115200`). You should see:
```
Dist: 10cm BLOCKED    ← working, obstacle detected
Dist: 50cm CLEAR      ← working, path clear
Dist: 999cm CLEAR     ← NOT working, check wiring
```

### Distance reads 0 or very low

- Sensor too close to an object (less than 2 cm)
- Echo wire shorted to GND

---

## Motor Issues

### Motors don't turn

| Cause | Fix |
|-------|-----|
| ENA/ENB not jumpered | Connect ENA and ENB pins to 5V on L298N |
| No power to L298N | Check battery voltage at L298N 12V/GND |
| Wrong IN pins | Check IN1-IN4 connections match config.h |
| Motors burned out | Test motors directly on battery (briefly) |

### Car moves wrong direction

- **forward** goes backward → Swap IN1/IN2 in `include/config.h` or swap wires on L298N
- **left** turns right → Swap IN3/IN4 similarly
- One wheel spins opposite → Swap the two wires of that motor

### Car turns too much or too little

Edit the turn duration in `src/main.cpp`:
```cpp
delay(500); // Change this number (milliseconds)
```
- 300ms = short tap turn
- 500ms = medium turn (default)
- 800ms = long turn

---

## LED Issues

### Blue LED stays off even when connected

The built-in LED on some ESP32 boards is active HIGH instead of LOW.

Fix in `src/main.cpp`:
```cpp
// Change this line:
digitalWrite(PIN_BT_LED, bt.isConnected() ? HIGH : LOW);
// To (swap HIGH/LOW):
digitalWrite(PIN_BT_LED, bt.isConnected() ? LOW : HIGH);
// Or vice versa
```

### Blue LED stays on all the time

Same fix — swap HIGH/LOW.

---

## Build/Upload Issues

### "BluetoothSerial.h" not found

```bash
# Run this to fetch dependencies:
pio run
```
The library is listed in `platformio.ini` under `lib_deps`.

### Upload fails (timeout)

| Cause | Fix |
|-------|-----|
| Wrong port | Hold ESP32 BOOT button during upload |
| Wrong board selected | Check `board = esp32doit-devkit-v1` in `platformio.ini` |
| USB cable (power only) | Use a data-capable USB cable |

---

## Sensor not reading, output shows 999

### Check common ground 
The ground terminals of your power supplies must be connected together. 

**Single power supply (USB only):**
```
USB Power Bank
  ├── 5V → ESP32 5V pin
  └── GND → ESP32 GND
              └── L298N GND
                   └── HC-SR04 GND
```

**Two power supplies (recommended):**
```
Power Bank                 Battery Pack (7.4V)
  ├── 5V → ESP32            ├── + → L298N 12V
  └── GND ──┬── ESP32 GND   └── - → L298N GND
             └──── L298N GND (SAME NODE)
```

---

## No fix worked?

1. Open an issue at https://github.com/xpektra/bt-car/issues
2. Include your Serial Monitor output
3. Describe your wiring and power setup
