# Modular 3DoF Robot leg

A modular and extensible quadruped robot leg developed for research, simulation, and real-world deployment. The leg features three degrees of freedom (3-DoF) and is specifically designed for servo motor compatibility, with support for modular gear ratio selection. The mechanical architecture is based on a parallelogram leg mechanism, enabling improved kinematic consistency and efficient load distribution.

<img src="docs/legmechanism.gif" alt="Quadruped Robot Leg" width="600">

---

## Assembly Guide

Below is the schematic of the leg parts:

<table>
  <tr>
    <td width="54.2%">
      <img src="docs/Leg_Assembly.gif" width="100%">
    </td>
    <td width="54.2%">
      <img src="docs/shoulder_assembly_exploded.gif" width="100%"><br>
      <img src="docs/femur_assembly_exploded.gif" width="100%"><br>
      <img src="docs/tibia_exploded.gif" width="100%">
    </td>
  </tr>
</table>

## Overview
Brief description of the robot leg:
- Purpose (research, hobby, education, locomotion experiments, etc.)
- 3 DOF per leg
- Actuation type: Servo motors (base motor dimensions: 40 × 20 mm², height: 39–41 mm)

The current realization of a single quadruped leg following cycloidal feet trajectory is shown below:

<img src="docs/quadlegtrackingCompressed.gif" alt="Quadruped Robot Leg" width="600">

---

## Leg Specifications and Control software
The robot leg consists of three primary segments: the shoulder, femur, and tibia. The femur and tibia joints are actuated using a co-axial gear mechanism, where the gear diameters and number of teeth can be modified to tune the overall gear ratios. The currently shared STL files are designed with a gear ratio of 0.536 for both the femur and tibia joints, while the shoulder joint uses a gear ratio of 0.8.

The control system is based on an ESP32 microcontroller, with firmware developed using the Arduino framework. Miuzei servo motors rated at 20 kg·cm and 45 kg·cm torque are used in the current implementation. Servo control is achieved via I²C communication from the ESP32 using a PCA9685 servo driver. Additionally, a 1.3-inch OLED display is integrated into the system to visualize the real-time joint angles of the leg.

Below are the drawings:

<img src="docs/LegEngineeringDrawing.png" alt="Quadruped Robot Leg" width="600">

### Servo Mid-Position Configuration

When configuring the servo mid-positions, the leg must be set to a specific reference configuration. In the current implementation, the servo mid-position is defined as **135°**, corresponding to the midpoint of the servo’s operating range (**0–270°**).

If the leg is not mechanically aligned to this reference configuration during setup, the corresponding mid-position values must be updated in the relevant header files **before compiling and flashing the firmware**.


<img src="docs/MiddleConfiguration.png" alt="Quadruped Robot Leg" width="600">

---

## Repository Layout
- The repository contains mainly the source code to control the leg. The software is developed using PlatformIO in VSCode.

**Files**
```text
QuadrupedLeg/
 ├── docs/
 ├── firmwire/
        ├── QuadLegEsp32 
 ├── README.md           
 └── LICENSE

```

## Authors

- Developed by Tanumoy Saha

## Licence

MIT License

## Project Status

Part of the project of a quadruped is shared. A complete design of the robot will be shared upon completion

