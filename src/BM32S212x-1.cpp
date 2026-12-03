/***********************************************************
File:           BM32S212x_1.cpp
Author:         BEST MODULES CORP.
Description:    BM32S212x_1.cpp is the library that controls the BM32S212x_1 VCSEL proximity sensing digital sensor
Version:        V1.0.1   -- 2024-11-25
***********************************************************/
#include "BM32S212x-1.h"
/**********************************************************
Description: Constructor
Parameters:  irqPin: IRQ Output pin connection with Arduino, the IRQ will be pulled down when an object approaches
             *theWire: Wire object if your board has more than one IIC interface      
                         parameter range:&wire、&wire1、&wire2
Return:      Node    
Others:      Only applicable to BMduino UNO
**********************************************************/
BM32S212x_1::BM32S212x_1(uint8_t irqPin, TwoWire *theWire)
{
    _SoftwareWire = NULL;
    _irqPin = irqPin;
    _HardwareWire = theWire;
}

/**********************************************************
Description: Constructor
Parameters:  irqPin: IRQ Output pin connection with Arduino, the IRQ will be pulled down when an object approaches
             sclPin: The arduino pin number to use for SCL
             sdaPin: The arduino pin number to use for SDA
Return:      Node    
Others:      Node
**********************************************************/
BM32S212x_1::BM32S212x_1(uint8_t irqPin, uint8_t sclPin, uint8_t sdaPin)
{
    _HardwareWire = NULL;
    _irqPin = irqPin;
    _sclPin = sclPin;
    _sdaPin = sdaPin;
    _SoftwareWire = new BY_IIC_Master(_sclPin,_sdaPin);
}

/**********************************************************
Description: Initialize mode
Parameters:  Node  
Return:      void         
Others:      Node
**********************************************************/
void BM32S212x_1::begin()
{
  pinMode(_irqPin,INPUT_PULLUP);
  if(_SoftwareWire == NULL)
  {
   _HardwareWire->begin();
   _HardwareWire->setClock(5000);
   _HardwareWire->setWireTimeout(0,false);
   delay(1000);
  }
  else
  {
   _SoftwareWire->begin();
   _SoftwareWire->setClock(5000);
   _SoftwareWire->setWireTimeout(0,false);
   delay(1000);
  }
}

/**********************************************************
Description: Get IRQ Status
Parameters:  Node        
Return:      IRQ Status：
                        0:IRQ output low level 
                        1:IRQ output high level  
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getIRQ()
{
     return (digitalRead(_irqPin));
}

/**********************************************************
Description: Distance learning
Parameters:  mode: STU3 Distance learning(change current and threshold)  
Return:      status :
                1:SUCCESS 
                0:FAIL
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::distanceLearning()
{
    uint8_t  wbuff[2] = {0};
    uint8_t  moduleStatus = 0;
    wbuff[0] = 0x00;
    moduleStatus = getModuleStatus();
    wbuff[1] = (moduleStatus | 0b00010000); //STU3
    writeBytes(wbuff,2);
    delay(2000);
    moduleStatus = getModuleStatus();
    if((moduleStatus&0b00000100) == 0b00000100)
    {
      return 1;
    }
    else
    {
      return 0;
    }
}

/**********************************************************
Description: STU2 Distance learning(change current) ,coverPlate use
Parameters:  void
Return:      status :
                1:SUCCESS 
                0:FAIL
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::currentLearning()
{
    uint8_t  wbuff[2] = {0};
    uint8_t  moduleStatus = 0;
    wbuff[0] = 0x00;
    moduleStatus = getModuleStatus();
    wbuff[1] = (moduleStatus | 0b00001000); //STU2
    writeBytes(wbuff,2);
    delay(2000);
    moduleStatus = getModuleStatus();
    if((moduleStatus&0b00000100) == 0b00000100)
    {
      return 1;
    }
    else
    {
      return 0;
    }
}

/**********************************************************
Description: Get Module SN
Parameters:  Node        
Return:      SN：Module SN
                 2：BM32S2122-1
                 3：BM32S2123-1
                 5：BM32S2125-1
                 7：BM32S2127-1 
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getModelNumber()
{
    uint8_t buff[1] = {0};
    uint8_t  modelNumber = 0;
    if(readBytes(0x0e,buff,1)== CHECK_OK)
    {
     modelNumber = buff[0];
    }
    delay(10);
    return modelNumber;
}
/**********************************************************
Description: Get Module Status
Parameters:  Node        
Return:      moduleStatus：Module Status
                 Bit7：Proximity sensing AFE calibration
                       0: uncalibrated
                       1: calibrate   
                 Bit6：Power-on calibration
                       0: uncalibrated
                       1: calibrate 
                 Bit5：Mobile calibration
                       0: uncalibrated
                       1: calibrate 
                 Bit1：Real-time approach state (no debounce)
                       0: no approach
                       1: approach  
                 Bit0：approach state after shaking
                       0: no approach
                       1: approach   
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getModuleStatus()
{
    uint8_t buff[1] = {0};
    uint8_t  moduleStatus = 0;
    if(readBytes(0x00,buff,1)== CHECK_OK)
    {
     moduleStatus = buff[0];
    }
    delay(10);
    return moduleStatus;
}

/**********************************************************
Description: Get Proximity Level
Parameters:  Node        
Return:      ProximityLevel：Proximity Level  
              0x00: nonaccess
              0x01: farthest
              .......
              0x64: lately

Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getProximityLevel()
{
    uint8_t buff[1] = {0};
    uint8_t  ProximityLevel = 0;
    if(readBytes(0x01,buff,1)== CHECK_OK)
    {
     ProximityLevel = buff[0];
    }
    delay(10);
    return ProximityLevel;
}

/**********************************************************
Description: Get FWVer
Parameters:  Node        
Return:      FWVer：Version number  
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getFWVer()
{
    uint8_t buff[1] = {0};
    uint8_t  FWVer = 0;
    if(readBytes(0x0F,buff,1)== CHECK_OK)
    {
     FWVer = buff[0];
    }
    delay(10);
    return FWVer;
}

/**********************************************************
Description: Get Proximity Debounce Times
Parameters:  Node        
Return:      Time：Proximity Debounce Times  
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getProximityDebounceTimes()
{
    uint8_t buff[1] = {0};
    uint8_t  Time = 0;
    if(readBytes(0x08,buff,1)== CHECK_OK)
    {
     Time = buff[0];
    }
    delay(10);
    return Time;
}

/**********************************************************
Description: Get VCSEL Driving Current
Parameters:  Node        
Return:      current：VCSEL Driving Current  
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getVCSELDrivingCurrent()
{
    uint8_t buff[1] = {0};
    uint8_t  current = 0;
    if(readBytes(0x09,buff,1)== CHECK_OK)
    {
     current = buff[0];
    }
    delay(10);
    return current;
}

/**********************************************************
Description: Get Proximity Threshold
Parameters:  Node        
Return:      threshold：Proximity Threshold 
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getProximityThreshold()
{
    uint8_t buff[1] = {0};
    uint8_t  threshold = 0;
    if(readBytes(0x0A,buff,1)== CHECK_OK)
    {
     threshold = buff[0];
    }
    delay(10);
    return threshold;
}

/**********************************************************
Description: Get Leaving Threshold
Parameters:  Node        
Return:      threshold：Leaving Threshold
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getLeavingThreshold()
{
    uint8_t buff[1] = {0};
    uint8_t  threshold = 0;
    if(readBytes(0x0B,buff,1)== CHECK_OK)
    {
     threshold = buff[0];
    }
    delay(10);
    return threshold;
}

/**********************************************************
Description: Get absoult or refence Mode
Parameters:  Node        
Return:      mode：mode selection
                   0x00: reference Value Mode
                   0x01: absolute Value Mode
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::get_ABS_REFMode()
{
    uint8_t buff[1] = {0};
    uint8_t  mode = 0;
    if(readBytes(0x0C,buff,1)== CHECK_OK)
    {
      if((buff[0] & 0b10000000) == 0b10000000)
      {
        mode = 1;
      }
    }
    delay(10);
    return mode;
}

/**********************************************************
Description: Get Maximum Hold Time
Parameters:  Node        
Return:      Time：Maximum Hold Time 
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getMaximumHoldTime()
{
    uint8_t buff[1] = {0};
    uint8_t  time = 0;
    if(readBytes(0x0C,buff,1)== CHECK_OK)
    {
     time = (buff[0] & 0b00111000);
     time = (time>>3);
    }
    delay(10);
    return time;
}

/**********************************************************
Description: Get Proximity Scan Cycle
Parameters:  Node        
Return:      cycle：Proximity Scan Cycle  
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getProximityScanCycle()
{
    uint8_t  buff[1] = {0};
    uint8_t  cycle = 0;
    if(readBytes(0x0C,buff,1)== CHECK_OK)
    {
     cycle = (buff[0] & 0b00000111);
    }
    delay(10);
    return cycle;
}

/**********************************************************
Description: Get Calibration Period
Parameters:  Node        
Return:      Period：Calibration Period  
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getCalibrationPeriod()
{
    uint8_t  buff[1] = {0};
    uint8_t  Period = 0;
    if(readBytes(0x0D,buff,1)== CHECK_OK)
    {
     Period = (buff[0] & 0b00001111);
    }
    delay(10);
    return Period;
}

/**********************************************************
Description: get Environment learnin
Parameters:  Node        
Return:      learning：Automatic learning function 
                 true: enable
                 false: disable   
Others:      Node
**********************************************************/
bool BM32S212x_1::getEnvironmentLearning()
{
    uint8_t  buff[1] = {0};
    if(readBytes(0x0D,buff,1)== CHECK_OK)
    {
     if((buff[0] & 0b01000000) == 0b01000000)
     {
      delay(10);
      return true;
     }
     else
     {
      delay(10);
      return false;
     }
    }
    delay(10);
    return false;
}

/**********************************************************
Description: get OPA Magnification
Parameters:  void        
Return:      OPA Magnification  
             0: Automatic adjustment
             1: 211 times
             2: 106 times
             3: 51 times
Others:      Node
**********************************************************/
uint8_t BM32S212x_1::getOPAMagnification()
{
    uint8_t  buff[1] = {0};
    uint8_t  value = 0;
    if(readBytes(0x0D,buff,1)== CHECK_OK)
    {
      value = (buff[0] & 0b00110000);
      value = (value>>4);
    }
    delay(10);
    return value;
}

/**********************************************************
Description: Set Proximity Debounce Times
Parameters:  debouncetimes : Debounce Times,Range: 1~10 (Default: 10)      
Return:      void  
Others:      Node
**********************************************************/
void BM32S212x_1::setProximityDebounceTimes(uint8_t debouncetimes)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[3] = debouncetimes;
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: Set VCSEL Driving Current
Parameters:  current : VCSEL Driving Current Argument,Range: 1~11 (Default: 10)        
Return:      void  
Others:      VCSEL Driving Current = (current+1)mA
**********************************************************/
void BM32S212x_1::setVCSELDrivingCurrent(uint8_t current)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[4] = current;
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: Set Proximity Threshold
Parameters:  proximityThreshold：Proximity Threshold, Range: 0~100 (Default: 8)          
Return:      void 
Others:      Node
**********************************************************/
void BM32S212x_1::setProximityThreshold(uint8_t proximityThreshold)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
        // Serial.print("buff[");
        // Serial.print(i+1);
        // Serial.print("]:");
        // Serial.println(wbuff[i+1],HEX);
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[5] = proximityThreshold;
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
    // Serial.println("READ:");
    // if(readBytes(0x00,rbuff,16)== CHECK_OK)
    // {
    //  for(uint8_t i=0;i<8;i++)
    //   {
    //     wbuff[i+1] = rbuff[i+6];
    //     Serial.print("buff[");
    //     Serial.print(i+1);
    //     Serial.print("]:");
    //     Serial.println(wbuff[i+1],HEX);
    //   }
    // }
}


/**********************************************************
Description: Set Leaving Threshold
Parameters:  leavingThreshold：Leaving Threshold, Range: 0~100 (Default: 6)         
Return:      void 
Others:      Node   
**********************************************************/
void BM32S212x_1::setLeavingThreshold(uint8_t leavingThreshold)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[6] = leavingThreshold;
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: Set mode
Parameters:  mode: mode selection
                   0x00: reference Value Mode
                   0x01: absolute Value Mode     
Return:      void 
Others:      Node   
**********************************************************/
void BM32S212x_1::set_ABS_REFMode(uint8_t mode)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    uint8_t bit6Value = (mode << 6);
    mode = (mode << 7);
    wbuff[0] = 0x06;
    wbuff[7] = (wbuff[7] & 0b00111111);
    wbuff[7] = (wbuff[7] | mode);
    wbuff[7] = (wbuff[7] | bit6Value);
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: Set Maximum Hold Time
Parameters:  holdTime: Maximum Hold Time
                 0x00: decapacitation(Default)
                 0x01: 2s
                 0x02: 4s
                 0x03: 8s
                 0x04: 16s
                 0x05: 32s
                 0x06: 64s
                 0x07: 128s           
Return:      void 
Others:      Node   
**********************************************************/
void BM32S212x_1::setMaximumHoldTime(uint8_t holdTime)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    holdTime = (holdTime << 3);
    wbuff[0] = 0x06;
    wbuff[7] = (wbuff[7] & 0b11000111);
    wbuff[7] = (wbuff[7] | holdTime);
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: Set Proximity Scan Cycle
Parameters:  scanCycle: Proximity Scan Cycle
                  0x00: 8ms
                  0x01: 16ms
                  0x02: 32ms
                  0x03: 64ms
                  0x04: 128ms
                  0x05: 256ms
                  0x06: 512ms(Default)
                  0x07: 1024ms          
Return:      void 
Others:      Node    
**********************************************************/
void BM32S212x_1::setProximityScanCycle(uint8_t scanCycle)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[7] = (wbuff[7] & 0b11111000);
    wbuff[7] = (wbuff[7] | scanCycle);
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: Set Calibration Period
Parameters:  calibrationPeriod：Calibration Period  
                 0x00: 0.5s
                 0x01: 1s
                 0x02: 1.5s
                 0x03: 2s(Default)
                 ......
                 0x0F: 8s         
Return:      void
Others:      Proximity Scan Cycle = 0x07 increases all Settings by 0.5s
**********************************************************/
void BM32S212x_1::setCalibrationPeriod(uint8_t calibrationPeriod)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[8] = (wbuff[8] & 0b11110000);
    wbuff[8] = (wbuff[8] | calibrationPeriod);
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: set Adaptive Environment Learning
Parameters:  autolearning：Automatic learning function 
                 true(default): enable
                 false: disable       
Return:      void
Others:      Node
**********************************************************/
void BM32S212x_1::setEnvironmentLearning(bool autolearning)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[8] = (wbuff[8] & 0b00111111);
     if(autolearning == true)
    {
      wbuff[8] = (wbuff[8] | 0b01000000);
    }
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}

/**********************************************************
Description: set OPA magnification
Parameters:  selection: OPA magnification selection
                00: Automatic adjustment (Default)
                01: 211 times
                10: 106 times
                11: 51 times    
Return:      void
Others:      Node
**********************************************************/
void BM32S212x_1::setOPAMagnification(uint8_t selection)
{
    uint8_t  rbuff[16] = {0};
    uint8_t  wbuff[10] = {0};
    uint8_t value = selection<<4;
    if(readBytes(0x00,rbuff,16)== CHECK_OK)
    {
     for(uint8_t i=0;i<8;i++)
      {
        wbuff[i+1] = rbuff[i+6];
      }
    }
    delay(10);
    wbuff[0] = 0x06;
    wbuff[8] = (wbuff[8] & 0b01001111);
    wbuff[8] = (wbuff[8] | value);
    wbuff[9] = wbuff[1] + wbuff[2] + wbuff[3] + wbuff[4] + wbuff[5] + wbuff[6] + wbuff[7] + wbuff[8];
    writeBytes(wbuff,10);
    delay(800);
}



/**********************************************************
Description: read IR Reference value
Parameters:  Node        
Return:      iRRef: IR Reference value
Others:      Node
**********************************************************/
uint16_t BM32S212x_1::readIRRef()
{
    uint8_t  buff[1] = {0};
    uint16_t  iRRef = 0;
    uint16_t  iRRefLow = 0;
    uint16_t  iRRefHigh = 0;
    if(readBytes(0x02,buff,1)== CHECK_OK)
    {
      iRRefLow = buff[0];
      delay(10);
     if(readBytes(0x03,buff,1)== CHECK_OK)
     {
      iRRefHigh = buff[0] & 0b00001111;
      iRRef = (iRRefHigh<<8) + iRRefLow;
     }
    }
    delay(10);
    return iRRef;
}

/**********************************************************
Description: read IR absolute value
Parameters:  Node        
Return:      iREnv: IR absolute value
Others:      Node
**********************************************************/
uint16_t BM32S212x_1::readIRAbs()
{
    uint8_t  buff[1] = {0};
    uint16_t  iREnv = 0;
    uint16_t  iREnvLow = 0;
    uint16_t  iREnvHigh = 0;
    if(readBytes(0x04,buff,1)== CHECK_OK)
    {
      iREnvLow = buff[0];
      delay(10);
     if(readBytes(0x05,buff,1)== CHECK_OK)
     {
      iREnvHigh = buff[0] & 0b00001111;
      iREnv = (iREnvHigh<<8) + iREnvLow;
     }
    }
    delay(10);
    return iREnv;
}

/**********************************************************
Description: read IR ADC(absoluteValue  - ReferenceValue)
Parameters:  Node        
Return:      ADC: absoluteValue  - ReferenceValue
Others:      Node
**********************************************************/
uint16_t BM32S212x_1::readIRADC()
{
  uint16_t ProximityADC_Abs,ProximityADC_Ref,ProximityADC = 0;
  ProximityADC_Abs = readIRAbs();
  ProximityADC_Ref = readIRRef();
  if(ProximityADC_Abs >= ProximityADC_Ref)
  {
    ProximityADC = ProximityADC_Abs - ProximityADC_Ref;
  }
  else
  {
    ProximityADC = 0;
  }
  return ProximityADC;
}

/**********************************************************
Description: writeData
Parameters:  wbuf[]:Variables for storing Data to be sent
             wlen:Length of data sent  
Return:      void    
Others:
**********************************************************/
void BM32S212x_1::writeBytes(uint8_t wbuf[], uint8_t wlen)
{
    uint8_t i = 0;
    if(_SoftwareWire == NULL)
   {
     while (_HardwareWire->available() > 0)
    {
      _HardwareWire->read();
    }
    _HardwareWire->beginTransmission(BM32S212x_1_Addr);
    for (i = 0; i < wlen; i++)
     {
       _HardwareWire->write(wbuf[i]);
     } 
    _HardwareWire->endTransmission(true);
   }
   else
   {
     while (_SoftwareWire->available() > 0)
    {
      _SoftwareWire->read();
    }
    _SoftwareWire->beginTransmission(BM32S212x_1_Addr);
    for (i = 0; i < wlen; i++)
     {
       _SoftwareWire->write(wbuf[i]);
     } 

     _SoftwareWire->endTransmission(true);
   }
    
}

/**********************************************************
Description: readBytes
Parameters:  
             address: Register address
             rbuf[]: Variables for storing Data to be obtained
             rlen: Length of data to be obtained
Return:      Communication state
Others:
**********************************************************/
uint8_t BM32S212x_1::readBytes(uint8_t address, uint8_t rbuf[],uint8_t rlen)
{
   uint8_t i = 0;
    if(_SoftwareWire == NULL)
  {
     while (_HardwareWire->available() > 0)
    {
      _HardwareWire->read();
    }
    _HardwareWire->beginTransmission(BM32S212x_1_Addr);
    _HardwareWire->write(address);
    _HardwareWire->endTransmission(false);
    delay(1);
    _HardwareWire->requestFrom(BM32S212x_1_Addr,rlen);

     if (_HardwareWire->available() == rlen)
    {
     for (i = 0; i < rlen; i++)
     {
      rbuf[i] = _HardwareWire->read();
     }
    }
     else
    {
    return TIMEOUT_ERROR;
    }
    return CHECK_OK;
  }

  else
  {
     while (_SoftwareWire->available() > 0)
    {
      _SoftwareWire->read();
    }
    _SoftwareWire->beginTransmission(BM32S212x_1_Addr);
    _SoftwareWire->write(address);
    _SoftwareWire->endTransmission(false);
    delay(1);
    _SoftwareWire->requestFrom(BM32S212x_1_Addr,rlen,true);

     if (_SoftwareWire->available() == rlen)
    {
     for (i = 0; i < rlen; i++)
     {
      rbuf[i] = _SoftwareWire->read();
     }
    }
     else
    {
    return TIMEOUT_ERROR;
    }
    return CHECK_OK;

  }
   
}


