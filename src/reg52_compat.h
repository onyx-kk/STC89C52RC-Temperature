/* SDCC 兼容的 reg52 头文件
 * 让 Keil 风格的代码能在 SDCC 下编译
 */
#ifndef __REG52_COMPAT_H__
#define __REG52_COMPAT_H__

#include <8051.h>

/* 兼容 _nop_()  intrinsic */
#ifndef _nop_
  #define _nop_() __asm nop __endasm
#endif

/* SDCC 位变量类型兼容 */
#define bit __bit

/* P2 口各引脚位定义 */
__sbit __at (0xA5) P2_5;
__sbit __at (0xA6) P2_6;
__sbit __at (0xA7) P2_7;

/* P3 口各引脚位定义 */
__sbit __at (0xB7) P3_7;

#endif