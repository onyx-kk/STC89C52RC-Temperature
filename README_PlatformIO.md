# VS Code + PlatformIO 开发指南

## 为什么选这个方案？

| 对比项 | Keil | Arduino IDE + Ardui89 | VS Code + PlatformIO |
|-------|------|----------------------|---------------------|
| 安装复杂度 | 需破解注册 | 需特定版本(1.8.x) | **免费开源，一键安装** |
| 代码编辑 | 老旧 | 一般 | **现代编辑器，自动补全** |
| 编译 | 手动配置 | 受限于Ardui89兼容性 | **SDCC原生支持51** |
| 烧录 | STC-ISP手动 | IDE内上传(有限制) | **PlatformIO一键烧录** |
| 社区生态 | 8051专用 | Arduino生态 | **通用嵌入式，资料丰富** |

---

## 一、安装 VS Code

1. 访问 https://code.visualstudio.com/
2. 下载 Windows 版本，双击安装
3. 安装过程中勾选 **"添加到PATH"**（方便命令行使用）

---

## 二、安装 PlatformIO 插件

1. 打开 VS Code
2. 点击左侧活动栏的 **扩展** 图标（四个方块）
3. 搜索 `PlatformIO IDE`
4. 点击 **安装**
5. 安装完成后，左侧会出现 **PlatformIO** 图标（小蚂蚁头）
6. **重启 VS Code**

---

## 三、打开本项目

### 方法：直接打开文件夹
1. VS Code 菜单：文件 → 打开文件夹
2. 选择 `TempDisplay` 文件夹（包含 `platformio.ini` 的那个）
3. VS Code 会自动识别为 PlatformIO 项目

### 项目结构
```
TempDisplay/
├── platformio.ini      # PlatformIO 配置文件
├── src/                # 源代码目录
│   ├── main.c          # 主程序
│   ├── lcd1602.c/h     # LCD1602驱动
│   ├── ds18b20.c/h     # DS18B20驱动
│   ├── delay.c/h       # 延时函数
│   └── reg52_compat.h  # SDCC兼容头文件
└── README_PlatformIO.md
```

---

## 四、编译项目

### 方法：点击按钮
1. 打开任意 `.c` 文件（如 `main.c`）
2. 点击 VS Code 底部状态栏的 **"✓"（Build）** 图标
3. 或者点击左侧 PlatformIO 面板 → PROJECT TASKS → stc89c52rc → Build

### 方法：快捷键
- `Ctrl+Shift+B` 或 `Ctrl+Alt+B`

### 编译成功标志
底部终端显示：
```
Linking .pio/build/stc89c52rc/firmware.hex
==================================== [SUCCESS] ====================================
```

---

## 五、烧录到单片机

### 前提条件
- 用 USB 线连接普中开发板到电脑
- 确认设备管理器中能看到 CH340 的 COM 口
- 开发板电源打开

### 方法：PlatformIO 自动上传
1. 点击 VS Code 底部状态栏的 **"→"（Upload）** 图标
2. 或左侧 PlatformIO 面板 → PROJECT TASKS → stc89c52rc → Upload
3. PlatformIO 会自动调用 `stcgal` 进行烧录

### 烧录流程
PlatformIO 会自动：
1. 编译生成 `.hex` 文件
2. 调用 stcgal 检测串口
3. 等待单片机进入下载模式
4. 自动完成烧录

> **冷启动**：如果提示 "Waiting for MCU..."，关闭开发板电源再打开即可触发下载。

---

## 六、PlatformIO 配置说明

### platformio.ini
```ini
[env:stc89c52rc]
platform = intel_mcs51
board = stc89c52rc
build_flags = --opt-code-size
upload_port = auto
upload_speed = 115200
```

| 配置项 | 说明 |
|--------|------|
| `platform = intel_mcs51` | 使用 intel_mcs51 平台（SDCC编译器） |
| `board = stc89c52rc` | 目标板子型号 |
| `build_flags = --opt-code-size` | 优化代码体积 |
| `upload_port = auto` | 自动检测串口 |
| `upload_speed = 115200` | 烧录波特率 |

---

## 七、与 Keil 版本的代码差异

| 差异点 | Keil | PlatformIO (SDCC) |
|--------|------|-------------------|
| 头文件 | `#include <reg52.h>` | `#include "reg52_compat.h"` |
| `sbit` 定义 | `sbit RS = P2^6;` | `#define RS P2_6`（用预定义位变量） |
| `bit` 类型 | `bit flag;` | `bit flag;`（通过 `#define bit __bit` 兼容） |
| `_nop_()` | `_nop_();` | `_nop_();`（通过宏兼容） |
| 入口函数 | `void main(void)` | `void main(void)`（相同） |
| 延时精度 | Keil C51优化 | SDCC优化，代码逻辑相同 |

> **核心代码逻辑完全相同**，只是头文件和位定义方式因编译器不同做了适配。

---

## 八、接线（与之前相同）

| DS18B20 | 接开发板 |
|---------|---------|
| VDD（红） | +5V |
| DQ（黄/蓝） | **P3.7** |
| GND（黑） | GND |

| LCD1602 | 接开发板 |
|---------|---------|
| D0-D7 | P0口（确认跳线帽J21插上） |
| RS | P2.6 |
| RW | P2.5 |
| E | P2.7 |
| VCC/GND | +5V/GND |

> **重要**：DS18B20 的 DQ 和 +5V 之间需要 **4.7KΩ 上拉电阻**

---

## 九、常见问题

### 1. VS Code 找不到 PlatformIO 图标
- 确认扩展已安装并启用
- 重启 VS Code
- 确认打开的是包含 `platformio.ini` 的文件夹

### 2. 编译报错：`__sbit` 不认识
- 确认使用的是 SDCC 编译器（PlatformIO 自动安装）
- 确认 `#include "reg52_compat.h"` 在最前面

### 3. 编译报错：`undefined reference to 'main'`
- 确认 `main.c` 文件在 `src/` 目录下
- 确认函数名是 `main` 不是 `setup`/`loop`

### 4. 上传失败：找不到串口
- 确认 CH340 驱动已安装
- 在 `platformio.ini` 中手动指定串口：
  ```ini
  upload_port = COM3
  ```

### 5. 上传时提示 "Waiting for MCU..." 卡住
- 这是正常的，需要冷启动：关闭开发板电源，再打开
- 或者按开发板上的复位键

### 6. LCD不显示 / 显示乱码
- 检查 P0 口跳线帽 J21 是否插上
- 调节 LCD 对比度电位器
- 确保晶振是 12MHz

### 7. 显示 "No Sensor!"
- DS18B20 三根线是否接对（注意正负极）
- DQ 线是否接了 4.7KΩ 上拉电阻
- 传感器是否插在了 P3.7 位置

---

## 十、进阶功能

### 在 VS Code 中查看编译后的内存占用
编译成功后，终端会显示：
```
Memory Usage -> http://bit.ly/pio-memory-usage
DATA:    [===       ]  25.4% (used 13 bytes from 51 bytes)
PROGRAM: [==        ]  15.2% (used 1523 bytes from 10000 bytes)
```

### 添加串口调试输出
如果想用串口打印调试信息：
1. 在 `platformio.ini` 中添加：
   ```ini
   monitor_speed = 9600
   ```
2. 在代码中使用串口输出（需要包含串口驱动）
3. 点击底部 **"Serial Monitor"** 图标查看输出

---

## 十一、三个方案对比总结

| 维度 | Keil | Arduino IDE | VS Code + PlatformIO |
|------|------|------------|---------------------|
| 上手难度 | ⭐⭐⭐（需破解配置） | ⭐⭐（版本受限） | ⭐⭐（装两个软件） |
| 开发体验 | ⭐⭐ | ⭐⭐ | ⭐⭐⭐⭐⭐ |
| 功能完整 | ⭐⭐⭐⭐⭐ | ⭐⭐⭐ | ⭐⭐⭐⭐⭐ |
| 社区支持 | 8051专用 | Arduino | 通用嵌入式 |
| 推荐度 | 传统方案 | 备选 | **首选推荐** |
