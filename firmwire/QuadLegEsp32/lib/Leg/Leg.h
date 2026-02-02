#ifndef LEG_H
#define LEG_H
#include <Adafruit_PWMServoDriver.h>
#include <robotservo.h>
#include <inversekinematics.h>

class Leg{
private:
  Adafruit_PWMServoDriver* pwm;
  int pin_femur;
  int pin_tibia;
  int pin_shoulder;
  int orientation; // 1 for left leg, -1 for right leg
  int servo_min;
  int servo_max;


private:  
  float angle_omega;
  float angle_phi;
  float angle_theta; 
  int shoulder_servo_angle;
  int femur_servo_angle;    
  int tibia_servo_angle;



public:
  Leg(Adafruit_PWMServoDriver* pwm_driver, 
    int femur_pin, int tibia_pin, int shoulder_pin, int orientation = 1,int servo_min = 120, int servo_max = 500    
    ); 
  void setLegFeetPosition(float x, float h, float d);
  float* getAngles();
  float* getServoAngles();
  void setCenterPosition();
  
  void setXtremeForwardPosition();
  void setXtremeBackwardPosition();

  void setXtremeMaxDisplacement();
  void setXtremeMinDisplacement();

  void setXtremeHighPosition();
  void setXtremeLowPosition();

  void setFeetPositionStanding(float phase);
  void setFeetPositionCycloidal(float phase);


};

class FeetTrajectory{
  private: 
  float center_position_x;
  float center_position_h;
  float center_position_d;
  float step_length;
  float step_height;

  public:
    FeetTrajectory(float center_position_x = -45.0f, float center_position_h = 100.0f, float center_position_d = 71.30f, float step_length = 40.0f, float step_height = 20.0f) : center_position_x(center_position_x), center_position_h(center_position_h), center_position_d(center_position_d), step_length(step_length), step_height(step_height) {} 
    float calculatetargetXStanding(int step_phase);
    float calculatetargetHStanding(int step_phase);
    float calculatetargetDStanding(int step_phase);

    float calculatetargetXCycloidalv1(int step_phase);
    float calculatetargetHCycloidalv1(int step_phase); 
    
    float calculatetargetXCycloidalv2(int step_phase);
    float calculatetargetHCycloidalv2(int step_phase);
    float calculatetargetDCycloidalv2(int step_phase);
  
};

#endif