//Arduino_Mecanum_RC_Car.ino

/* peela! ROS2 Robot
*/
#include <Arduino.h>
#include <Wire.h>
#include <IBusBM.h>
#include <Adafruit_MotorShield.h>   
#include "utility/Adafruit_MS_PWMServoDriver.h"

//function declarations:
void MoveForward();
void MoveBackward();
void MoveLeft();
void MoveRight();
void Stop();
void MoveTopRight();
void MoveTopLeft();
void MoveBackRight();
void MoveBackLeft();
void LeftTurn();
void RightTurn();

// Create the motor shield object
Adafruit_MotorShield AFMS = Adafruit_MotorShield();

//create motor objects
// Connect motors to M1, M2, M3, and M4
Adafruit_DCMotor *motorFrontLeft = AFMS.getMotor(1); //1
Adafruit_DCMotor *motorFrontRight = AFMS.getMotor(3);//3
Adafruit_DCMotor *motorRearLeft = AFMS.getMotor(2);//2
Adafruit_DCMotor *motorRearRight = AFMS.getMotor(4);//4

IBusBM ibus;     //create ibus object:

//variables to store channel value:
int rcCH1 = 0;
int rcCH2 = 0;
int rcCH3 = 0;
int rcCH4 = 0;
int rcCH5 = 0;
bool rcCH6 = 0; 
int rcCH7 = 0;
int rcCH8 = 0;
bool rcCH9 = 0; 
bool rcCH10 = 0;

int motorSpeed = 0; //variable to store motor speed:

void setup() {

 Serial.begin(115200);
 Serial.print("*****peela!***** mecanum sex on wheels 7/15/2025");

  // Start motor shield
  AFMS.begin();

  // Set motors to 255 (max speed initially)  ?
  motorFrontLeft->setSpeed(255);
  motorFrontRight->setSpeed(255);
  motorRearLeft->setSpeed(255);
  motorRearRight->setSpeed(255);

  // Initialize I-BUS on Serial1 (RX1 pin 19)
  ibus.begin(Serial1);
}

void loop() {
  //get the latest value from all channels and map them to one byte:
 rcCH1 = map(ibus.readChannel(0), 1000, 2000, 0, 255);
 rcCH2 = map(ibus.readChannel(1), 1000, 2000, 0, 255);
 rcCH3 = map(ibus.readChannel(2), 1000, 2000, 0, 255);
 rcCH4 = map(ibus.readChannel(3), 1000, 2000, 0, 255);
 rcCH5 = map(ibus.readChannel(4), 1000, 2000, 0, 255);
 rcCH6 = ibus.readChannel(5), 
 
 motorSpeed = rcCH5;   //store the rcCH5(Channel 5) data in motorSpeed variable:


  if(rcCH1 > 150) {          //Check whether the channel1 value is greater than 150-> If the condition is true then execute the below code:                         
   MoveRight();  
  }
  else if (rcCH1 < 100) {  //Check whether the channel1 value is less than 100-> If the condition is true then execute the below Code:
   MoveLeft(); 
  }
  else if (rcCH2 > 150) {  //Check whether the channel2 value is greater than 150-> If the condition is true then execute the below Code:
   MoveForward();  
  }
  else if (rcCH2 < 100) {  //Check whether the channel1 value is less than 100-> If the condition is true then execute the below Code:
   MoveBackward();
  }
  else{                    //If the above conditions are false then execute the below Code:
   Stop();
  }

  if(rcCH6 == 1) {           //Check whether the channel6 value is 1-> If the condition is true then execute the below code:
   //Corner Drive Mode:
   if ((rcCH3 > 150)&&(rcCH4 > 100)){
     MoveTopRight();
    }else if ((rcCH3 > 150)&&(rcCH4 < 100)){
     MoveTopLeft();
    }else if ((rcCH3 < 100)&&(rcCH4 > 150)){
     MoveBackRight();
    }else if ((rcCH3 < 100)&&(rcCH4 < 100)) {
     MoveBackLeft();
    }
  }else{                    //If the above condition is false then execute the below Code:
     //Spin Mode:
    if ((rcCH3 > 150)&&(rcCH4 > 100)){
     LeftTurn(); 
    }else if ((rcCH3 > 150)&&(rcCH4 < 100)){
     RightTurn();
    }
  }
}

void MoveForward() { //Move Forward:
motorFrontLeft->run(FORWARD);                      //DrivemotorFrontLeft clockwise:
motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
motorRearLeft->run(FORWARD);                      //DrivemotorRearLeft clockwise:
motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
motorFrontRight->run(FORWARD);                      //DrivemotorFrontRight clockwise:
motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
motorRearRight->run(FORWARD);                      //DrivemotorRearRight clockwise:
motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}

void Stop() { //Stop:
motorFrontLeft->run(RELEASE);                       //StopmotorFrontLeft:
motorFrontLeft->setSpeed(0);                        //DefinemotorFrontLeft speed:
motorRearLeft->run(RELEASE);                       //StopmotorRearLeft:
motorRearLeft->setSpeed(0);                        //DefinemotorRearLeft speed:
motorFrontRight->run(RELEASE);                       //StopmotorFrontRight:
motorFrontRight->setSpeed(0);                        //DefinemotorFrontRight speed:
motorRearRight->run(RELEASE);                       //StopmotorRearRight:
motorRearRight->setSpeed(0);                        //DefinemotorRearRight:
}
void MoveBackward () { //Move Backward:
motorFrontLeft->run(BACKWARD);                      //DrivemotorFrontLeft anti-clockwise:
motorFrontLeft->setSpeed(motorSpeed);               //DefinemotorFrontLeft speed:
motorRearLeft->run(BACKWARD);                      //DrivemotorRearLeft anti-clockwise:
motorRearLeft->setSpeed(motorSpeed);               //DefinemotorRearLeft speed:
motorFrontRight->run(BACKWARD);                      //DrivemotorFrontRight anti-clockwise:
motorFrontRight->setSpeed(motorSpeed);               //DefinemotorFrontRight speed:
motorRearRight->run(BACKWARD);                      //DrivemotorRearRight anti-clockwise:
motorRearRight->setSpeed(motorSpeed);               //DefinemotorRearRight speed:
}
void MoveRight() { //Move Right:
 motorFrontLeft->run(FORWARD);                      //DrivemotorFrontLeft clockwise:
 motorFrontLeft->setSpeed(motorSpeed);              //Define moto1 speed:
 motorRearLeft->run(BACKWARD);                     //DrivemotorRearLeft anti-clockwise
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(FORWARD);                      //DrivemotorFrontRight clockwise:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(BACKWARD);                     //DrivemotorRearRight anti-clockwise
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void MoveLeft() { //Move Left:
 motorFrontLeft->run(BACKWARD);                     //DrivemotorFrontLeft anti-clockwise:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
 motorRearLeft->run(FORWARD);                      //DrivemotorRearLeft clockwise:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(BACKWARD);                     //DrivemotorFrontRight anti-clockwise
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(FORWARD);                      //DrivemotorRearRight clockwise:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void MoveTopRight() { //Move Top Right:
 motorFrontLeft->run(FORWARD);                      //DrivemotorFrontLeft clockwise:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed"
 motorRearLeft->run(RELEASE);                      //StopmotorRearLeft:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(FORWARD);                      //DrivemotorFrontRight clockwise:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(RELEASE);                      //StopmotorRearRight:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void MoveTopLeft() { //MOve Top Left:
 motorFrontLeft->run(RELEASE);                      //StopmotorFrontLeft:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
 motorRearLeft->run(FORWARD);                      //DrivemotorRearLeft clockwise:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(RELEASE);                      //StopmotorFrontRight:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(FORWARD);                      //DrivemotorRearRight clockwise:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void MoveBackRight() { //Move Back Right:
 motorFrontLeft->run(RELEASE);                      //StopmotorFrontLeft:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
 motorRearLeft->run(BACKWARD);                     //DrivemotorRearLeft anti-clockwise:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(RELEASE);                      //StopmotorFrontRight:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(BACKWARD);                     //DrivemotorRearRight anti-clockwise:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void MoveBackLeft() { //Move Back Left: 
 motorFrontLeft->run(BACKWARD);                     //DrivemotorFrontLeft anti-clockwise:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
 motorRearLeft->run(RELEASE);                      //StopmotorRearLeft:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(BACKWARD);                     //DrivemotorFrontRight anti-clockwise:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(RELEASE);                      //StopmotorRearRight:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void RightTurn() { //Turn Right:
 motorFrontLeft->run(FORWARD);                      //DrivemotorFrontLeft clockwise:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
 motorRearLeft->run(FORWARD);                      //DrivemotorRearLeft clockwise:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(BACKWARD);                     //DrivemotorFrontRight anti-clockwise:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed :
 motorRearRight->run(BACKWARD);                     //DrivemotorRearRight anti-clockwise:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
void LeftTurn() { //Turn Left:
 motorFrontLeft->run(BACKWARD);                     //DrivemotorFrontLeft anti-clockwise:
 motorFrontLeft->setSpeed(motorSpeed);              //DefinemotorFrontLeft speed:
 motorRearLeft->run(BACKWARD);                     //DrivemotorRearLeft anti-clockwise:
 motorRearLeft->setSpeed(motorSpeed);              //DefinemotorRearLeft speed:
 motorFrontRight->run(FORWARD);                      //DrivemotorFrontRight clockwise:
 motorFrontRight->setSpeed(motorSpeed);              //DefinemotorFrontRight speed:
 motorRearRight->run(FORWARD);                      //DrivemotorRearRight clockwise:
 motorRearRight->setSpeed(motorSpeed);              //DefinemotorRearRight speed:
}
