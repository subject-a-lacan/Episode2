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
