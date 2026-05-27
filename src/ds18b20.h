#ifndef __DS18B20_H__
#define __DS18B20_H__

#include "reg52_compat.h"

#define DQ  P3_7

bit DS18B20_Init(void);
unsigned char DS18B20_ReadByte(void);
void DS18B20_WriteByte(unsigned char dat);
float DS18B20_ReadTemperature(void);

#endif