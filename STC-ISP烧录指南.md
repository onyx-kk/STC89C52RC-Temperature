# STC-ISP 手动烧录指南（最稳方案）

PlatformIO 的 stcgal 对 STC89C52RC 兼容性不佳，容易卡在 `Cycling power`。

**解决方案：PlatformIO 只管编译，用 STC-ISP 烧录。**

---

## Step 1：下载 STC-ISP

- 官网：http://www.stcmcudata.com/
- 或搜索 **"STC-ISP V6.86"**
- 绿色软件，解压即用，无需安装

---

## Step 2：找到 .hex 文件

编译成功后，hex 文件路径：

```
C:\Users\yuche\WorkBuddy\2026-05-27-task-4\code\platformio\TempDisplay\.pio\build\stc89c52rc\firmware.hex
```

> 在 VS Code 左侧文件树中展开 `.pio > build > stc89c52rc`，右键 `firmware.hex` → "在文件资源管理器中显示" 也可以快速定位。

---

## Step 3：STC-ISP 里操作

| 步骤 | 操作 |
|------|------|
| 1 | 打开 STC-ISP 软件 |
| 2 | **单片机型号**：选择 `STC89C52RC` |
| 3 | **串口号**：选择 `COM4`（你的开发板对应的COM口） |
| 4 | **打开程序文件**：点击按钮 → 浏览到上面的 `firmware.hex` → 打开 |
| 5 | 点击 **下载/编程** 按钮 |
| 6 | **冷启动**：关掉开发板电源开关，再打开 |
| 7 | 等待提示 **"操作成功"** |

---

## 烧录成功后

- LCD1602 第一行显示：`Temp:`
- 第二行显示实时温度，如 `25.50°C`
- 每秒更新一次
- 如果 DS18B20 没接好，显示 `No Sensor!`

---

## 为什么不用 stcgal 了？

| 工具 | 优点 | 缺点 |
|------|------|------|
| stcgal（PlatformIO内置）| 一键上传 | 对STC89C52RC兼容性差，冷启动时机难卡准 |
| **STC-ISP** | **官方工具，100%兼容，烧录稳定** | 需要手动打开hex文件 |

PlatformIO 的编译功能非常好用，以后代码修改后按 `Ctrl+Alt+B` 编译，然后用 STC-ISP 烧录即可。