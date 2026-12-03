/*****************************************************************
File:           BY_IIC_Master.h
Author:         BEST MODULES CORP.
Description:    Define classes and required variables
Version:        V1.0.1   -- 2024-11-25
******************************************************************/

#ifndef _BY_IIC_MASTER_H_
#define _BY_IIC_MASTER_H_

#include "Wire.h"
#include "Arduino.h"
class BY_IIC_Master
{
  public:
    BY_IIC_Master(uint8_t iic_scl, uint8_t iic_sda);
    void begin(void);
    uint8_t requestFrom(uint8_t addr, uint8_t len, uint8_t sendStop);
    void beginTransmission(uint8_t addr);
    uint8_t endTransmission(uint8_t stop);
    uint8_t write(uint8_t data);
    uint8_t available(void);
    uint8_t read(void);
    uint8_t peek(void);
    void end(void);
    void setClock(uint32_t clockDiv);  
    void setWireTimeout(uint32_t timeout,uint8_t reset_with_timeout);
    bool getWireTimeoutFlag(void);
    uint8_t clearWireTimeoutFlag(void);

  private:
    void mydelay();
    uint8_t iic_start(void);
    uint8_t iic_stop(void);
    uint8_t iic_waitack(void);
    uint8_t iic_ack(void);
    uint8_t iic_nack(void);
    uint8_t iic_write(uint8_t data);
    uint8_t iic_read(uint8_t* flag);

    uint8_t _scl;
    uint8_t _sda;
    uint8_t _rxBuf[255];
    uint8_t _txBuf[255];
    uint8_t _rxBufNum = 0;
    uint16_t _txBufNum = 0;
    uint16_t _bufReadNum = 0;
    uint32_t _iicClock;
    uint8_t _timeEn;
    uint32_t _timeOut;
    uint32_t _time1;
    uint32_t _time2;
    uint8_t _timeFlag;
    uint8_t _begin = 0;
};
#endif
