#include "delay.h"
#include "reg52_compat.h"

/* 毫秒延时（@11.0592MHz晶振） */
void DelayMs(unsigned int ms)
{
    unsigned int i, j;
    for(i = 0; i < ms; i++)
        for(j = 0; j < 110; j++);
}

/* 微秒延时（@11.0592MHz晶振，1机器周期约1.085us） */
void DelayUs(unsigned char us)
{
    while(us--)
    {
        _nop_();
        _nop_();
        _nop_();
    }
}