#include "ds18b20.h"
#include "delay.h"

bit DS18B20_Init(void)
{
    bit ack;
    DQ = 1;
    DelayUs(2);
    DQ = 0;
    DelayUs(480);
    DQ = 1;
    DelayUs(60);
    ack = !DQ;  /* DQ=0 表示应答 */
    DelayUs(420);
    return ack;
}

unsigned char DS18B20_ReadByte(void)
{
    unsigned char i, dat = 0;
    for(i = 0; i < 8; i++)
    {
        dat >>= 1;
        DQ = 0;
        DelayUs(2);
        DQ = 1;
        DelayUs(8);
        if(DQ) dat |= 0x80;
        DelayUs(60);
    }
    return dat;
}

void DS18B20_WriteByte(unsigned char dat)
{
    unsigned char i;
    for(i = 0; i < 8; i++)
    {
        DQ = 0;
        DelayUs(2);
        DQ = dat & 0x01;
        DelayUs(60);
        DQ = 1;
        dat >>= 1;
    }
}

float DS18B20_ReadTemperature(void)
{
    unsigned char L, H;
    int temp;
    float temperature;

    if(!DS18B20_Init()) return 999;

    DS18B20_WriteByte(0xCC);
    DS18B20_WriteByte(0x44);

    DelayMs(750);

    if(!DS18B20_Init()) return 999;

    DS18B20_WriteByte(0xCC);
    DS18B20_WriteByte(0xBE);

    L = DS18B20_ReadByte();
    H = DS18B20_ReadByte();

    temp = (H << 8) | L;

    if(temp < 0)
    {
        temp = ~temp + 1;
        temperature = -(temp / 16.0);
    }
    else
    {
        temperature = temp / 16.0;
    }

    return temperature;
}