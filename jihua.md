基于原计划优化，关键调整：
- Tool/PID 与 Status 同步迁移（status 依赖 PID 类型）
- timer_it.c 需先在 syscfg 配定时器
- 电机驱动标注 UART 重写差异
- Middle 层策略提前决策
- 每步加验证标准

## 移植顺序

### 1. User/Tool/ — 基础工具库
文件：pid.h、pid.c、math_tool.h、task.h、array.h、array.c
验证：编译通过

### 2. User/Status/ — 状态树骨架
文件：status.h、Defect.h、status.c、Defect.c
前置：Tool/ 就位（PID 类型定义）
验证：编译通过，status 结构体可实例化

### 3. User/It/timer_it.c — 定时调度
前置：syscfg 配置定时器（1ms 中断 → 累计 20ms 触发 update_status）
验证：定时器中断能触发，LED 闪烁

### 4. User/Device/ — 输入输出层
文件：button.c、led.c、buzzer.c
验证：按键触发 LED/蜂鸣器响应

### 5. Middle 层 — STM32↔MSPM0 兼容策略
决策：扩展 stm_or_msp.h 封装 DriverLib，还是直接重写 driver 层
验证：driver 层接口确定

### 6. User/Sensor/ + User/Motor/ — 感知与执行
注意：wheel.c 需彻底重写（UART 控制电机模块替代直接 PWM+编码器）
验证：传感器读数正确，电机响应目标速度

### 7. TASK 细节
文件：Defect.c 中 task_xxx_update() 阶段机、路口判定
验证：各任务能独立跑通

### 8. Core/Src/main.c 接线
最后串起所有模块
验证：整车控制链路闭环
