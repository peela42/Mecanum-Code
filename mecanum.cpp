//Mecanum_Wheel_Flysky.cpp

/* peela! ROS2 Robot enc

*/

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MotorShield.h>
#include "utility/Adafruit_MS_PWMServoDriver.h"
#include <IBusBM.h>  // I-BUS library for FlySky
#include "TimerOne.h"

//function declarations:
void ISR_count1();
void ISR_count2();
void ISR_count3();
void ISR_count4();
void ISR_timerone();
void setMotorSpeed(Adafruit_DCMotor *motor, int speed);

// Create the motor shield object
Adafruit_MotorShield AFMS = Adafruit_MotorShield();

// Connect motors to M1, M2, M3, and M4
Adafruit_DCMotor *motorFrontLeft = AFMS.getMotor(1); //1
Adafruit_DCMotor *motorFrontRight = AFMS.getMotor(3);//3
Adafruit_DCMotor *motorRearLeft = AFMS.getMotor(2);//2
Adafruit_DCMotor *motorRearRight = AFMS.getMotor(4);//4

// I-BUS object
IBusBM ibus;

// Channel Values 
int rcCH1 = 0; // Left - Right
int rcCH2 = 0; // Forward - Reverse
int rcCH3 = 0; // Acceleration
int rcCH4 = 0;
bool rcCH5 = 0; // 
bool rcCH6 = 0; // 
int rcCH7 = 0;
int rcCH8 = 0;
bool rcCH9 = 0; // 
bool rcCH10 = 0;

// Variables for Flysky receiver inputs
int throttle, yaw, roll, pitch;

// PWM signal range   Balance motors with this??? -SCP no
int minPWM = 1000;
int maxPWM = 2000;

// LED Connection
#define carLED 13
#define headLED 35

// Constants for Interrupt Pins
// Values for Arduino Mega2560: 2,3,18,19,20,21

const byte MOTOR1 = 2;  // Motor 1 Interrupt Pin - INT 0
const byte MOTOR2 = 3;  // Motor 2 Interrupt Pin - INT 1
//const byte MOTOR3 = 20;  // Motor 3 Interrupt Pin - INT 3
//const byte MOTOR4 = 21;  // Motor 4 Interrupt Pin - INT 2

// Integers for pulse counters
unsigned int counter1 = 0;
unsigned int counter2 = 0;
unsigned int counter3 = 0;
unsigned int counter4 = 0;


// Float for number of slots in encoder disk
float diskslots = 20;  // Change to match value of encoder disk

// Interrupt Service Routines

// Motor 1 pulse count ISR
void ISR_count1()  
{
  counter1++;  // increment Motor 1 counter value
} 

// Motor 2 pulse count ISR
void ISR_count2()  
{
  counter2++;  // increment Motor 2 counter value
} 

// Motor 3 pulse count ISR
void ISR_count3()  
{
  counter3++;  // increment Motor 3 counter value
} 

// Motor 4 pulse count ISR
void ISR_count4()  
{
  counter4++;  // increment Motor 4 counter value
} 

// TimerOne ISR
void ISR_timerone()
{
  Timer1.detachInterrupt();  // Stop the timer
  Serial.print("Motor Speed 1: "); 
  float rotation1 = (counter1 / diskslots) * 60.00;  // calculate RPM for Motor 1
  Serial.print(rotation1);  
  Serial.print(" RPM - "); 
  counter1 = 0;  //  reset counter to zero
  Serial.print("Motor Speed 2: "); 
  float rotation2 = (counter2 / diskslots) * 60.00;  // calculate RPM for Motor 2
  Serial.print(rotation2);  
  Serial.println(" RPM"); 
  counter2 = 0;  //  reset counter to zero
  Serial.print("Motor Speed 3: "); 
  float rotation3 = (counter3 / diskslots) * 60.00;  // calculate RPM for Motor 1
  Serial.print(rotation3);  
  Serial.print(" RPM - "); 
  counter3 = 0;  //  reset counter to zero
  Serial.print("Motor Speed 4: "); 
  float rotation4 = (counter4 / diskslots) * 60.00;  // calculate RPM for Motor 2
  Serial.print(rotation4);  
  Serial.println(" RPM"); 
  counter4 = 0;  //  reset counter to zero
  Timer1.attachInterrupt( ISR_timerone );  // Enable the timer
}


void setup() 
{
  Serial.begin(9600);

   Serial.print("*****peela!***** robot 7/15/2025");

  
  // Start motor shield
  AFMS.begin();

  // Set motors to 255 (max speed initially)  ?
  motorFrontLeft->setSpeed(255);
  motorFrontRight->setSpeed(255);
  motorRearLeft->setSpeed(255);
  motorRearRight->setSpeed(255);

  // Initialize I-BUS on Serial1 (RX1 pin 19)
  ibus.begin(Serial);
  //  ibus.begin(Serial1);
   // Set LED pin as output
  pinMode(carLED, OUTPUT);
  pinMode(headLED, OUTPUT);

   Timer1.initialize(1000000); // set timer for 1sec
  attachInterrupt(digitalPinToInterrupt (MOTOR1), ISR_count1, RISING);  // Increase counter 1 when speed sensor pin goes High
  attachInterrupt(digitalPinToInterrupt (MOTOR2), ISR_count2, RISING);  // Increase counter 2 when speed sensor pin goes High
 // attachInterrupt(digitalPinToInterrupt (MOTOR3), ISR_count3, RISING);  // Increase counter 3 when speed sensor pin goes High
 // attachInterrupt(digitalPinToInterrupt (MOTOR4), ISR_count4, RISING);  // Increase counter 4 when speed sensor pin goes High

  Timer1.attachInterrupt( ISR_timerone ); // Enable the timer
}

void loop() 
{
  // Read I-BUS channels
  if (ibus.readChannel(0) > 0) 
  {  // Check if valid data is available
    throttle = ibus.readChannel(2);  // Throttle is usually channel 2
    yaw = ibus.readChannel(3);       // Yaw is usually channel 3
    pitch = ibus.readChannel(1);     // Pitch is usually channel 1
    roll = ibus.readChannel(0);      // Roll is usually channel 0


    //Serial.print(ibus.readChannel(0));


    
    // Map PWM values from receiver to motor speed range (-255 to 255)
    int mappedThrottle = map(throttle, minPWM, maxPWM, -255, 255);
    int mappedYaw = map(yaw, minPWM, maxPWM, -255, 255);
    int mappedPitch = map(pitch, minPWM, maxPWM, -255, 255);
    int mappedRoll = map(roll, minPWM, maxPWM, -255, 255);
    
    mappedThrottle = (mappedPitch + mappedThrottle);


    // Mecanum wheel logic for strafing, turning, and moving forward/backward
    // Forward/backward is controlled by the pitch: ch2, ch3
    // Strafing (sideways movement) is controlled by roll: ch1
    // Rotation (yaw) is controlled by the yaw input: ch4
    int frontLeftSpeed = mappedThrottle + mappedPitch + mappedRoll;
    int frontRightSpeed = mappedThrottle + mappedPitch - mappedRoll;
    int rearLeftSpeed = mappedThrottle + mappedPitch + mappedRoll;
    int rearRightSpeed = mappedThrottle + mappedPitch - mappedRoll;

    // Constrain the speeds to be within the motor's speed range
    frontLeftSpeed = constrain(frontLeftSpeed, -255, 255);
    frontRightSpeed = constrain(frontRightSpeed, -255, 255);
    rearLeftSpeed = constrain(rearLeftSpeed, -255, 255);
    rearRightSpeed = constrain(rearRightSpeed, -255, 255);

    // Set motor speeds and directions
    setMotorSpeed(motorFrontLeft, frontLeftSpeed);
    setMotorSpeed(motorFrontRight, frontRightSpeed);
    setMotorSpeed(motorRearLeft, rearLeftSpeed);
    setMotorSpeed(motorRearRight, rearRightSpeed);
  }
  

  // ch6
 /* if (rcCH6) 
  {
    digitalWrite(carLED, HIGH);
  }
  delay(10); // Add a slight delay to stabilize the control loop
*/

}
// Helper function to set motor direction and speed
void setMotorSpeed(Adafruit_DCMotor *motor, int speed) {
  if (speed > 0) {
    motor->setSpeed(speed);
    motor->run(FORWARD);
  } else if (speed < 0) {  // scp 0 to -5 ?
    motor->setSpeed(-speed);
    motor->run(BACKWARD);
  } else {
    motor->run(RELEASE);
  }
}

