# NetworkMonitor 插件

　`Plugin=NetworkMonitor` 可以建立一个独立的线程在后台通过枚举系统非回环 IPv4 地址下的 TCP 连接并按进程聚合其累计收发字节数，每秒对相邻两次采样做差分，从而得到每个进程的 TCP 传输速率，以 B/s 为单位返回数值。结果按速率降序排列。所有使用本插件的皮肤会共享同一份采集线程数据。

> 注：使用该插件需要**以管理员权限运行 Rainmeter**，否则所有进程速率将始终为 `0`。


## 选项

### [**通用 Measure 选项**](./README.md#%E9%80%9A%E7%94%A8-measure-%E9%80%89%E9%A1%B9)

　所有通用 Measure 选项均有效。其中 `UpdateDivider` 不影响采集线程的采集速度。

### [**Index**](./README.md#index)

　默认值：`Index=0`。指定进程排序后的第 N 个进程。其中速率以数值形式返回，进程名以字符串形式返回。

有效值包括：

* `Index=0` 或任何负数：返回所有进程的 TCP 速率总和与空字符串；

* `Index=1`、`Index=2`等等：返回第 N 个进程的 TCP 速率和进程名。

配置超过当前有数据的进程数量时，将返回数值 `0` 与空字符串。


## 例示

显示当前速率最高的进程名称与速率：

``` ini
[MeasureTopProcess]
Measure=Plugin
Plugin=NetworkMonitor
Index=1

[MeasureTopSpeed]
Measure=Calc
Formula=MeasureTopProcess
Substitute="k":"K"

[MeterTopProcess]
Meter=String
MeasureName=MeasureTopProcess
MeasureName2=MeasureTopSpeed
Text=%1: %2B/s
NumOfDecimals=0
AutoScale=1
```
