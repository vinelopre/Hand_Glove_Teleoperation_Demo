# Flex-Glove Teleoperated Prosthetic Hand

Firmware for a low-cost, tendon-driven anthropomorphic hand that mirrors the wearer's finger motion. Flex sensors on a glove measure finger bend. A microcontroller sends those readings over a 2.4 GHz nRF24L01+ radio link, and a second microcontroller in the forearm drives five servos that pull the tendons of each finger.

I built this for the **Anthropomorphic Robot Arm (ARA)** project in the Bergen Community College STEM Summer Research Program (May–July 2024). The project's aim was an affordable, 3D-printed prosthetic arm. **My role was the control system.** I led the electronics and controls sub-team, which handled wiring, soldering, component bring-up and testing. I wrote all of the firmware in this repository and the project's engineering documentation, including the power budget and test process. The mechanical team designed the 3D-printed arm and hand.

The firmware drove the project's 2024 working prototype: an upright, 3D-printed, tendon-driven hand that was demonstrated to the STEM program. A photo of it is on the [program's ARA page](https://sites.google.com/bergen.edu/bergenstem/research/ara).

<img src="docs/control_glove.jpg" alt="Control glove with five flex sensors and an Arduino Uno" width="420">

*The control glove during assembly, July 22, 2024: five flex sensors stitched along the fingers, each wired with its divider resistor, and the transmitter's Arduino Uno R3 on the back of the hand.*

<!-- TODO: add a short video of the glove driving the prototype -->

**Engineering docs:** [power budget](docs/power_budget.md) · [component test process](docs/test_process.md)

---

## System

```mermaid
flowchart LR
    subgraph Glove["Glove (Arduino Uno)"]
        F["5 flex sensors<br/>voltage dividers, A0–A4"] --> ADC["10-bit ADC"]
        ADC --> CAL["calibration window<br/>+ clamp to servo range"]
    end
    CAL -->|"nRF24L01+<br/>Enhanced ShockBurst, auto-ack"| RX
    subgraph Hand["Hand / forearm (Arduino Uno)"]
        RX["nRF24L01+ receiver"] --> FIL["per-finger<br/>moving-average filter"]
        FIL --> PCA["PCA9685 16-channel<br/>PWM driver (I2C)"]
        PCA --> S["5 × MG996R servos<br/>50 Hz, 500–2500 µs"]
    end
    S --> T["tendons → finger flexion"]
```

| Part | Role |
| :--- | :--- |
| 2 × Arduino Uno R3 | glove transmitter and hand receiver |
| 2 × nRF24L01+ | wireless link (SPI; CE = D7, CSN = D8) |
| 5 × flex sensors | finger-bend sensing, each in a voltage divider (≥10 kΩ fixed resistor) |
| Adafruit PCA9685 16-channel servo driver | offloads PWM generation from the Uno (I2C) |
| 5 × MG996R servos | one per finger, pulling the tendons |
| MPU6050 IMU | bench-tested for wrist orientation (not yet integrated) |

### How a finger command travels

1. **Sense.** Each flex sensor's resistance rises as the finger bends. In a voltage divider that becomes a voltage the Uno reads as 0–1023.
2. **Calibrate.** A real bend only covers part of that range, so the transmitter maps the reading to a servo pulse width (500–2500 µs). It then stretches a narrower calibration window (900–1300 µs, set on the bench) across the full servo travel and clamps the result.
3. **Send.** Each finger's value goes out as its own 2-byte packet over Enhanced ShockBurst with hardware auto-acknowledge. The transmitter times every send with `micros()`.
4. **Smooth.** The receiver keeps a running sum per finger and applies an N-sample moving average (N = 10 here) to remove sensor jitter. Larger N moves more smoothly but adds lag. The code comments discuss this tradeoff.
5. **Actuate.** The PCA9685 outputs the filtered pulse width to that finger's servo.

---

## How the system was built up

Each stage is its own PlatformIO environment, so every step can be rebuilt and re-run on its own.

| Stage | Folder | Environment(s) | What it established |
| :-- | :-- | :-- | :-- |
| 1 | `src/01_sensor_bringup` | `analog_read`, `analog_angle_read`, `analog_servo_control` | ADC noise check, mapping the reading to an angle, one sensor driving one servo |
| 2 | `src/02_imu` | `imu_read` | MPU6050 accelerometer/gyro readout |
| 3 | `src/03_potcontrol` | `potcontrol` | multi-servo control with potentiometers, plus calibration sweeps with tolerance checks ([details](src/03_potcontrol/README.md)) |
| 4 | `src/04_flex_wired` | `flex_wired` | flex sensors driving servos over wires |
| 5 | `src/05_radio_bringup` | `radio_demo_interactive`, `radio_demo_tx`, `radio_demo_rx` | nRF24L01+ link bring-up: role selection, payload sizing, transmit/receive switching |
| 6 | `src/06_flex_wireless_3servo` | `glove_tx_3servo`, `hand_rx_3servo` | **first glove-to-hand wireless control:** three fingers, servos driven straight from the Uno |
| 7 | `src/07_servo_driver` | `servo_driver_demo`, `servo_driver_flex` | moving to the PCA9685 driver, with MG996R pulse-width calibration |
| 8 | `src/08_flex_wireless_5finger` | `glove_tx_5finger`, `hand_rx_5finger` | **final system:** five fingers, wireless, through the servo driver |

On-hardware unit tests (Unity framework) for servos, analog input and timing are in `test/`.

---

## Build and run

Requires [PlatformIO](https://platformio.org/) (CLI or the VS Code extension).

```bash
pio run -e hand_rx_5finger -t upload --upload-port <hand board port>
pio run -e glove_tx_5finger -t upload --upload-port <glove board port>
pio device monitor -b 115200 -p <port>   # per-packet log on either board
pio test -e hw_tests                     # with an Uno and servos attached
```

Every environment builds cleanly with the current library versions in `platformio.ini`.

---

## Known issues

These are the problems I'd fix first. They're listed openly because they're the interesting part.

- **Packets aren't labeled by finger.** Each packet carries one value and no finger ID, and the receiver assigns values by loop position. The receiver moves on to the next finger even when no packet was waiting, so whenever the two boards fall out of step, values land on the wrong finger. My 2024 notes (concept #6 in the stage 6 code) spotted the symptom. **Fix:** send all five values in one packet, for example a `struct` of five `uint16_t`. That's 10 bytes, well under the nRF24L01+'s 32-byte payload limit.
- **The fifth sensor may conflict with I2C on the glove board.** Both five-finger programs start the PCA9685/I2C driver, including the glove transmitter, which has no driver attached. On an Uno, I2C uses A4 and A5, and A4 is also the fifth flex-sensor input on the glove. Starting I2C on the transmitter can enable pull-ups on that pin and skew the fifth finger's reading. **Fix:** only start the servo driver on the receiver, or move the sensor.
- **Units in the log.** The transmit-time log says "milliseconds", but the value comes from `micros()`.
- **Open-loop control.** There's no joint-angle feedback. A servo angle doesn't map cleanly to a finger angle because the tendons stretch and go slack, so the hand can't detect or correct tracking error.
- **One calibration for every finger.** The calibration window is hard-coded and shared by all fingers. Each sensor really needs its own min/max.

## What I'd do next

1. **Single-packet protocol** with a sequence number. Measure packet loss and end-to-end latency, from finger motion to servo response.
2. **Per-finger calibration routine.** The wearer makes a fist and then opens their hand to set each sensor's min and max.
3. **Pick the filter length by measurement:** sweep N against measured lag, or replace the moving average with a one-pole low-pass filter.
4. **Close the loop** with joint encoders, or hall sensors at the finger joints. This allows proper finger-angle control and handles tendon slack.
5. **Simulation model of the hand** (e.g., MuJoCo) using the same tendon layout. Glove recordings could then drive the model, and control strategies could be tested before they reach hardware.

---

## Provenance

This code was developed between May and July 2024. The **original team repository**, created under my account with my commits from May–June 2024, is [vinelopre/BCC-Anthropomorphic-Robotic-Arm](https://github.com/vinelopre/BCC-Anthropomorphic-Robotic-Arm). That repo stops in mid-June. Stages 4–8 were developed after that in my local working tree and were not pushed at the time. This repository was assembled from that working tree in December 2026, without changes to the 2024 source.

| Stage | Original files last modified |
| :-- | :-- |
| 1 Sensor bring-up | Jul 22–24, 2024 |
| 2 IMU | Jul 22, 2024 |
| 3 Potentiometer control | Jun 17 – Jul 22, 2024 (earlier versions are in the original repo) |
| 4 Wired flex control | Jul 23, 2024 |
| 5 Radio bring-up | Jul 21–25, 2024 |
| 6 Wireless, 3 servos | Jul 24–25, 2024 |
| 7 Servo driver | Jul 24, 2024 |
| 8 Wireless, 5 fingers | Jul 25, 2024 |
| Hardware tests | Jun 2024 (three of the four are in the original repo) |

## Credits

- Firmware and engineering documentation: Vincent Elopre, May–July 2024. This repository is a curated copy of my working tree and project documents from that summer.
- Electronics and controls sub-team: Vincent Elopre (lead), with teammates who also worked on the circuitry and early radio testing.
- Mechanical design of the 2024 prototype: the 2024 ARA mechanical team, Bergen Community College STEM Summer Research Program. (The program's earlier arm, DaeDalus, was built by previous teams as a modification of [InMoov](https://inmoov.fr), the open-source robot by Gaël Langevin.)
- The radio setup in stage 5 follows the pattern of the RF24 library's *GettingStarted* example. Servo-driver usage follows the Adafruit PCA9685 library examples.

All rights reserved, except for code that was already published under the MIT License in the original repository (earlier versions of stage 3 and most of the hardware tests).
