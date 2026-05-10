# **20届平衡轮腿_小黑开源**

> 一套基于 Infineon AURIX TC377TP 三核 MCU 的轮腿自平衡机器人控制代码，完整实现了从底层 FOC 电机驱动、IMU 姿态解算、摄像头赛道识别到上层平衡控制的全栈嵌入式系统。

---

## 简介

本项目是 **第 20 届全国大学生智能汽车竞赛（平衡轮腿组）** 的参赛工程，基于 **Infineon AURIX TC377TP**（TriCore 架构，3 核 @ 300 MHz）开发。系统整合了：

- **双 BLDC 电机 FOC 控制**（Clarke/Park 变换、SVPWM、MT6701 磁编码器）
- **4 舵机并联五连杆平衡机构**（极坐标逆解、VMC 虚拟模型控制、级联 PID）
- **ICM-42688-P IMU + Mahony AHRS 姿态解算**
- **MT9V03X 摄像头赛道元素识别**（直线、十字、环岛、斑马线、单双桥、断路等）
- **IPS200 LCD 实时显示 + 交互式参数调试菜单**
- **Vofa+ 遥测协议** 实时数据可视化和在线调参

CPU0 负责平衡控制（1kHz），CPU1 负责图像处理与显示，CPU2 负责电机 FOC 换相（10kHz）。采用中断驱动裸机架构，不依赖 RTOS。

---

## 目的

开源此项目旨在帮助智能车竞赛的后续参赛者快速理解轮腿机器人的控制原理和工程实现，降低入门门槛，促进技术交流与共同进步。

---

## 功能

- **平衡控制** — 基于 VMC（Virtual Model Control）的五连杆并联机构姿态解算与平衡算法，支持跳跃序列控制
- **FOC 电机驱动** — 双电机磁场定向控制（Clarke/Park 变换、16K 条目 SVPWM 查找表、MT6701 绝对值磁编码器、速度/转矩闭环）
- **姿态解算** — Mahony AHRS 互补滤波算法，输出 Pitch / Roll / Yaw 欧拉角
- **赛道识别** — MT9V03X 灰度摄像头图像处理，支持直线、十字路口、环岛、斑马线、单/双桥、障碍块、坡道等多种元素识别
- **交互菜单** — 基于物理按键的多级菜单，支持实时修改 PID 参数、相机阈值、电机参数等，无需重新烧录
- **无线遥控** — 遥控器（PurpleMood）无线串口模块，接收目标速度和转向角度指令
- **电池监测** — 3S 锂电池电压采集与低电量报警
- **Vofa+ 遥测** — 通过串口发送浮点数据帧到 PC 端 Vofa+ 软件，实现类似示波器的实时波形显示

---

## 项目文件树

```
MK20th_377/
├── code/                          # 应用层代码
│   ├── Balance/                   # 平衡控制算法（VMC / 级联 PID / 跳跃控制）
│   ├── Battery/                   # 电池电压 ADC 采集
│   ├── FOC/                       # FOC 电机驱动（SVPWM / 编码器 / 速度环）
│   │   ├── GTM_PWM.c/h            # GTM 模块 PWM 生成
│   │   ├── GTM_PWM_ATOM.c/h       # GTM ATOM 定时器换相
│   │   ├── MT6701.c/h             # MT6701 磁编码器 SPI 驱动
│   │   ├── Speed_PID.c/h          # 速度 PID 控制
│   │   ├── Fliter.c/h             # 数字滤波器
│   │   └── SVPWM_LUT.h            # 14 位 SVPWM 查找表（16384 项）
│   ├── IMU/                       # 姿态解算
│   │   ├── MahonyAHRS.c/h         # Mahony 互补滤波算法
│   │   └── MKMath.c/h             # 高速数学函数（atan2 / sin / cos / rsqrt）
│   ├── Image/                     # 摄像头图像处理及赛道识别
│   │   ├── Image_Main.c/h         # 主状态机与赛道路径规划
│   │   ├── Image_Basic.c/h        # 基础图像处理（二值化 / 中心线提取）
│   │   ├── Image_Elements.c/h     # 赛道元素识别（十字 / 环岛 / 斑马线等）
│   │   └── Image_Adding.c/h       # 辅助图像处理
│   ├── Menu/                      # 交互式参数调试菜单
│   ├── Vofa/                      # Vofa+ 串口遥测协议
│   ├── PurpleMood/                # 遥控器接收模块
│   └── MyDevice.h                 # 硬件引脚映射总定义
├── libraries/                     # 第三方库与 SDK
│   ├── zf_common/                 # SEEKFREE 通用工具（时钟 / FIFO / 调试 / 字体）
│   ├── zf_driver/                 # SEEKFREE 硬件抽象层（ADC / DMA / GPIO / SPI / UART / PWM ...）
│   ├── zf_device/                 # SEEKFREE 外设驱动（IMU / 摄像头 / LCD / 无线 / ToF ...）
│   ├── zf_components/             # SEEKFREE 上层组件（调试助手）
│   └── infineon_libraries/        # Infineon iLLD 底层外设驱动（GTM / ASCLIN / VADC / DMA ...）
│       └── Service/               # Infineon 数学服务库（FFT / CRC / 滤波 / 反正切查找表）
├── user/                          # 系统入口与中断服务
│   ├── cpu0_main.c                # CPU0 主循环（时钟 / IMU / 平衡控制 / 电池）
│   ├── cpu1_main.c                # CPU1 主循环（摄像头 / LCD / 交互菜单）
│   ├── cpu2_main.c                # CPU2 主循环（FOC 电机控制 / 编码器）
│   ├── isr.c                      # 中断服务函数（PIT / DMA / UART / 外部中断）
│   └── isr_config.h               # 中断优先级与服务核分配
├── .cproject                      # Eclipse 工程配置（TASKING TriCore 工具链）
├── .project                       # Eclipse 项目描述
├── Lcf_Tasking_Tricore_Tc.lsl     # TASKING 链接脚本（三核内存布局）
├── 推荐IO分配.txt                   # 推荐引脚分配说明
└── 尽量不要使用的引脚.txt              # 启动配置引脚警告
```

---

## 维护者

- **MK**
- **MYK**

---

## 许可证

本项目应用层代码（`code/`、`user/`）遵循 **GNU General Public License v3.0** 开源协议。底层驱动库 `libraries/` 包含：

| 库 | 来源 | 许可证 |
|---|---|---|
| zf_common / zf_driver / zf_device / zf_components | SEEKFREE 逐飞科技 | GPL v3.0 |
| infineon_libraries (iLLD) | Infineon Technologies | Boost Software License |

这意味着你可以自由地使用、修改和分发本项目代码，但衍生产品也必须以相同许可证开源。完整条款请参见 [GNU GPL v3](https://www.gnu.org/licenses/) 及 `libraries/doc/GPL3_permission_statement.txt`。

---

## 致谢

在全国大学生智能汽车竞赛的备赛与参赛过程中，我们得到了许多老师和同学的帮助与支持，在此表示诚挚的感谢。

**特别鸣谢：**
- 指导老师：陈老师 —— 为我们提供了实验室的场地和器材
- SEEKFREE 逐飞科技 —— 提供了完善的 TC377 开源库和硬件平台
- 所有在实验场地、车辆机械、电路焊接、算法讨论中提供过帮助的同学们
- 开源社区的每一位贡献者

---

## 联系方式

**邮箱：** 3200462961@qq.com

如有问题或建议，欢迎通过邮件联系。

---

## 项目状态

> **本项目已归档，大概率不会再更新。**

21 届智能车竞赛结束之后，我们会开源大轮腿的控制代码，敬请关注。
