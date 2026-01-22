# Quadruped Robot Leg

A modular and extensible quadruped robot leg developed for research, simulation, and real-world deployment. The leg features three degrees of freedom (3-DoF) and is specifically designed for servo motor compatibility, with support for modular gear ratio selection. The mechanical architecture is based on a parallelogram leg mechanism, enabling improved kinematic consistency and efficient load distribution.

<img src="docs/legmechanism.gif" alt="Quadruped Robot Leg" width="600">

---

## 📌 Overview
Brief description of the robot leg:
- Purpose (research, hobby, education, locomotion experiments, etc.)
- 3 DOF per leg
- Actuation type: Servo motors (base dimensions: 40 × 20 mm², height: 39–41 mm)

The current realization of a single quadruped leg following cycloidal feet trajectory is shown below:

<img src="docs/quadlegtrackingCompressed.gif" alt="Quadruped Robot Leg" width="600">
---

## 🦿 Leg Specifications and Control software
The Robot leg has three main parts Shoulder, Femur, Tibia. The Femur and Tibia are controlled by co-axial gears whose diameters/number of teeths can be adjusted to tune the gear paramters. The current shared stl files are designed with a gear ratio of 0.536 for tibia and femur and for shoulder it is 0.8. The control hardware used is esp32 and arduino framework is used. Miuzei 20kgcm and 45kgcm servo were used for the current project. The servos were controlled using i2c communication from esp32 using pca9865 servo driver. 

Below are the drawings:

<img src="docs/LegEngineeringDrawing.png" alt="Quadruped Robot Leg" width="600">

While setting the servo mid-positions (for the current status of the robot the servo mid positions are 135 degree as the servo range is from 0-270) the following leg-configuration should be set, else the values need to be changed in the header files before compiling and burning the firmwire.

<img src="docs/MiddleConfiguration.png" alt="Quadruped Robot Leg" width="600">

---

## 📐 Mechanical Design
- CAD software used (Fusion 360, SolidWorks, FreeCAD)
- Joint layout
- Link dimensions
- Torque requirements

**Files**
```text
mechanical/
 ├── cad/
 ├── stl/
 └── drawings/
