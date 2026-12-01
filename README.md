# Jarvis289 — ENGR 289

This repository contains the Jarvis289 working implementation. The four original
source/test files were empty; unmodified copies are preserved in `original/`.

## Integration status

The mission logic is tested in simulation; the assembled robot is not yet validated.
Wheel encoders are planned and were sent for soldering, but encoder reading,
wheel-speed feedback, and encoder-based turn completion are not implemented yet.
The current code still requires capture/release confirmation events. The planned
no-additional-egg-sensor approach needs a future change to use calibrated sequences
and explicitly assumed success. Completed motions do not prove egg capture.
Unknown hardware drivers remain disabled.


## What runs now

- Default `nodemcu-32s` firmware: GPIO34 IR diagnostic at 115200 baud. No actuator outputs.
- `simulation` firmware: serial-driven mission simulation. No sensor or actuator pin access.
- Portable mission decision logic and nonblocking, configurable arm sequencer.
- One egg by default; configurable target of 1–3 distinct completed zones.
- Separate capture and release confirmation: finishing servo motion does not prove success.
- No HC-SR04 trigger/echo code runs. Install ECHO voltage protection and confirm wiring before adding its adapter.

## Build and test

Open this folder (the one containing platformio.ini) in VS Code / PlatformIO.

```sh
pio run -e nodemcu-32s
pio run -e simulation
sh tests/run.sh
```

Upload only an explicitly selected environment with PlatformIO when ready.
No upload was performed during development.

## Files and responsibilities

| File | Responsibility |
|---|---|
| include/Config.h | Freshness/timeout policy, egg target, calibrated stop distance, four-entry IR steering table |
| include/Sensors.h, src/Sensors.cpp | Timestamped samples; confirmed GPIO34 reader; all unknown sensing invalid |
| include/Drive.h, src/Drive.cpp | Steering decisions and disabled motor backend |
| include/Arm.h, src/Arm.cpp | Hardware-independent arm sequence executor through ArmOutput |
| include/Robot.h, src/Robot.cpp | Mission states, completion tracking, fault handling |
| src/main.cpp | IR diagnostic or serial simulation entry point |
| tests/test_controller.cpp | Portable mission and arm assertions |

## Mission state sequence

Idle → Outbound → Approach → Pickup → VerifyCapture → TurnHome →
ReacquireHome → Return → Release → VerifyRelease → Complete.
For targets greater than one: VerifyRelease → TurnOut → ReacquireOut → Outbound.
A zone is completed only after confirmed release at base. Return ignores pickup markers.

`start()` requires all readiness flags, a positive finite stop distance, a valid
1–3 egg target, nonzero timing limits, and at least one Forward IR pattern.
Readiness must describe real validated hardware when integrating a live mission.
Only the simulation entry point currently starts Robot; real firmware cannot start it.

Every tick returns a fresh command, stopped by default. Missing/stale line samples
stop translation; missing/stale/nonpositive/NaN/infinite range stops approach and
cannot initiate pickup. A phase timeout latches Fault. Emergency stop requests arm
cancellation and stops drive. Complete/Fault cannot be restarted without reconstructing
Robot or rebooting; completion is intentionally RAM-only, not persistent across reboot.

The default 250 ms freshness and 15 s phase timeout are software placeholders, not
course calibration. Long outbound/return routes will require a larger timeout.
There is no obstacle avoidance outside basket approach.

## Calibration and missing hardware

1. Confirm second IR wiring (GPIO35 is only a proposal), mounting left/right order,
   spacing, tape width, and which sensor patterns mean centered. Set rightIrPin only
   after confirmation. Raw threshold 2000 comes from the existing GPIO34 test.
2. Configure `Config::line[0..3]` for WW, WB, BW, BB. All default to Stop.
   Assign correction directions from a wheels-raised test; do not assume polarity.
3. Supply motor driver models, motor count/arrangement, pins, enable/PWM interface,
   directions, and calibrated speeds. Implement Drive::apply and ready().
4. Supply ultrasonic TRIG/ECHO pins, install ECHO divider/level shifter, and calibrate
   stop distance. Add a nonblocking sensor adapter publishing valid completed samples
   with timestamps. Timeouts must publish invalid, never a valid zero distance.
5. Identify color sensor and pins/library; calibrate actual colors to zone IDs 0–2.
   Marker input currently expects already-filtered semantic zone IDs.
6. Supply servo pins, power arrangements, safe mechanical angle limits, and tested
   pickup/release sequences. ArmStep values in tests are fake-output test fixtures only.
   Start() checks 0–180, but the hardware adapter must enforce narrower mechanical limits.
7. Choose base detection and a turn completion method. Turn is a requested maneuver,
   not an assumed duration or a claimed measured 180 degrees. Adapter must enforce
   safe turn speed and return a one-shot completion event for the current turn.
8. Choose capture/release verification (sensor or explicit operator confirmation).
   Confirmation booleans are one-tick events for the current Verify state, not latched
   observations. Simulation events never establish that a physical egg was captured.
9. Only add zone-specific height presets if color-to-height mapping is confirmed.
   Forward ultrasonic distance does not measure basket height.

## Integrating a live loop later

Read sensors and current action events; tick the active Arm sequencer; call Robot::tick;
apply its drive command every iteration, including Stop. On Pickup/Release request,
start the corresponding validated sequence once. On Cancel, cancel the arm. Treat a
failed action start or hardware readiness loss as emergencyStop on that same iteration
and apply the resulting stop/cancel commands. Never pass historical arm completion to
a new action. Driver readiness, sensor health, and actuator errors need live monitoring.

Line reacquisition currently stops and waits for a fresh centered pattern after the
turn. There is deliberately no blind rotation/search policy until the turn method and
course geometry are known. If not centered, timeout faults; it will not wander.

## Serial simulation walkthrough

Build/upload **simulation** only to run this on the ESP32 without hardware access.
The simulated stop distance (10 cm), centered WW pattern, near/far values, and readiness
flags exist only in simulation. Serial keys:

| Key | Event |
|---|---|
| s | Start |
| l | Fresh centered IR sample |
| z / x / c | Fresh marker for zone 0 / 1 / 2 |
| n / f / u | Fresh near range / far range / invalid range |
| a | Arm sequence completed (synthetic) |
| p | Capture confirmed (synthetic) |
| t | Turn completed (synthetic) |
| b | Fresh base detection |
| r | Release confirmed (synthetic) |
| ! | Emergency stop |

For a complete one-egg simulation send: `s z n a p t l b a r`, one event
at a time, less than 15 seconds per phase. Fresh samples expire after 250 ms.
State numbers follow the enum in Robot.h (Idle=0, Complete=12, Fault=13).
Reboot to reset. Native tests exercise three deliveries without serial timing.

## Validation

Native tests cover one/three deliveries, completion tracking, ignoring completed zones,
ignoring markers on return, separate capture/release confirmation, invalid/stale range,
stale line and marker samples, invalid zone IDs, startup gates, timeout, emergency stop,
clock wraparound, and arm timing/cancellation/input validation. These are logic tests;
no physical motor, servo, color, distance, egg handling, or course behavior is validated.

Verified on November 17, 2026: native tests passed with C++11 and
-Wall -Wextra -Werror; PlatformIO builds passed for nodemcu-32s and simulation
using locally installed Espressif32 7.1.0 / Arduino ESP32 2.0.17 packages.
AddressSanitizer could not initialize in this Mac execution environment, so sanitizer
coverage is not claimed. No firmware was uploaded or physically tested.
