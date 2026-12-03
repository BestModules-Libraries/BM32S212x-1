/*****************************************************************
File:             BY_IIC_Master.cpp
Author:           BEST MODULES CORP.
Description:      Software iic
Version：         V1.0.1   -- 2024-11-25
******************************************************************/
#include "BY_IIC_Master.h"
/**********************************************************
Description: Constructor
Parameters:  iic_scl: The arduino pin number to use for SCL
             iic_sda: The arduino pin number to use for SDA
Return:          
Others:     
**********************************************************/
BY_IIC_Master::BY_IIC_Master(uint8_t iic_scl, uint8_t iic_sda)
{
  _scl = iic_scl;
  _sda = iic_sda;

  pinMode (_sda, OUTPUT);
  pinMode (_scl, OUTPUT);

  digitalWrite(_sda, HIGH);
  digitalWrite(_scl, HIGH);
}

/**********************************************************
Description: initialize
Parameters:  void                 
Return:      
Others:     
**********************************************************/
void BY_IIC_Master::begin(void)
{
  pinMode (_scl, OUTPUT);
  pinMode (_sda, OUTPUT);
  digitalWrite(_scl, LOW);
  digitalWrite(_sda, LOW);
  delay(500);
  digitalWrite(_sda, HIGH);
  digitalWrite(_scl, HIGH); 
  _iicClock = 0;

  _timeEn = 0;;
  _timeOut = 0;
  _timeFlag = 0;
  _time1 = 0;
  _time2 = 0;
  _begin = 1;
}

/**********************************************************
Description: The master signals a data request to the slave
Parameters:  addr:Address of the slave device
             len:The number of bytes requested 
             sendStop: Whether to send a stop signal after reading the data
                       0:Do not send 
                       1:Send   
Return:      len:The number of bytes in which the device responded 
Others:     
**********************************************************/
uint8_t BY_IIC_Master::requestFrom(uint8_t addr, uint8_t len, uint8_t sendStop)
{
  if(_begin == 0)
    return 4;
  uint8_t i = 0;
  unsigned long data = 0;
  uint8_t flag = 0;
  _time1 = micros();
  iic_start();
  iic_write((addr << 1) + 1);
  if(iic_waitack() != 0)
  {
    _rxBufNum = 0;
    iic_stop();
  }
  for (i = 0; i < len - 1; i++)
  {
    if(_timeEn == 1)
    {
      _time2 = micros();
      if(_time2 > _time1)
      {
        if((_time2 - _time1) > _timeOut)
        {
          iic_stop();
          _rxBufNum = 0;
          _timeFlag = 1;
        }
      }
      else
      {
        data = _time1 - _time2;
        data = 4294967295-data + 1;
        if(data > _timeOut)
        {
          iic_stop();
          _rxBufNum = 0;
          _timeFlag = 1;
        }
      } 
    }
    _rxBuf[i] = iic_read(&flag);
    iic_ack();
  }
  _rxBuf[i] = iic_read(&flag);
  iic_nack();
  _rxBufNum = len;
  _bufReadNum = 0;
  if (sendStop == 1)
    iic_stop();
  return len;
}

/**********************************************************
Description: Address matching
Parameters:  addr: Slave device address                  
Return:      void
Others:     
**********************************************************/
void BY_IIC_Master::beginTransmission(uint8_t addr)
{
  if(_begin == 0)
    return ;
  write(addr << 1);
  return ;
}

/**********************************************************
Description: IIC End Data transmission
Parameters:  stop:  
                  0:The STOP signal is not sent when the data stops after being sent
                  1:Send a STOP signal when data stops
Return:      0 success
             1 The data is too long to exceed the send buffer
             2 Received to receive a NAK signal
             4 Other reasons
             5 Timeout
Others:     
**********************************************************/
uint8_t BY_IIC_Master::endTransmission(uint8_t stop)
{
  uint8_t i = 0;
  uint8_t ack_flag = 0;
  if(_begin == 0)                 //Determine if the transfer starts
    return 4;
  unsigned long data = 0;
  if(_txBufNum > 255)             //Determine whether the data sent exceeds the data cache size
  {
    _txBufNum = 0;
    return 1;
  }
  _time1 = micros();
  if(iic_start() == 0)
    return 4;
    
  iic_write(_txBuf[i++]);
  ack_flag = iic_waitack();
  if(ack_flag != 0)
  {
    iic_stop();
    _txBufNum = 0;
    if(ack_flag == 1)
      return 2;
    else 
      return 4;
  }

  for(;i < _txBufNum;i++)
  {
    if(_timeEn == 1)
    {
      _time2 = micros();
      if(_time2 > _time1)
      {
        if((_time2 - _time1) > _timeOut)
        {
          iic_stop();
          _txBufNum = 0;
          _timeFlag = 1;
          return 5;
        }
      }
      else
      {
        data = _time1 - _time2;
        data = 4294967295-data + 1;
        if(data > _timeOut)
        {
          iic_stop();
          _txBufNum = 0;
          _timeFlag = 1;
          return 5;
        }
      }  
    }

    iic_write(_txBuf[i]);
    ack_flag = iic_waitack();
    if(ack_flag != 0)
    {
      iic_stop();
      _txBufNum = 0;
      if(ack_flag == 1)
        return 2;
      else 
      return 4;
    }
  }
  
  if (stop == 1)
    {
      iic_stop(); 
    }
  _txBufNum = 0;
  return 0;
}

/**********************************************************
Description: Sends one byte of data
Parameters:  data:One byte of data that needs to be sent
Return:        
Others:     
**********************************************************/
uint8_t BY_IIC_Master::write(uint8_t data)
{
  if(_begin == 0)
    return 0;
  _txBuf[_txBufNum++] = data;
 return 1;
}

/**********************************************************
Description: The number of bytes of unread data in the current cache
Parameters:  void
Return:      The number of bytes of unread data in the cache 
Others:     
**********************************************************/
uint8_t BY_IIC_Master::available(void)
{
  return _rxBufNum - _bufReadNum;
}

/**********************************************************
Description: Reads one byte of data from the cache
Parameters:  void
Return:      i:The data that was read
Others:     
**********************************************************/
uint8_t BY_IIC_Master::read(void)
{
  uint8_t i = 0;
  
  if ((_rxBufNum - _bufReadNum) == 0)
    return -1;
  i = _rxBuf[_bufReadNum];
  _bufReadNum++;
  return i;

}

/**********************************************************
Description: One byte of data is read from the cache and the data cache is not deleted
Parameters:  void
Return:      i:The data that was read
Others:     
**********************************************************/
uint8_t BY_IIC_Master::peek(void)
{
  uint8_t i = 0;
  
  if ((_rxBufNum - _bufReadNum) == 0)
    return -1;
  i = _rxBuf[_bufReadNum];
  return i;

}

/**********************************************************
Description: Shut down the IIC communication bus
Parameters:  void                 
Return:      void
Others:     
**********************************************************/
void BY_IIC_Master::end(void)
{
  _begin = 0;
}

/**********************************************************
Description: Set the IIC communication rate
Parameters:  clockDiv: communication rate
             parameter range: 50000(50KHZ)、25000(25KHZ)、10000(10KHZ)、5000(5KHZ)                   
Return:      void
Others:     
**********************************************************/
void BY_IIC_Master::setClock(uint32_t clockDiv)
{
  _iicClock = clockDiv; 
}

/**********************************************************
Description: Set the IIC timeout parameter
Parameters:  timeout:Timeout parameter(units us)
             reset_with_timeout:Whether to enable timeout detection
                                0:Don't open
                                1:Open
Return:      void
Others:     
**********************************************************/
void BY_IIC_Master::setWireTimeout(uint32_t timeout,uint8_t reset_with_timeout)
{
  _timeEn = reset_with_timeout;
  _timeOut = timeout;
}

/**********************************************************
Description: Gets the IIC timeout flag
Parameters:  
Return:      false: No timeout 
             true:  Timedout
Others:     
**********************************************************/
bool BY_IIC_Master::getWireTimeoutFlag(void)
{
  if(_timeFlag == 0)
    return false;
  else
    return true;
}

/**********************************************************
Description: Clear the timeout flag
Parameters:  
Return:      0: Timedout
             1:No timeout 
Others:     
**********************************************************/
uint8_t BY_IIC_Master::clearWireTimeoutFlag(void)
{
  _timeFlag = 0;
  return 0;
}

/**********************************************************
Description: Time delay
Parameters:                   
Return:      
Others:     
**********************************************************/
void BY_IIC_Master::mydelay()
{
  uint32_t Clock = (250000/_iicClock);
  delayMicroseconds(Clock);
}

/**********************************************************
Description: The IIC starts the function, sending a start signal
Parameters:  void
Return:      0:The scl data cable is pulled down from the slave
             1:success  
Others:     
**********************************************************/
uint8_t BY_IIC_Master::iic_start(void)
{
  pinMode(_scl, INPUT_PULLUP);
  mydelay();
  mydelay();
  pinMode(_sda, OUTPUT);
  digitalWrite(_sda, HIGH);
  if (digitalRead(_scl) == 0)
  {
    delayMicroseconds(10);
    if (digitalRead(_scl) == 0)
    {
      return 0;
    }
  }
  digitalWrite(_sda, LOW);
  mydelay();
  mydelay();
  pinMode(_scl, OUTPUT);
  digitalWrite(_scl, LOW);
  return 1;
}

/**********************************************************
Description: The IIC stop the function, sending a stop signal
Parameters:  void
Return:      1:success 
Others:     
**********************************************************/

uint8_t BY_IIC_Master::iic_stop(void)
{
  pinMode(_scl, OUTPUT);
  pinMode(_sda, OUTPUT);
  digitalWrite(_scl, LOW);
  delayMicroseconds(10);
  digitalWrite(_sda, LOW);
  digitalWrite(_scl, HIGH);
  mydelay();
  mydelay();
  digitalWrite(_sda, HIGH);
  _time1 = 0;
  return 1;
}

/**********************************************************
Description: wait ack
Parameters:  void
Return:      0:The slave answers the ACK
             1:Timeout
             2:The scl data cable is pulled down from the slave  
Others:     
**********************************************************/
uint8_t BY_IIC_Master::iic_waitack(void)
{
  pinMode(_sda, INPUT_PULLUP);
  mydelay();
  mydelay();
  pinMode(_scl, INPUT_PULLUP);
  if (digitalRead(_scl) == 0)
  {
    delayMicroseconds(10);
    if (digitalRead(_scl) == 0)
    {
      return 2;
    }
  }
    if (digitalRead(_sda) == 0)
    {      
      pinMode(_sda, INPUT);
      mydelay();
      mydelay();
      pinMode(_scl, OUTPUT);
      digitalWrite(_scl, LOW);
      return 0;
    }
  mydelay();
  mydelay();
  pinMode(_scl, OUTPUT);
  digitalWrite(_scl, LOW);
  return 1;
}

/**********************************************************
Description: Reply to ACK
Parameters:  void
Return:      1:success
Others:     
**********************************************************/
uint8_t BY_IIC_Master::iic_ack(void)
{
  pinMode(_sda, OUTPUT);
  digitalWrite(_sda, LOW);
  mydelay();
  mydelay();
  pinMode(_scl, INPUT_PULLUP);
  mydelay();
  mydelay();
  pinMode(_scl, OUTPUT);
  digitalWrite(_scl, LOW);
  return 1;
}

/**********************************************************
Description: Reply to ACK
Parameters:  void
Return:      1:success
Others:     
**********************************************************/
uint8_t BY_IIC_Master::iic_nack(void)
{
  pinMode(_sda, OUTPUT);
  digitalWrite(_sda, HIGH);
  mydelay();
  mydelay();
  pinMode(_scl, INPUT_PULLUP);
  mydelay();
  mydelay();
  pinMode(_scl, OUTPUT);
  digitalWrite(_scl, LOW);
  digitalWrite(_sda, LOW);
  return 1;
}

/**********************************************************
Description: Sends one byte of data
Parameters:  data:One byte of data that needs to be sent
Return:      0:The scl data cable is pulled down from the slave
             1:success  
Others:     
**********************************************************/
uint8_t BY_IIC_Master::iic_write(uint8_t data)
{
  pinMode (_sda, OUTPUT);
  uint8_t i = 0;
  for (i = 0; i < 8; i++)
  {
    mydelay();
    if ((data & 0x80) == 0x80)
      digitalWrite(_sda, HIGH);
    else
      digitalWrite(_sda, LOW);
    mydelay();
    pinMode(_scl, INPUT_PULLUP);
    if (digitalRead(_scl) == 0)
    {
      delayMicroseconds(10);
      if (digitalRead(_scl) == 0)
        return 0;
    }
    mydelay();
    mydelay();
    pinMode(_scl, OUTPUT);
    digitalWrite(_scl, LOW);
    data = data << 1;
  }
  return 1;
}

/**********************************************************
Description: Sends one byte of data
Parameters:  *flag: Read the flag for whether it is normal
                    0:The scl data cable is pulled down from the slave
                    1:success  
Return:      data:Read the data
Others:     
**********************************************************/
uint8_t BY_IIC_Master::iic_read(uint8_t* flag)
{
  pinMode (_sda,INPUT_PULLUP);
  uint8_t data = 0;
  uint8_t i = 0;
  *flag = 1;
  for (i = 0; i < 8; i++)
  {
    mydelay();
    mydelay();
    pinMode(_scl, INPUT_PULLUP);
    mydelay();
    if (digitalRead(_scl) == 0)
    {
      delayMicroseconds(10);
      if (digitalRead(_scl) == 0)
        *flag = 0;
      //  return 0;
    }
    data = data << 1;
    if (digitalRead(_sda) == 1)
      data = data + 1;
    mydelay();
    pinMode(_scl, OUTPUT);
    digitalWrite(_scl, LOW);
  }
  return data;
}