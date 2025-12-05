//-----------------------------------------------------------------------------------------------------//
//  FILENAME:      FRAM_example.ino                                                                    //
//  PROJECT:       "FRAM example" - Simple library for MB85RC256V FRAM with ESP32(hardware I2c)        //
//  DESCRIPTION:    Beta Version 0.2                                                                   //
//                                                                                                     //
//  VERSION:        v0.0.2                                  m     m  ttttt  gggggg                     //
//  AUTHOR:         M.BALDERA                               mm   m m    t    g                         //
//  CREATION DATE:  05/12/2025                              m m  m  m  t    g                          //
//  COMPILATOR:     C for ESP32 or Arduino                  m  m m    t    g                           //
//  IDE:            Arduino IDE                             m   m    t    g                            //
//                                                                                                     //  
//-----------------------------------------------------------------------------------------------------// 
#include <MyFRAM.h>

MyFRAM fram(0x50); // Typical I2C address of MB85RC256V

void setup() {
  Serial.begin(115200);

  // --- Default initialization (hardware I2C with ESP32 default pins) ---
  fram.begin();  
  // This uses SDA=21 and SCL=22 on most ESP32 boards, with default speed 100kHz.

  // --- ADVANCED OPTION: manual initialization (uncomment if you want custom pins/speed) ---
  // fram.begin(21, 22, 400000);  
  // Here you can choose SDA, SCL and frequency (example: 400kHz).
  // Useful if your ESP32 board uses different pins or you need higher speed.

  // Write test data
  fram.writeFloat(0, 23.4567);
  fram.writeInt8(10, -42);
  fram.writeInt16(20, 12345);
  fram.writeChar(30, 'A');

  // Read Data from FRAM memory & Print/Send to Serial Terminal.
  Serial.println(fram.readFloat(0), 4);   // Expected output: 23.4567
  Serial.println(fram.readInt8(10));      // Expected output: -42
  Serial.println(fram.readInt16(20));     // Expected output: 12345
  Serial.println(fram.readChar(30));      // Expected output: A
}

void loop() {
  // Nothing here for now :)
}

