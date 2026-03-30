# This project features an advanced autonomous **Line Follower** robot powered by an **ESP32** microcontroller. It utilizes a **PID control algorithm** for smooth navigation and includes a built-in **Web Server** for real-time parameter tuning via WiFi.

## Features
* **Precision PID Control**: Implements $K_P$, $K_I$, and $K_D$ constants to calculate motor correction based on line position.
* **Web Dashboard**: A dedicated HTML/JS interface to start/stop the robot and update PID or speed values on the fly.
* **Smooth Acceleration**: Features a progressive speed ramp-up to prevent wheel slippage.
* **Edge Case Logic**: Specialized handling for tight turns when the line position reaches extreme values.
* **Automatic Calibration**: A sensor calibration routine to adapt to different floor reflectivity and lighting.

## Project Structure
* `main.ino`: The core logic managing the PID loop, error calculation, and state machine.
* `DRI0040_Motor.h`: Low-level driver for the H-bridge, managing PWM signals and direction inversion.
* `MotorShield.h`: An abstraction layer to control both motors as a single "Shield" object.
* `WebServerControl.h`: Configures the WiFi Access Point and handles HTTP requests for the control
