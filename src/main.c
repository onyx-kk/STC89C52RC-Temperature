/*****************************************************
 *  PlatformIO + SDCC 方案
 *  STC89C52RC - DS18B20温度显示（LCD1602）
 *  开发环境：VS Code + PlatformIO
 *  接线：DS18B20-DQ->P3.7, LCD1602->P0+P2.5/2.6/2.7
 *****************************************************/

#include "reg52_compat.h"
#include "delay.h"
#include "lcd1602.h"
#include "ds18b20.h"

void main(void)
{
    float temperature;

    LCD_Init();
    LCD_ShowString(1, 1, "Temp:");

    while(1)
    {
        temperature = DS18B20_ReadTemperature();

        if(temperature >= 999)
        {
            LCD_ShowString(2, 1, "No Sensor!      ");
        }
        else
        {
            LCD_ShowNum(2, 1, temperature, 3, 2);
        }

        DelayMs(1000);
    }
}