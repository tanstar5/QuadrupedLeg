#ifndef ROBOTSERVO_H
#define ROBOTSERVO_H

constexpr float FEMUR_0POS = 0.0f;//10.0f; // zeroth angle of the femur axis with vertical axis
constexpr float TIBIA_0POS = 90.0f;//105.4f; // zeroth angle of the tibia axis with vertical axis; femur axis is from the joint to the bottom of feet
constexpr float SHOULDER_0POS = 90.0f;//100.0f;

constexpr int FEMUR_SERVO_MIDDLE = 135; // since servo rotates from 0 to 270 degrees so middle is 135
constexpr int TIBIA_SERVO_MIDDLE = 135; // since servo rotates from 0 to 270 degrees so middle is 135
constexpr int SHOULDER_SERVO_MIDDLE = 135; // since servo rotates from 0 to 270 degrees so middle is 135

constexpr float FEMUR_SERVO_RATIO = 0.536f;   // Gear ratio: degrees per servo degree
constexpr float TIBIA_SERVO_RATIO = 0.536f;   // Gear ratio: degrees per servo degree
constexpr float SHOULDER_SERVO_RATIO = 0.889f; // Gear ratio: degrees per servo degree

float* calculateServoAngles(float angle_omega, float angle_phi, float angle_theta,float orientation);
float calculate_shoulder_servo_drive(float angle_omega,float orientation); // orientation: 1.0 for left, -1.0 for right
float calculate_femur_servo_drive(float angle_theta,float orientation); // orientation: 1.0 for left, -1.0 for 
float calculate_tibia_servo_drive(float angle_theta, float angle_phi,float orientation); // orientation: 1.0 for left, -1.0 for right
//float calculate_tibia_servo_drive(float angle_phi,float orientation);

#endif