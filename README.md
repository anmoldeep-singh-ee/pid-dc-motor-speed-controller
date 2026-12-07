# Closed-Loop PID DC Motor Speed Controller

A microcontroller-based closed-loop speed controller that measures motor RPM using an IR speed sensor and regulates PWM drive output through a PID control loop to maintain target speed under load changes.

## Hardware & Pinout (Arduino Uno / Nano)

| Component | Pin | Connects To | Notes |
| :--- | :--- | :--- | :--- |
| IR Speed Sensor | `OUT` | `Pin 2` (`INT0`) | Hardware interrupt for RPM pulses |
| IR Speed Sensor | `VCC`, `GND` | `5V`, Common `GND` | Check sensor voltage rating |
| Motor Driver (e.g., L298N) | `ENA` | `Pin 9` (`PWM`) | PID duty-cycle output (`0–255`) |
| Motor Driver | `IN1`, `IN2` | `Pin 7`, `Pin 8` | Direction control |
| Motor Driver | `+12V` / `VM`, `GND` | External DC / Buck `+`, Common `GND` | Shared ground with Arduino & sensor |
| DC Motor | Leads | `OUT1`, `OUT2` | Driven from external motor supply |

## Usage

1. **Flash Firmware:** Open `firmware/pid_motor_controller.ino` in the Arduino IDE and upload it to your board. You can change the target RPM anytime by sending a number (e.g., `1500`) over Serial at `115200` baud.
2. **Log & Plot Telemetry:** Install dependencies (`pip install pyserial matplotlib`) and run:
   ```bash
   python telemetry_plot.py --port COM3 --out-csv rpm_log.csv --out-img docs/step_response.png
