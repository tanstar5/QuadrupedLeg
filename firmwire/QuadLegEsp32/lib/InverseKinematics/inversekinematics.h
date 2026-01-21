#ifndef INVERSEKINEMATICS_H
#define INVERSEKINEMATICS_H

#include <math.h>

constexpr float A_SEGMENT = 71.30f;  // Base to first joint
constexpr float B_SEGMENT = 100.0f;  // Femur segment
constexpr float C_SEGMENT = 97.98f;  // Tibia segment
constexpr float IK_EPS = 1e-6f;

constexpr float DEG2RAD = 0.01745329252f;  // π / 180
constexpr float RAD2DEG = 57.295779513f;   // 180 / π

void calculateInverseKinematics(float targetX, float targetH, float targetD, float& angle_omega, float& angle_phi, float& angle_theta);

class InverseKinematics {
private:
    float A_SEGMENT;
    float B_SEGMENT;
    float C_SEGMENT;
public:
    InverseKinematics(float a = 71.30f,float b = 100.0f, float c = 97.98f) : A_SEGMENT(a), B_SEGMENT(b), C_SEGMENT(c) {}
    float* calculateInverseKinematics(float targetX, float targetH, float targetD);
    void calculateInverseKinematicsInplace(float targetX, float targetH, float targetD, float& angle_omega, float& angle_phi, float& angle_theta);
}  ; 
#endif