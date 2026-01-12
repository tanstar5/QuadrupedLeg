#include "Leg.h"
#include<robotservo.h>

Leg::Leg(Adafruit_PWMServoDriver* pwm,
     int pin_femur,
     int pin_tibia,
     int pin_shoulder,
     int orientation,
     int servo_min,
     int servo_max
    ) :
     pwm(pwm),
     pin_femur(pin_femur), 
     pin_tibia(pin_tibia), 
     pin_shoulder(pin_shoulder),
     orientation(orientation),
     servo_min(servo_min),
     servo_max(servo_max) {}

void Leg::setLegFeetPosition(float x, float h, float d) {
    float angle_omega, angle_phi, angle_theta;
    InverseKinematics ik = InverseKinematics(A_SEGMENT, B_SEGMENT, C_SEGMENT);
    float* angles = ik.calculateInverseKinematics(x, h, d);
    float shoulder_servo_angle = calculate_shoulder_servo_drive(angles[0]*RAD2DEG, (float)orientation);
    float femur_servo_angle = calculate_femur_servo_drive(angles[2]*RAD2DEG, (float)orientation);
    float tibia_servo_angle = calculate_tibia_servo_drive(angles[2]*RAD2DEG, angles[1]*RAD2DEG, (float)orientation);
    this->angle_omega = angles[0]*RAD2DEG;
    this->angle_phi = angles[1]*RAD2DEG;  
    this->angle_theta = angles[2]*RAD2DEG;
    //float* servo_angles = calculateServoAngles(angles[0], angles[1], angles[2], (float)orientation);
    pwm->setPWM(pin_shoulder, 0, map(constrain(shoulder_servo_angle,0.0f, 270.0f), 0, 270, servo_min, servo_max));
    pwm->setPWM(pin_femur, 0, map(constrain(femur_servo_angle, 0.0f, 270.0f), 0, 270, servo_min, servo_max));
    pwm->setPWM(pin_tibia, 0, map(constrain(tibia_servo_angle, 0.0f, 270.0f), 0, 270, servo_min, servo_max));
    this->shoulder_servo_angle = shoulder_servo_angle;
    this->femur_servo_angle = femur_servo_angle;    
    this->tibia_servo_angle = tibia_servo_angle;
}

float* Leg::getAngles() {
    static float angles[3];
    angles[0] = this->angle_omega;
    angles[1] = this->angle_phi;
    angles[2] = this->angle_theta;
    return angles;
}

float* Leg::getServoAngles() {
    static float servo_angles[3];
    servo_angles[0] = this->shoulder_servo_angle;
    servo_angles[1] = this->femur_servo_angle;
    servo_angles[2] = this->tibia_servo_angle;
    return servo_angles;
}

void Leg::setCenterPosition() {
    this->setLegFeetPosition(-C_SEGMENT, B_SEGMENT, A_SEGMENT);
}
void Leg::setXtremeForwardPosition() {
    this->setLegFeetPosition(-70.0f, B_SEGMENT, A_SEGMENT);
}
void Leg::setXtremeBackwardPosition() {
    this->setLegFeetPosition(-20.0f, B_SEGMENT, A_SEGMENT);
}

void Leg::setXtremeMaxDisplacement() {
    this->setLegFeetPosition(-45, B_SEGMENT, A_SEGMENT+20.0f);
}

void Leg::setXtremeMinDisplacement() {
    this->setLegFeetPosition(-45, B_SEGMENT, A_SEGMENT-20.0f);
}

void Leg::setXtremeHighPosition() {
    this->setLegFeetPosition(-45, B_SEGMENT+20.0f, A_SEGMENT);
}

void Leg::setXtremeLowPosition() {
    this->setLegFeetPosition(-45, B_SEGMENT-20.0f, A_SEGMENT);
}

void Leg::setFeetPositionCycloidal(float phase) {
    FeetTrajectory ft = FeetTrajectory(10.0, B_SEGMENT+70.0f, A_SEGMENT, 80.0f, 40.0f);
    float targetX = ft.calculatetargetXCycloidalv2(phase);
    float targetH = ft.calculatetargetHCycloidalv2(phase);
    this->setLegFeetPosition(targetX, targetH, A_SEGMENT);
}

void Leg::setFeetPositionStanding(float phase) {
    FeetTrajectory ft = FeetTrajectory(10.0, B_SEGMENT+60.0f, A_SEGMENT, 80.0f, 50.0f);
    float targetX = ft.calculatetargetXStanding(phase);
    float targetH = ft.calculatetargetHStanding(phase);
    float targetD = ft.calculatetargetDStanding(phase);
    this->setLegFeetPosition(targetX, targetH, targetD);
}

float FeetTrajectory::calculatetargetXCycloidalv1(int step_phase) {
    step_phase = step_phase % 360; // Ensure phase is within [0, 360]
    float t = (float)step_phase / 360.0f; // Normalize phase to [0, 1]
    return center_position_x - step_length * (t - (1.0f / (2.0f * M_PI)) * sin(2.0f * M_PI * t));
}

float FeetTrajectory::calculatetargetHCycloidalv1(int step_phase) {
    step_phase = step_phase % 360; // Ensure phase is within [0, 360]
    float t = (float)step_phase / 360.0f; // Normalize phase to [0, 1]
    return center_position_h - step_height * (1.0f - cos(2*M_PI * t)) / 2.0f;
}

float FeetTrajectory::calculatetargetXCycloidalv2(int step_phase) {
    step_phase = step_phase % 360; // Ensure phase is within [0, 360]
    float target_X_start = center_position_x + step_length / 2.0f;
    float target_X_end = center_position_x - step_length / 2.0f;
    float t = (float)step_phase / 360.0f; // Normalize phase to [0, 1]
    float sigma = t*2*M_PI;
    return target_X_start + (target_X_end - target_X_start) * (sigma - sin(sigma)) / (2.0f * M_PI);    
}

float FeetTrajectory::calculatetargetHCycloidalv2(int step_phase) {
    step_phase = step_phase % 360; // Ensure phase is within [0, 360]
    float target_H_start = center_position_h;
    float target_H_end = center_position_h;
    float t = (float)step_phase / 360.0f; // Normalize phase to [0, 1]
    float sigma = t*2*M_PI;
    return target_H_start - step_height * (1.0f - cos(sigma)) / 2.0f;  // considering y axis is inverted  
}

float FeetTrajectory::calculatetargetDCycloidalv2(int step_phase) {    
    return center_position_d;  // considering y axis is inverted  
}

float FeetTrajectory::calculatetargetXStanding(int step_phase) {
    return center_position_x;
}

float FeetTrajectory::calculatetargetHStanding(int step_phase) {
    step_phase = step_phase % 360; // Ensure phase is within [0, 360]
    float target_H_start = center_position_h;
    float target_H_end = center_position_h;
    float t = (float)step_phase / 360.0f; // Normalize phase to [0, 1]
    float sigma = t*2*M_PI;
    return target_H_start - step_height * (1.0f - cos(sigma)) / 2.0f;     
}

float FeetTrajectory::calculatetargetDStanding(int step_phase) {
    step_phase = step_phase % 360; // Ensure phase is within [0, 360]
    float t = (float)step_phase / 360.0f; // Normalize phase to [0, 1] 
    // if (t > 0.25f && t <= 0.5f) {
    //     return center_position_d + 40.0f * sin(2*M_PI * (t-0.25)) / 1.0f;
    // } else if (t > 0.5f && t <= 0.75f) {
    //     return center_position_d + 40.0f * sin(2*M_PI * (0.5-t+0.25)) / 1.0f; 
    // } else {
    //     return center_position_d ; 
    // }
    return center_position_d;    
}

