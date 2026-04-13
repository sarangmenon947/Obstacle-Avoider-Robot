# Obstacle Avoider Robot

An Arduino-based autonomous robot that detects obstacles using an **ultrasonic sensor mounted on a servo motor** and navigates around them in real time. The servo sweeps left and right to scan the environment and choose the clearest path.

---

## How It Works

An HC-SR04 ultrasonic sensor is mounted on a servo motor at the front of the robot. In each loop cycle the robot measures the distance straight ahead. If an obstacle is detected within 50 cm, the robot stops, sweeps the servo right then left to measure distances on both sides, and steers toward whichever direction has more space. If both sides are blocked, it reverses.

---

## Movement Logic

| Front  | Right  | Left   | Action                          |
|--------|--------|--------|---------------------------------|
| Clear  | —      | —      | Move Forward                  |
| Blocked| Clear  | —      | Stop → Turn Right → Forward |
| Blocked| Blocked| Clear  | Stop → Turn Left → Forward  |
| Blocked| Blocked| Blocked| Stop → Reverse → Stop       |

> **Clear** = distance > 50 cm &nbsp;|&nbsp; **Blocked** = distance ≤ 50 cm

---

## Pin Configuration

| Pin | Role                              |
|-----|-----------------------------------|
| 11  | Ultrasonic sensor — Trig (OUTPUT) |
| 12  | Ultrasonic sensor — Echo (INPUT)  |
| 13  | Servo motor signal                |
| 9   | Left motor — forward (IN1)        |
| 8   | Left motor — reverse (IN2)        |
| 5   | Right motor — forward (IN3)       |
| 4   | Right motor — reverse (IN4)       |

---

## Servo Scan Positions

| Servo Angle | Direction Scanned |
|-------------|-------------------|
| 0°          | Right             |
| 90°         | Forward (center)  |
| 180°        | Left              |

---

## Distance Formula

The `ping()` function uses the standard HC-SR04 formula:

```
distance (cm) = duration (µs) × 0.0344 / 2
```

- `0.0344` cm/µs = speed of sound at room temperature
- Divided by `2` because the pulse travels **to** the object and **back**

---

## Components Required

| Component                   | Quantity |
|-----------------------------|----------|
| Arduino Uno (or compatible) | 1        |
| HC-SR04 Ultrasonic Sensor   | 1        |
| Servo Motor (SG90 or MG90S) | 1        |
| DC Gear Motor               | 2        |
| Motor Driver (L298N/L293D)  | 1        |
| Robot Chassis               | 1        |
| Wheels                      | 2        |
| Caster Wheel                | 1        |
| Li-ion / 9V Battery         | 1        |
| Jumper Wires                | As needed|

---

## Circuit Overview

```
  Arduino
  ┌─────────────────┐
  │ D11 ──── HC-SR04 Trig
  │ D12 ──── HC-SR04 Echo
  │ D13 ──── Servo Signal
  │ D9  ──── Motor Driver IN1 (Left Motor +)
  │ D8  ──── Motor Driver IN2 (Left Motor -)
  │ D5  ──── Motor Driver IN3 (Right Motor +)
  │ D4  ──── Motor Driver IN4 (Right Motor -)
  │ 5V  ──── HC-SR04 VCC, Servo VCC
  │ GND ──── Common Ground
  └─────────────────┘
```

> Power the servo and motors from an **external battery** if possible — drawing them from the Arduino 5V pin can cause resets under load.

---

## Project Structure

```
obstacle-avoider-robot/
├── obstacle_avoider.ino 
└── README.md
```

---

## How to Upload

1. Open `obstacle_avoider.ino` in the [Arduino IDE](https://www.arduino.cc/en/software).
2. Go to **Sketch → Include Library → Manage Libraries** and confirm `Servo` is available (it is built-in).
3. Select your board: **Tools → Board → Arduino Uno**.
4. Select the correct port: **Tools → Port → COMx** (Windows) or `/dev/ttyUSBx` (Linux/macOS).
5. Click **Upload** (→).
6. Open **Serial Monitor** (9600 baud) to watch distance readings and movement logs.

---

## Serial Monitor Output

The sketch prints movement events and can be extended with `displayDistance()`:

```
Front Move
Front Move
Back Move
Right Distance: 80Front Distance: 20Left Distance: 15
```

> Note: `displayDistance()` is defined but not called in `loop()`. Add `displayDistance();` inside the `else` block to enable live distance logging.
