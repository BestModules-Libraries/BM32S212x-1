/*****************************************************************
File:        getProximityLevel.ino
Description: 
             1. Place an obstacle 10cm above the module and move it up or down
             2. Run the example and open the serial monitor to view the proximity level  
******************************************************************/
#include "BM32S212x-1.h"

//BM32S212x_1     myVcselProximity (2,19,18); //If you are using software IIC, uncomment this line of code
BM32S212x_1    myVcselProximity(2,&Wire); //Please uncomment out this line of code if you use Wire on BMduino
//BM32S212x_1    myVcselProximity(22,&Wire1); //Please uncomment out this line of code if you use Wire1 on BMduino
//BM32S212x_1    myVcselProximity(25,&Wire2); //Please uncomment out this line of code if you use Wire2 on BMduino

void setup() 
{
  Serial.begin(9600);
  myVcselProximity.begin();
  /*
  //-------------------SET PARAMETER AND LEARNING DISTANCE----------------------------
  myVcselProximity.setVCSELDrivingCurrent(0x0f);//set maximum current
  myVcselProximity.setProximityThreshold(80);//set Proximity  Threshold
  myVcselProximity.setLeavingThreshold(76);  //set Leaving  Threshold
  myVcselProximity.set_ABS_REFMode(ABSOLUTEVALUEMODE); //set work on reference  Mode
  myVcselProximity.setMaximumHoldTime(0);    //Maximum trigger output time
  myVcselProximity.setProximityScanCycle(6); //Proximity scanning period
  myVcselProximity.setCalibrationPeriod(3);  //Calibration period 
  myVcselProximity.setEnvironmentLearning(false); //enter Auto learning environment
  myVcselProximity.setOPAMagnification(1); //OPA Magnification
  delay(2000);//waiting for write eeprom.
  //------------------------------------------------------------------
  */

  Serial.print("ProximityDebounceTimes:");
  Serial.println(myVcselProximity.getProximityDebounceTimes());
  Serial.print("VCSELDrivingCurrent:");
  Serial.println(myVcselProximity.getVCSELDrivingCurrent());
  Serial.print("ProximityThreshold:");
  Serial.println(myVcselProximity.getProximityThreshold());
  Serial.print("LeavingThreshold:");
  Serial.println(myVcselProximity.getLeavingThreshold());
  Serial.print("MaximumHoldTime:");
  Serial.println(myVcselProximity.getMaximumHoldTime());   
  Serial.print("ProximityScanCycle:");
  Serial.println(myVcselProximity.getProximityScanCycle());  
  Serial.print("CalibrationPeriod:");
  Serial.println(myVcselProximity.getCalibrationPeriod());
  Serial.print("Mode:");
  Serial.println(myVcselProximity.get_ABS_REFMode());
  Serial.print("EnvironmentLearning:");
  Serial.println(myVcselProximity.getEnvironmentLearning());
  Serial.print("OPAMagnification:");
  Serial.println(myVcselProximity.getOPAMagnification());
  Serial.println();
  Serial.print("FWVer:");
  Serial.println(myVcselProximity.getFWVer());
  Serial.println();
  delay(2000);
}

void loop()
{
  // Serial.print("IRRef:");//Environmental reference value
  // Serial.println(myVcselProximity.readIRRef());
  // Serial.print("IRAbs:");//Detect absolute value
  // Serial.println(myVcselProximity.readIRAbs());
  // Serial.println();

  Serial.print("ProximityLevel:");
  Serial.println(myVcselProximity.getProximityLevel());

  if(myVcselProximity.getIRQ() == 0)
  {
    Serial.println("Warm!");
  }
  delay(500);
}