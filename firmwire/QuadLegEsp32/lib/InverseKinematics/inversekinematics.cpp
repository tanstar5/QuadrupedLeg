#include "inversekinematics.h"

void calculateInverseKinematics(
    float targetX,
    float targetH,
    float targetD,
    float& angle_omega,
    float& angle_phi,
    float& angle_theta)
{
    float temp = targetD * targetD + targetH * targetH - A_SEGMENT * A_SEGMENT;
    if (temp < 0.0f) temp = 0.0f; 
    float D = sqrtf(temp);
    
    float G = sqrtf(D * D + targetX * targetX);
    if (G < IK_EPS) {
        angle_omega = angle_phi = angle_theta = 0.0f;
        return;
    }
    angle_omega =
        atan2f(targetD, targetH) +
        atan2f(D, A_SEGMENT);

    float c = (G * G - B_SEGMENT * B_SEGMENT - C_SEGMENT * C_SEGMENT) / (-2.0f * B_SEGMENT * C_SEGMENT);
    c = fminf(1.0f, fmaxf(-1.0f, c));
    angle_phi = acosf(c);
    float s = (C_SEGMENT * sinf(angle_phi)) / G;
    s = fminf(1.0f, fmaxf(-1.0f, s));   // clamp to [-1, 1]

    angle_theta =
        atan2f(targetX, D) +
        asinf(s);
}

float* InverseKinematics::calculateInverseKinematics(float targetX, float targetH, float targetD) {
    static float angles[3]; // angle_omega, angle_phi, angle_theta
    float temp = targetD * targetD + targetH * targetH - A_SEGMENT * A_SEGMENT;
    if (temp < 0.0f) temp = 0.0f; 
    float D = sqrtf(temp);
    
    float G = sqrtf(D * D + targetX * targetX);
    if (G < IK_EPS) {
        angles[0] = angles[1] = angles[2] = 0.0f;
        return angles;
    }
    angles[0] =
        atan2f(targetD, targetH) +
        atan2f(D, A_SEGMENT);

    float c = (G * G - B_SEGMENT * B_SEGMENT - C_SEGMENT * C_SEGMENT) / (-2.0f * B_SEGMENT * C_SEGMENT);
    c = fminf(1.0f, fmaxf(-1.0f, c));
    angles[1] = acosf(c);
    float s = (C_SEGMENT * sinf(angles[1])) / G;
    s = fminf(1.0f, fmaxf(-1.0f, s));

    angles[2] =
        atan2f(targetX, D) +
        asinf(s);
    
    return angles;
}

void InverseKinematics::calculateInverseKinematicsInplace(
    float targetX,
    float targetH,
    float targetD,
    float& angle_omega,
    float& angle_phi,
    float& angle_theta)
{
    float temp = targetD * targetD + targetH * targetH - A_SEGMENT * A_SEGMENT;
    if (temp < 0.0f) temp = 0.0f; 
    float D = sqrtf(temp);
    
    float G = sqrtf(D * D + targetX * targetX);
    if (G < IK_EPS) {
        angle_omega = angle_phi = angle_theta = 0.0f;
        return;
    }
    angle_omega =
        atan2f(targetD, targetH) +
        atan2f(D, A_SEGMENT);

    float c = (G * G - B_SEGMENT * B_SEGMENT - C_SEGMENT * C_SEGMENT) / (-2.0f * B_SEGMENT * C_SEGMENT);
    c = fminf(1.0f, fmaxf(-1.0f, c));
    angle_phi = acosf(c);
    float s = (C_SEGMENT * sinf(angle_phi)) / G;
    s = fminf(1.0f, fmaxf(-1.0f, s));

    angle_theta =
        atan2f(targetX, D) +
        asinf(s);
}