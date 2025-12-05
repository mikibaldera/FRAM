/*******************************************************************************************************
* | File      	:   MyFRAM.h
* | Author      :   MBaldera team
* | Function    :   Simple library for MB85RC256V FRAM with ESP32(hardware I2c or custom choice pins).   
* | Info        :   ;-)
*-------------------------------------------------------------------------------------------------------
* |	This version:   v0.1
* | Date        :   2025-12-05
* | Info        :   ;-)
* ------------------------------------------------------------------------------------------------------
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
#ifndef MYFRAM_H
#define MYFRAM_H

#include <Arduino.h>
#include <Wire.h>

class MyFRAM {
  public:
    // Constructor
    MyFRAM(uint8_t i2cAddress = 0x50);   // Typical address for MB85RC256V

    // Initialization with optional pins and frequency
    void begin(int sda = -1, int scl = -1, uint32_t frequency = 100000);

    // Write methods
    void writeInt8(uint16_t addr, int8_t value);
    void writeInt16(uint16_t addr, int16_t value);
    void writeFloat(uint16_t addr, float value);
    void writeChar(uint16_t addr, char value);

    // Read methods
    int8_t readInt8(uint16_t addr);
    int16_t readInt16(uint16_t addr);
    float readFloat(uint16_t addr);
    char readChar(uint16_t addr);

  private:
    uint8_t _i2cAddress;
    void writeBytes(uint16_t addr, const uint8_t* data, size_t length);
    void readBytes(uint16_t addr, uint8_t* data, size_t length);
};

#endif
