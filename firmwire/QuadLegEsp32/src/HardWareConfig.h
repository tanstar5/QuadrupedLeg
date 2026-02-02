#ifndef HARDWARE_CONFIG_H
#define HARDWARE_CONFIG_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Adafruit_PWMServoDriver.h>


// OLED display width & height Address
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

// PCA9685 I2C address and servo limits
#define PCA9685_ADDRL 0x40
#define PCA9685_ADDRR 0x41
#define SERVO_MIN  120   // ~0.5 ms
#define SERVO_MAX  500   // ~2.5 ms

// Set the ESP32 Pin configurations
#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 22

// Set the PCA9685 pins
#define FRONT_FEMUR_PIN 0
#define BACK_FEMUR_PIN 1
#define FRONT_TIBIA_PIN 4
#define BACK_TIBIA_PIN 5
#define FRONT_SHOULDER_PIN 8
#define BACK_SHOULDER_PIN 9

#endif