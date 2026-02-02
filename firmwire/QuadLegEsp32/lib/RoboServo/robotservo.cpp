#include "robotservo.h"

float calculate_shoulder_servo_drive(float angle_omega,float orientation) {
    float travel_angle,servo_angle;
    travel_angle = -SHOULDER_0POS + angle_omega; // angle to drive to set to angle_omega
    servo_angle = travel_angle*(orientation/SHOULDER_SERVO_RATIO) + SHOULDER_SERVO_MIDDLE;      
    return servo_angle;
}

float calculate_femur_servo_drive(float angle_theta,float orientation) {
    float travel_angle,servo_angle;
    travel_angle = -FEMUR_0POS + angle_theta; // angle to drive to set to angle_theta
    servo_angle = -travel_angle*(orientation/FEMUR_SERVO_RATIO) + FEMUR_SERVO_MIDDLE;    
    return servo_angle;
}

float calculate_tibia_servo_drive(float angle_theta, float angle_phi,float orientation) {
    float target_angle, travel_angle,servo_angle;
    target_angle = angle_phi + angle_theta;
    travel_angle = -TIBIA_0POS + target_angle; // angle to drive to set to target_angle
    servo_angle = -travel_angle*(orientation/TIBIA_SERVO_RATIO) + TIBIA_SERVO_MIDDLE;    
    return servo_angle;
}