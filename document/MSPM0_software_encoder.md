# MSPM0G3507 软件正交编码器实现方案

## 1. 目标

MSPM0G3507 硬件QEI资源有限，采用：

- 电机0：硬件QEI
- 电机1：GPIO中断 + 软件正交解码

实现与硬件QEI类似的效果：

- 正转 encoder_count++
- 反转 encoder_count--
- 输出统一计数值用于速度PID


## 2. 编码器原理

增量编码器有A/B两相。

正转状态：

```
00 -> 01 -> 11 -> 10 -> 00
```

反转：

```
00 -> 10 -> 11 -> 01 -> 00
```

通过AB状态变化判断方向。


## 3. GPIO配置

A、B两相：

- GPIO输入
- 开启外部中断
- Both Edge（双边沿触发）

原因：

四倍频需要捕获：

- A上升沿
- A下降沿
- B上升沿
- B下降沿


## 4. 软件QEI流程

硬件QEI：

```
A/B输入
 ↓
内部状态机
 ↓
count +/- 
```

软件：

```
GPIO中断
 ↓
读取A/B当前电平
 ↓
查表判断状态变化
 ↓
encoder_count更新
```


## 5. GPIO读取

read_A/read_B不是库函数，只代表读取GPIO。

例如：

```c
A = DL_GPIO_readPins(GPIOB, DL_GPIO_PIN_20) ? 1 : 0;
B = DL_GPIO_readPins(GPIOB, DL_GPIO_PIN_21) ? 1 : 0;
```


## 6. 状态编码

```c
state = (A << 1) | B;
```

对应：

|A|B|state|
|-|-|-|
|0|0|0|
|0|1|1|
|1|0|2|
|1|1|3|


## 7. 状态转移表

```c
const int8_t encoder_table[16]=
{
 0,-1,1,0,
 1,0,0,-1,
 -1,0,0,1,
 0,1,-1,0
};
```

索引：

```c
index=(last_state<<2)|current_state;
```

结果：

- +1：正转
- -1：反转


## 8. 中断函数

```c
void Encoder_IRQHandler(void)
{
    uint8_t A;
    uint8_t B;
    uint8_t current;

    A = read_A();
    B = read_B();

    current = (A<<1)|B;

    encoder_count +=
    encoder_table[(last_state<<2)|current];

    last_state=current;

    //清除中断
}
```


## 9. 速度计算

8ms定时：

```c
delta_count = encoder_count-last_count;
```

速度：

\[
speed=rac{\Delta count}{T}
\]


## 10. 注意

两个编码器必须保证：

- 编码器线数一致
- 倍频方式一致

否则速度量纲不同。

推荐：

两个都采用四倍频。


## 11. 最终结构

```
电机0:
编码器A/B
 ↓
硬件QEI
 ↓
count0


电机1:
编码器A/B
 ↓
GPIO中断
 ↓
软件正交解码
 ↓
count1


8ms控制周期:
count变化
 ↓
速度PID
 ↓
PWM
```

严格注意以下工程细节，不要只实现基本计数逻辑：

1. encoder_count 等共享变量必须考虑 volatile

编码器计数变量会在 GPIO ISR（中断服务函数）中修改，同时会在主循环或8ms定时器任务中读取，因此必须使用：

volatile int32_t encoder_count;

避免编译器优化导致读取异常。

同时注意中断与主程序之间的数据同步，不要假设普通变量一定可靠。

2. 必须正确初始化编码器初始状态

不要直接：

last_state = 0;

因为上电时编码器AB相可能处于任意状态。

初始化时必须实际读取 GPIO 当前 A/B 电平：

last_state = (A << 1) | B;

保证第一次边沿变化不会产生错误计数。

3. 所有 A/B 状态采样和状态更新必须放在 GPIO 中断流程中

软件正交编码器逻辑：

A/B任意边沿触发GPIO中断
        ↓
读取当前A/B电平
        ↓
组合current_state
        ↓
(last_state << 2) | current_state查表
        ↓
更新encoder_count
        ↓
保存last_state

不要在主循环轮询读取编码器状态，也不要把状态更新拆散到多个地方。

GPIO ISR应该只负责编码器状态机更新。

4. 使用状态机查表法，不要使用大量if-else判断

采用：

encoder_count += encoder_table[(last_state << 2) | current_state];

其中：

+1 表示正转
-1 表示反转
0 表示无效跳变或无变化

保证四倍频解码。

5. 增加非法跳变检测功能（调试阶段保留）

对于理论上不可能出现的状态跳变，例如：

00 -> 11
11 -> 00

查表结果虽然应该为0，但建议额外统计：

if(delta == 0 && current_state != last_state)
{
    encoder_error_count++;
}

用于判断：

编码器线干扰
GPIO毛刺
中断丢失
信号质量问题

不要让非法跳变影响正常encoder_count。

6. GPIO ISR中避免执行耗时操作

中断中禁止：

printf
延时
PID计算
浮点运算

GPIO ISR只完成：

读取AB → 查表 → 更新计数 → 清除中断标志。

最终代码结构应类似：

GPIO A/B边沿
        |
        ↓
GPIO_IRQHandler()
        |
        ↓
Encoder_Update()
        |
        ↓
读取AB
        |
        ↓
状态查表
        |
        ↓
encoder_count更新
        |
        ↓
8ms定时任务读取速度
        |
        ↓
PID控制

请优先保证正确性、实时性和可调试性，不要为了微小性能优化牺牲代码可靠性。