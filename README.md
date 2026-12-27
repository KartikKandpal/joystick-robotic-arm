# Joystick-Controlled Robotic Arm 🦾

A 3D printed robotic arm controlled by two joysticks to pick up and move small objects.

![Robotic arm](arm.jpg)

[▶ Watch the demo video](demo.mp4)

## Hardware
- Arduino Mega
- PCA9685 servo driver
- 2 × MG996R (continuous rotation)
- 2 × SG90 (arm and gripper)
- 2 joystick modules
- 3 LEDs, buzzer, reset button
- 3D printed parts

## 3D Printed Parts
The 3D model is not my design. It is
[4 DOF Robotic Arm (SG90, MG996R, Arduino)](PASTE_MODEL_LINK_HERE)
by **Shwarma0207**, licensed under
[CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/).

I printed the parts in PLA on a Bambu Lab A1 mini.

![3D parts](3d-parts.png)

Model files are in the [3d-models](3d-models) folder.

## Wiring
| Part | Connection |
|---|---|
| Joystick 1 X, Y | A0, A1 |
| Joystick 2 X, Y | A2, A3 |
| Green, Blue, Red LED | 7, 8, 10 |
| Buzzer | 11 |
| Reset button | 12 |
| PCA9685 SDA, SCL | 20, 21 |
| Servos | Channels 0–3 |

## How it works
- Joystick 1 controls the speed and direction of the two MG996R motors.
- Joystick 2 moves the arm and gripper servos.
- LEDs show the state: green (idle), blue (moving), red (gripper closed).
- The reset button stops the motors and returns the SG90 servos to 90°.

## Status
Built and demonstrated as a university submission. The latest code cleanup is not yet tested on hardware.

## Future upgrades
- Position feedback for the base and shoulder joints
- Record and replay movements
- Inverse kinematics
