#include "lcd1602.h"
#include "delay.h"

void LCD_CheckBusy(void)
{
    unsigned char temp;
    LCD_DATA = 0xFF;
    RS = 0;
    RW = 1;
    do
    {
        EN = 1;
        temp = LCD_DATA;
        EN = 0;
    } while(temp & 0x80);
}

void LCD_WriteCmd(unsigned char cmd)
{
    RS = 0;
    RW = 0;
    LCD_DATA = cmd;
    EN = 1;
    DelayUs(5);
    EN = 0;
    DelayMs(2);
}

void LCD_WriteData(unsigned char dat)
{
    RS = 1;
    RW = 0;
    LCD_DATA = dat;
    EN = 1;
    DelayUs(5);
    EN = 0;
    DelayMs(1);
}

void LCD_Init(void)
{
    DelayMs(15);
    LCD_WriteCmd(0x38);
    DelayMs(5);
    LCD_WriteCmd(0x38);
    DelayMs(5);
    LCD_WriteCmd(0x38);

    LCD_WriteCmd(0x0C);
    LCD_WriteCmd(0x06);
    LCD_WriteCmd(0x01);
    DelayMs(2);
}

void LCD_Clear(void)
{
    LCD_WriteCmd(0x01);
    DelayMs(2);
}

void LCD_SetPos(unsigned char row, unsigned char col)
{
    unsigned char addr;
    if(row == 1)
        addr = 0x80 + col - 1;
    else
        addr = 0xC0 + col - 1;
    LCD_WriteCmd(addr);
}

void LCD_ShowChar(unsigned char row, unsigned char col, unsigned char ch)
{
    LCD_SetPos(row, col);
    LCD_WriteData(ch);
}

void LCD_ShowString(unsigned char row, unsigned char col, unsigned char *str)
{
    LCD_SetPos(row, col);
    while(*str != '\0')
    {
        LCD_WriteData(*str);
        str++;
    }
}

void LCD_ShowNum(unsigned char row, unsigned char col, float num, unsigned char intLen, unsigned char decLen)
{
    unsigned char buf[10];
    unsigned int intPart, decPart;
    unsigned char pos = 0;

    if(num < 0)
    {
        buf[pos++] = '-';
        num = -num;
    }

    intPart = (unsigned int)num;
    decPart = (unsigned int)((num - intPart) * 100);

    if(intPart >= 1000) buf[pos++] = (intPart / 1000 % 10) + '0';
    if(intPart >= 100)  buf[pos++] = (intPart / 100 % 10) + '0';
    if(intPart >= 10)   buf[pos++] = (intPart / 10 % 10) + '0';
    buf[pos++] = (intPart % 10) + '0';

    buf[pos++] = '.';

    buf[pos++] = (decPart / 10) + '0';
    buf[pos++] = (decPart % 10) + '0';

    buf[pos++] = 0xDF;
    buf[pos++] = 'C';
    buf[pos] = '\0';

    LCD_ShowString(row, col, buf);
}