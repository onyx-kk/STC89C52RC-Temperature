#ifndef __LCD1602_H__
#define __LCD1602_H__

#include "reg52_compat.h"

#define RS  P2_6
#define RW  P2_5
#define EN  P2_7

#define LCD_DATA  P0

void LCD_Init(void);
void LCD_WriteCmd(unsigned char cmd);
void LCD_WriteData(unsigned char dat);
void LCD_ShowString(unsigned char row, unsigned char col, unsigned char *str);
void LCD_ShowChar(unsigned char row, unsigned char col, unsigned char ch);
void LCD_ShowNum(unsigned char row, unsigned char col, float num, unsigned char intLen, unsigned char decLen);
void LCD_Clear(void);

#endif