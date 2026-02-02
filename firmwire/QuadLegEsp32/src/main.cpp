#include <Arduino.h>
#include "HardWareConfig.h"
#include "display.h"
#include <inversekinematics.h>
#include <robotservo.h>
#include <Leg.h>

// create hardware objects here:
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_PWMServoDriver pwml = Adafruit_PWMServoDriver(PCA9685_ADDRL);
Adafruit_PWMServoDriver pwmr = Adafruit_PWMServoDriver(PCA9685_ADDRR);

// create Hardware wrapper objects here:
DisplayLocomotion displayloco = DisplayLocomotion(&display);
Leg leg_left_front = Leg(&pwml, FRONT_FEMUR_PIN, FRONT_TIBIA_PIN, FRONT_SHOULDER_PIN, 1, SERVO_MIN, SERVO_MAX);
Leg leg_right_front = Leg(&pwmr, FRONT_FEMUR_PIN, FRONT_TIBIA_PIN, FRONT_SHOULDER_PIN, -1, SERVO_MIN, SERVO_MAX);
Leg leg_left_back = Leg(&pwml, BACK_FEMUR_PIN, BACK_TIBIA_PIN, BACK_SHOULDER_PIN, 1, SERVO_MIN, SERVO_MAX);
Leg leg_right_back = Leg(&pwmr, BACK_FEMUR_PIN, BACK_TIBIA_PIN, BACK_SHOULDER_PIN, -1, SERVO_MIN, SERVO_MAX);

// create math objects here:
InverseKinematics ik;

// allocate memory for input buffers here:
float targetX = -57.29f;
float targetD = 71.30f;
float targetH = 100.0f;
char buffer[64];
uint8_t bufferIndex = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  // Initialize I2C

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);   // SDA, SCL

  // Initialize OLED
  //DisplayLocomotion displayloco = DisplayLocomotion(&display);
  displayloco.setupDisplay(OLED_ADDR);
  displayloco.writeNewMessage("Robo\nSet Up!");
  
  pwml.begin();
  pwml.setOscillatorFrequency(27000000);  // Default internal osc
  pwml.setPWMFreq(50);  // 50 Hz for servos
  pwmr.begin();
  pwmr.setOscillatorFrequency(27000000);  // Default internal osc
  pwmr.setPWMFreq(50);  // 50 Hz for servos
  delay(10);
  leg_left_front.setCenterPosition();
  leg_right_front.setCenterPosition();
  leg_left_back.setCenterPosition();
  leg_right_back.setCenterPosition();
  int timer = 10;
  while(timer>=0){
    displayloco.writeNewMessage("Center Position Set.\nLoop starting in:\n"+String(timer)+"...");
    timer--;
    delay(1000);
  }
  
}

int counter = 180;
int sign = -1;

void loop() {
  // Write the targetX, targetD, targetH values to servos here:

  leg_left_front.setFeetPositionCycloidal(counter);
  leg_right_front.setFeetPositionCycloidal(counter + 180);
  leg_left_back.setFeetPositionCycloidal(counter + 180);
  leg_right_back.setFeetPositionCycloidal(counter);

  // leg_left_back.setFeetPositionStanding(counter);
  // leg_right_back.setFeetPositionStanding(counter);
  // leg_left_front.setFeetPositionStanding(counter);
  // leg_right_front.setFeetPositionStanding(counter);

  //leg_right_back.setLegFeetPosition(-40.0f, 130, targetD);

   
  float* angles = leg_right_front.getAngles();
  float* servo_angles = leg_right_front.getServoAngles();
  float shoulder_servo_angle_lf = servo_angles[0];
  float femur_servo_angle_lf = servo_angles[1];
  float tibia_servo_angle_lf = servo_angles[2];
  displayloco.writeNewMessage("Leg Angles:\n"+String()+
    "Om: "+String(angles[0],1)+"\n"+
    "Ph: "+String(angles[1],1)+"\n"+
    "Th: "+String(angles[2],1)+"\n"+
    "Servo Angles:\n"+
    "Sh: "+String(shoulder_servo_angle_lf)+"\n"+
    "Fe: "+String(femur_servo_angle_lf)+"\n"+
    "Ti: "+String(tibia_servo_angle_lf)
  );
  delay(10); 
  counter++;

}

