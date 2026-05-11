# STM32L4 嵌入式学习项目合集

本仓库收集了本人大学期间 STM32L4 系列单片机的嵌入式学习项目，涵盖 GPIO 控制、PWM、通信外设（USART/I2C/SPI）、外部中断等基础实验。

## 项目列表

| 项目 | 核心功能 | 涉及外设 |
|------|---------|---------|
| **01-GreenLed** | 点亮绿色 LED | TIM |
| **Breathlight** | 呼吸灯（正弦波渐变） | TIM, math.h |
| **hahaha** | 通信外设综合测试（UART 输出 + I2C + SPI） | USART, I2C, SPI, TIM |
| **shiyan4** | 大小端检测实验（USART2 printf 输出内存字节序） | USART |
| **shiyan5** | PWM 呼吸灯（渐亮渐暗循环） | TIM(PWM), GPIO |
| **zhongduan1** | 外部中断实验（按键控制 LED 亮灭） | EXTI, GPIO |

## 环境

- MCU: STM32L4 系列
- IDE: Keil MDK-ARM
- HAL 库: STM32Cube HAL
