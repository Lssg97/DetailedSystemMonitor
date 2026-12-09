# PawnTemp 插件

　`Plugin=PawnTemp` 可以建立一个独立的线程在后台通过 PawnIO 驱动直接采集处理器的温度传感器数据，并返回摄氏度数值。其可以支持市面上绝大部分 Intel 和 AMD 的处理器。

> 注：该插件仅 64 位版本有效。使用该插件需要**以管理员权限运行 Rainmeter，并已安装 PawnIO 驱动**。


## 选项

### [**通用 Measure 选项**](./README.md#%E9%80%9A%E7%94%A8-measure-%E9%80%89%E9%A1%B9)

　所有通用 Measure 选项均有效。其中 `MaxValue` 在未指定时将会由插件根据处理器厂商自动设定：Intel 为 `110`，AMD 为 `120`。

### [**CollectInterval**](./README.md#collectinterval)

　默认值：`CollectInterval=100`。后台采集线程的轮询间隔，单位为毫秒。该间隔是指 "一轮完整采集" 的目标周期，其存在一个最小有效值：在 Intel 平台中，插件会把一轮周期平均分摊到各物理核心之间，每核间隔至少 `20` 毫秒；在 AMD 平台中，插件在一轮周期内批量读取所有 CCD 数据后休眠至少 `20` 毫秒。设置任何低于最小有效值的数字都将被自动延长到最小有效值时间。

例如：我的处理器是 Intel 的 8 核心 16 线程 CPU，并配置了 `CollectInterval=1000`。这样每个核心温度将每隔 125 毫秒（1000 ÷ 8）被更新一次，1000 毫秒可以完成一个周期。但若将配置改为 `CollectInterval=100`，因为插件限制每核至少要间隔 20 毫秒，所以实际上每个核心温度的更新周期都被延长到了 20 毫秒，160 毫秒才能完成一个周期，所以插件表现的实际行为是 `CollectInterval=160`。

我们建议将该值设置为和皮肤整体 `Update` 值保持一致，过大时温度信息无法跟上皮肤整体的更新节奏，过小时皮肤也不会展示后台采集的全部数据，浪费性能。

> 注：该值可在皮肤加载后通过 Bang 指令修改，并在插件下一轮采集开始时生效，无需重新加载皮肤。

### [**CoreIndex**](./README.md#coreindex)

　默认值：`CoreIndex=-1`。指定要读取的温度传感器零基索引号。

有效值包括：

* `CoreIndex=-1`：返回所有温度传感器中的最大值。这通常代表 CPU 内的最高温度；

* `CoreIndex=-2`：返回所有温度传感器的平均值。这通常代表 CPU 的整体平均温度；

* `CoreIndex=0`、`CoreIndex=1`等等：名义上表示返回某个物理核心的温度传感器数值。这通常代表 CPU 某个物理核心的温度。

配置超过物理核心数量的索引号和其它无效值将返回数值 `0`。

**注意**：在 Intel 处理器中每个物理核心都有独立的温度传感器，"索引号代表 CPU 某个物理核心的温度" 这个说法是成立的。而 AMD 处理器则是以 CCD 作为基本单元，多个物理核心封装于一个 CCD 内，共用同一个温度传感器。因此在 AMD 平台上，索引号不能代表单个物理核心的真实温度，而是一个封装温度。


## 例示

获取 CPU 最高温度：

``` ini
[MeasureCPUTempMax]
Measure=Plugin
Plugin=PawnTemp
CollectInterval=1000
CoreIndex=-1

[MeterCPUTempMax]
Meter=String
MeasureName=MeasureCPUTempMax
Text=CPU: %1°C
```
