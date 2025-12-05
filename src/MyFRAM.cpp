/*****************************************************************************
* | File      	:   MyFRAM.cpp
* | Author      :   MBaldera team
* | Function    :   Simple library for MB85RC256V FRAM with ESP32(hardware I2c).   
* | Info        :   ;-)
*-----------------------------------------------------------------------------
* |	This version:   v0.1
* | Date        :   2025-12-05
* | Info        :   ;-)
* -----------------------------------------------------------------------------
# Copyright (c) 2025 Miguel Baldera
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documentation files ("Software"), to deal
# in the Software without restriction, including without limitation the rights  
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell  
# copies of the Software, and to permit persons to whom the Software is  
# furnished to do so, subject to the following conditions:

# The above copyright notice and this permission notice shall be included in  
# all copies or substantial portions of the Software.

# ABOUT THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR  
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,  
# FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE  
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER  
# LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,  
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN  
# THE SOFTWARE.
#
# Thanks! Best Regards!! MBaldera ;-)
******************************************************************************/
#
# Thanks! Best Regards!! MBaldera ;-)
******************************************************************************/
#include "MyFRAM.h"

MyFRAM::MyFRAM(uint8_t i2cAddress) {
  _i2cAddress = i2cAddress;
}

void MyFRAM::begin(int sda, int scl, uint32_t frequency) {
  if (sda == -1 || scl == -1) {
    Wire.begin(); // default pins
  } else {
    Wire.begin(sda, scl, frequency); // custom pins and speed
  }
}


// --- Private Method ---
void MyFRAM::writeBytes(uint16_t addr, const uint8_t* data, size_t length) {
  Wire.beginTransmission(_i2cAddress);
  Wire.write((addr >> 8) & 0xFF); // MSB
  Wire.write(addr & 0xFF);        // LSB
  Wire.write(data, length);
  Wire.endTransmission();
}

void MyFRAM::readBytes(uint16_t addr, uint8_t* data, size_t length) {
  Wire.beginTransmission(_i2cAddress);
  Wire.write((addr >> 8) & 0xFF);
  Wire.write(addr & 0xFF);
  Wire.endTransmission();

  Wire.requestFrom(_i2cAddress, (uint8_t)length);
  for (size_t i = 0; i < length; i++) {
    if (Wire.available()) {
      data[i] = Wire.read();
    }
  }
}

// --- Data Types ---
void MyFRAM::writeInt8(uint16_t addr, int8_t value) {
  writeBytes(addr, (uint8_t*)&value, sizeof(value));
}

void MyFRAM::writeInt16(uint16_t addr, int16_t value) {
  writeBytes(addr, (uint8_t*)&value, sizeof(value));
}

void MyFRAM::writeFloat(uint16_t addr, float value) {
  writeBytes(addr, (uint8_t*)&value, sizeof(value));
}

void MyFRAM::writeChar(uint16_t addr, char value) {
  writeBytes(addr, (uint8_t*)&value, sizeof(value));
}

int8_t MyFRAM::readInt8(uint16_t addr) {
  int8_t value;
  readBytes(addr, (uint8_t*)&value, sizeof(value));
  return value;
}

int16_t MyFRAM::readInt16(uint16_t addr) {
  int16_t value;
  readBytes(addr, (uint8_t*)&value, sizeof(value));
  return value;
}

float MyFRAM::readFloat(uint16_t addr) {
  float value;
  readBytes(addr, (uint8_t*)&value, sizeof(value));
  return value;
}

char MyFRAM::readChar(uint16_t addr) {
  char value;
  readBytes(addr, (uint8_t*)&value, sizeof(value));
  return value;
}
