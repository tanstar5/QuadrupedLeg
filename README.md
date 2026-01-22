# Quadruped Robot Leg

A modular and extensible quadruped robot leg developed for research, simulation, and real-world deployment. The leg features three degrees of freedom (3-DoF) and is specifically designed for servo motor compatibility, with support for modular gear ratio selection. The mechanical architecture is based on a parallelogram leg mechanism, enabling improved kinematic consistency and efficient load distribution.

<img src="docs/legmechanism.gif" alt="Quadruped Robot Leg" width="600">

---

## 📌 Overview
Brief description of the robot leg:
- Purpose (research, hobby, education, locomotion experiments, etc.)
- 3 DOF per leg
- Actuation type: Servo motors (base dimensions: 40 × 20 mm², height: 39–41 mm)
---

## 🦿 Leg Specifications
The Robot leg has three main parts Shoulder, Femur, Tibia. The Femur and Tibia are controlled by co-axial gears whose diameters/number of teeths can be adjusted to tune the gear paramters. The current shared stl files are designed with a gear ratio of 0.536 for tibia and femur and for shoulder it is 0.8

Below are the drawings:

<img src="docs/LegEngineeringDrawing.png" alt="Quadruped Robot Leg" width="600">

| Feature | Description |
|-------|------------|
| Degrees of Freedom | e.g. 3 (Hip, Thigh, Knee) |
| Actuators | e.g. MG996R / BLDC + gearbox |
| Link Lengths | e.g. Hip–Thigh: 80 mm |
| Material | Aluminum / PLA / Carbon fiber |
| Total Leg Weight | e.g. 350 g |
| Max Payload (per leg) | e.g. 2 kg |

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
