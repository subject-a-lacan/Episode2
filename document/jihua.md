## 移植顺序

### 1. User/Tool/ — 基础工具库
文件：pid.h、pid.c、math_tool.h、task.h、array.h、array.c
验证：编译通过

### 2. User/Status/ — 状态树骨架
文件：status.h、Defect.h、status.c、Defect.c
前置：Tool/ 就位（PID 类型定义）
验证：编译通过，status 结构体可实例化

### 3. User/It/timer_it.c — 定时调度
前置：syscfg 配置定时器（1ms 中断 → 软件分频 8ms 触发 update_status）
验证：定时器中断能触发

### 4. User/Device/ — 输入输出层
文件：button.c、led.c、buzzer.c（真实 MSPM0 驱动替换桩）
验证：按键触发 LED/蜂鸣器响应

### 5. User/Sensor/ + User/Motor/ — 感知与执行
注意：wheel.c 需彻底重写（UART 控制电机模块替代直接 PWM+编码器）
验证：传感器读数正确，电机响应目标速度

### 6. TASK 细节
文件：Defect.c 中 task_xxx_update() 阶段机、路口判定
验证：各任务能独立跑通

### 7. Core/Src/main.c 接线
最后串起所有模块
验证：整车控制链路闭环
