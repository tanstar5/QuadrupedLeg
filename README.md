# Quadruped Robot Leg

A modular and extensible quadruped robot leg developed for research, simulation, and real-world deployment. The leg features three degrees of freedom (3-DoF) and is specifically designed for servo motor compatibility, with support for modular gear ratio selection. The mechanical architecture is based on a parallelogram leg mechanism, enabling improved kinematic consistency and efficient load distribution.

<img src="docs/QuadrupedLeg.png" alt="Quadruped Robot Leg" width="500">

---

## 📌 Overview
Brief description of the robot leg:
- Purpose (research, hobby, education, locomotion experiments, etc.)
- Number of DOF per leg
- Actuation type (servo, BLDC, geared motor, etc.)
- Target robot size / weight class

---

## 🦿 Leg Specifications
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
