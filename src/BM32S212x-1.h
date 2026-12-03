/***********************************************************
File:           BM32S212x-1.h
Author:         BEST MODULES CORP.
Description:    Define classes and required variables
Version:        V1.0.1   -- 2024-11-25
***********************************************************/
#ifndef _BM32S212x_1_H__
#define _BM32S212x_1_H__

#include "Arduino.h"
#include "BY_IIC_Master.h"

#define   CHECK_OK          0
#define   TIMEOUT_ERROR     1

#define   REFERENCEVALUEMODE  0
#define   ABSOLUTEVALUEMODE  1


const uint8_t BM32S212x_1_Addr = 0x50;    // I2C address

class BM32S212x_1
{     
 public:
    BM32S212x_1(uint8_t irqPin = 2,TwoWire *theWire = &Wire);
    BM32S212x_1(uint8_t irqPin = 2, uint8_t sclPin = 19, uint8_t sdaPin = 18);
    void begin(); 
    /*distance Learning*/
    uint8_t distanceLearning();
    uint8_t currentLearning();
    /*get trigger*/
    uint8_t getIRQ();
    /*read ADC*/
    uint16_t  readIRRef();
    uint16_t  readIRAbs(); 
    uint16_t  readIRADC(); 

    /*get parameter*/
    uint8_t getModelNumber();
    uint8_t getModuleStatus();
    uint8_t getProximityLevel();  
    uint8_t getFWVer();  
    uint8_t getProximityDebounceTimes();
    uint8_t getVCSELDrivingCurrent();
    uint8_t getProximityThreshold(); 
    uint8_t getLeavingThreshold();
    uint8_t getMaximumHoldTime();    
    uint8_t getProximityScanCycle();  
    uint8_t getCalibrationPeriod(); 

    uint8_t get_ABS_REFMode();    
    bool getEnvironmentLearning();
    uint8_t getOPAMagnification();
    /*set parameter*/
    void setProximityDebounceTimes(uint8_t debouncetimes = 10);
    void setVCSELDrivingCurrent(uint8_t current = 10);
    void setProximityThreshold(uint8_t proximityThreshold = 8); 
    void setLeavingThreshold(uint8_t leavingThreshold = 6);  

    void setMaximumHoldTime(uint8_t holdTime = 0);    
    void setProximityScanCycle(uint8_t scanCycle = 6);  
    void setCalibrationPeriod(uint8_t calibrationPeriod = 11);

    void set_ABS_REFMode(uint8_t mode = REFERENCEVALUEMODE); 
    void setEnvironmentLearning(bool autolearning = true); //Adaptive Environment Learning
    void setOPAMagnification(uint8_t selection = 1);

  private:    
    uint8_t readBytes(uint8_t address, uint8_t rbuf[],uint8_t rlen); 
    void writeBytes(uint8_t wbuf[], uint8_t wlen);    
    BY_IIC_Master *_SoftwareWire = NULL;
    TwoWire *_HardwareWire = NULL;
    uint8_t _irqPin;
    uint8_t _sclPin;
    uint8_t _sdaPin;
};

#endif



