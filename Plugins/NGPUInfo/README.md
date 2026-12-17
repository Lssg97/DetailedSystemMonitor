# NGPUInfo 插件

　`Plugin=NGPUInfo` 可以建立一个独立的线程，在后台每隔 500 毫秒通过 NVML 与 NVAPI 两个接口采集多种显卡监控指标，并返回对应数值。该插件支持识别多个 NVIDIA GPU。


## 选项

### [**通用 Measure 选项**](./README.md#%E9%80%9A%E7%94%A8-measure-%E9%80%89%E9%A1%B9)

　所有通用 Measure 选项均有效。部分支持百分比显示的指标（如 `Usage` 与 `FanSpeed`），其 `MaxValue` 会自动设置为 `100`。

### [**Device**](./README.md#device)

　默认值：`Device=0`。指定要读取的 NVIDIA GPU 零基索引号。

有效值为：

* `Device=0`、`Device=1`等等：表示读取第几个 NVIDIA GPU 的信息。计算机上若还包含其它厂商 GPU 不会在本插件内参与排序。

配置任何负数值均等效于 `Device=0`。配置超过实际数量的索引号将返回数值 `-1`。

> 注：多显卡计算机中，NVML 与 NVAPI 的设备枚举顺序不能保证完全一致。若多卡数据异常，请反馈。

### [**InfoType**](./README.md#infotype)

　默认值：`InfoType=Temperature`。指定要读取的监控指标，不区分大小写。

有效值包括：

* `InfoType=Usage`：返回 GPU 使用率，单位百分比（%）；

* `InfoType=CoreClock`：返回核心频率，单位赫兹（Hz）；

* `InfoType=MemoryClock`：返回显存频率，单位赫兹（Hz）；

* `InfoType=MaxCoreClock`：返回最大核心频率，单位赫兹（Hz）；

* `InfoType=Temperature`：返回核心温度，单位摄氏度（℃）；

* `InfoType=MemoryTemperature`：返回显存温度，单位摄氏度（℃）；

* `InfoType=VramUsed`：返回已用显存量，单位字节（Byte）；

* `InfoType=VramTotal`：返回总显存量，单位字节（Byte）；

* `InfoType=FanSpeed`：返回风扇转速百分比，单位百分比（%）；

* `InfoType=FanSpeedRPM`：返回风扇每分转速，单位 RPM；

* `InfoType=Power`：返回当前功耗，单位瓦特（W）；

* `InfoType=PowerLimit`：返回功耗上限，单位瓦特（W）。

配置错误的指标时，插件会回退到 `InfoType=Temperature`，并在日志中记录一条错误信息。


## 例示

以下是一个全信息获取的例示皮肤：

``` ini
[Rainmeter]
Update=1000
DynamicWindowSize=1
SolidColor=15,15,20,245
AccurateText=1
BackgroundMode=2
SolidColor=0,0,0,255

[Variables]
Padding=14
RowGap=3
FontName=Microsoft YaHei

; ============================================================
; 标题
; ============================================================
[MeterTitle]
Meter=String
X=#Padding#
Y=#Padding#
FontFace=#FontName#
FontSize=14
FontColor=0,200,255,255
StringStyle=Bold
AntiAlias=1
Text=NGPUInfo 测试皮肤

[MeterSub]
Meter=String
X=#Padding#
Y=4R
FontFace=#FontName#
FontSize=9
FontColor=140,140,150,255
AntiAlias=1
Text=刷新: 1 秒 | 后台采集: 500 毫秒 | 核心指标 + 多卡 + 边界测试

; ============================================================
; 第一部分：核心指标（设备 0）
; ============================================================
[MeterCoreHeader]
Meter=String
X=#Padding#
Y=12R
FontFace=#FontName#
FontSize=11
FontColor=0,140,200,255
StringStyle=Bold
AntiAlias=1
Text=> 核心指标（设备 0）

; --- 使用率 ---
[MeasureUsage]
Measure=Plugin
Plugin=NGPUInfo
InfoType=Usage
Device=0
IfCondition=(MeasureUsage < 0)
IfTrueAction=[!SetOption MeterUsage FontColor "255,90,90,255"][!SetOption MeterUsage Text "使用率: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterUsage FontColor "0,200,255,255"][!SetOption MeterUsage Text "使用率: [MeasureUsage] %"]
IfConditionMode=1

[MeterUsage]
Meter=String
X=#Padding#
Y=6R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=使用率: ...

; --- 核心频率 ---
[MeasureCoreClock]
Measure=Plugin
Plugin=NGPUInfo
InfoType=CoreClock
Device=0

[CalcCoreClock]
Measure=Calc
Formula=Round(MeasureCoreClock / 1000000)

[MeasureCoreClock_Status]
Measure=Calc
Formula=MeasureCoreClock
IfCondition=(MeasureCoreClock < 0)
IfTrueAction=[!SetOption MeterCoreClock FontColor "255,90,90,255"][!SetOption MeterCoreClock Text "核心频率: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterCoreClock FontColor "0,200,255,255"][!SetOption MeterCoreClock Text "核心频率: [CalcCoreClock] MHz"]
IfConditionMode=1

[MeterCoreClock]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=核心频率: ...

; --- 显存频率 ---
[MeasureMemoryClock]
Measure=Plugin
Plugin=NGPUInfo
InfoType=MemoryClock
Device=0

[CalcMemoryClock]
Measure=Calc
Formula=Round(MeasureMemoryClock / 1000000)

[MeasureMemoryClock_Status]
Measure=Calc
Formula=MeasureMemoryClock
IfCondition=(MeasureMemoryClock < 0)
IfTrueAction=[!SetOption MeterMemoryClock FontColor "255,90,90,255"][!SetOption MeterMemoryClock Text "显存频率: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterMemoryClock FontColor "0,200,255,255"][!SetOption MeterMemoryClock Text "显存频率: [CalcMemoryClock] MHz"]
IfConditionMode=1

[MeterMemoryClock]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=显存频率: ...

; --- 最大核心频率 ---
[MeasureMaxCoreClock]
Measure=Plugin
Plugin=NGPUInfo
InfoType=MaxCoreClock
Device=0

[CalcMaxCoreClock]
Measure=Calc
Formula=Round(MeasureMaxCoreClock / 1000000)

[MeasureMaxCoreClock_Status]
Measure=Calc
Formula=MeasureMaxCoreClock
IfCondition=(MeasureMaxCoreClock < 0)
IfTrueAction=[!SetOption MeterMaxCoreClock FontColor "255,90,90,255"][!SetOption MeterMaxCoreClock Text "最大核心频率: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterMaxCoreClock FontColor "0,200,255,255"][!SetOption MeterMaxCoreClock Text "最大核心频率: [CalcMaxCoreClock] MHz"]
IfConditionMode=1

[MeterMaxCoreClock]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=最大核心频率: ...

; --- 核心温度 ---
[MeasureTemperature]
Measure=Plugin
Plugin=NGPUInfo
InfoType=Temperature
Device=0
IfCondition=(MeasureTemperature < 0)
IfTrueAction=[!SetOption MeterTemperature FontColor "255,90,90,255"][!SetOption MeterTemperature Text "核心温度: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterTemperature FontColor "0,200,255,255"][!SetOption MeterTemperature Text "核心温度: [MeasureTemperature] ℃"]
IfConditionMode=1

[MeterTemperature]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=核心温度: ...

; --- 显存温度 ---
[MeasureMemoryTemperature]
Measure=Plugin
Plugin=NGPUInfo
InfoType=MemoryTemperature
Device=0
IfCondition=(MeasureMemoryTemperature < 0)
IfTrueAction=[!SetOption MeterMemoryTemperature FontColor "255,180,0,255"][!SetOption MeterMemoryTemperature Text "显存温度: 不可用 (-1，正常现象)"]
IfFalseAction=[!SetOption MeterMemoryTemperature FontColor "0,200,255,255"][!SetOption MeterMemoryTemperature Text "显存温度: [MeasureMemoryTemperature] ℃"]
IfConditionMode=1

[MeterMemoryTemperature]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=显存温度: ...

; --- 已用显存 ---
[MeasureVramUsed]
Measure=Plugin
Plugin=NGPUInfo
InfoType=VramUsed
Device=0

[CalcVramUsed]
Measure=Calc
Formula=Round(MeasureVramUsed / 1048576)

[MeasureVramUsed_Status]
Measure=Calc
Formula=MeasureVramUsed
IfCondition=(MeasureVramUsed < 0)
IfTrueAction=[!SetOption MeterVramUsed FontColor "255,90,90,255"][!SetOption MeterVramUsed Text "已用显存: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterVramUsed FontColor "0,200,255,255"][!SetOption MeterVramUsed Text "已用显存: [CalcVramUsed] MB"]
IfConditionMode=1

[MeterVramUsed]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=已用显存: ...

; --- 显存总量 ---
[MeasureVramTotal]
Measure=Plugin
Plugin=NGPUInfo
InfoType=VramTotal
Device=0

[CalcVramTotal]
Measure=Calc
Formula=Round(MeasureVramTotal / 1048576)

[MeasureVramTotal_Status]
Measure=Calc
Formula=MeasureVramTotal
IfCondition=(MeasureVramTotal < 0)
IfTrueAction=[!SetOption MeterVramTotal FontColor "255,90,90,255"][!SetOption MeterVramTotal Text "显存总量: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterVramTotal FontColor "0,200,255,255"][!SetOption MeterVramTotal Text "显存总量: [CalcVramTotal] MB"]
IfConditionMode=1

[MeterVramTotal]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=显存总量: ...

; --- 风扇转速 % ---
[MeasureFanSpeed]
Measure=Plugin
Plugin=NGPUInfo
InfoType=FanSpeed
Device=0
IfCondition=(MeasureFanSpeed < 0)
IfTrueAction=[!SetOption MeterFanSpeed FontColor "255,180,0,255"][!SetOption MeterFanSpeed Text "风扇转速: 不可用 (-1，可能由 EC 控制)"]
IfFalseAction=[!SetOption MeterFanSpeed FontColor "0,200,255,255"][!SetOption MeterFanSpeed Text "风扇转速: [MeasureFanSpeed] %"]
IfConditionMode=1

[MeterFanSpeed]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=风扇转速: ...

; --- 风扇转速 RPM ---
[MeasureFanSpeedRPM]
Measure=Plugin
Plugin=NGPUInfo
InfoType=FanSpeedRPM
Device=0
IfCondition=(MeasureFanSpeedRPM < 0)
IfTrueAction=[!SetOption MeterFanSpeedRPM FontColor "255,180,0,255"][!SetOption MeterFanSpeedRPM Text "风扇转速 (RPM): 不可用 (-1)"]
IfFalseAction=[!SetOption MeterFanSpeedRPM FontColor "0,200,255,255"][!SetOption MeterFanSpeedRPM Text "风扇转速 (RPM): [MeasureFanSpeedRPM] RPM"]
IfConditionMode=1

[MeterFanSpeedRPM]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=风扇转速 (RPM): ...

; --- 当前功耗 ---
[MeasurePower]
Measure=Plugin
Plugin=NGPUInfo
InfoType=Power
Device=0

[CalcPower]
Measure=Calc
Formula=Round(MeasurePower * 10) / 10

[MeasurePower_Status]
Measure=Calc
Formula=MeasurePower
IfCondition=(MeasurePower < 0)
IfTrueAction=[!SetOption MeterPower FontColor "255,90,90,255"][!SetOption MeterPower Text "当前功耗: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterPower FontColor "0,200,255,255"][!SetOption MeterPower Text "当前功耗: [CalcPower] W"]
IfConditionMode=1

[MeterPower]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=当前功耗: ...

; --- 功耗上限 ---
[MeasurePowerLimit]
Measure=Plugin
Plugin=NGPUInfo
InfoType=PowerLimit
Device=0

[CalcPowerLimit]
Measure=Calc
Formula=Round(MeasurePowerLimit * 10) / 10

[MeasurePowerLimit_Status]
Measure=Calc
Formula=MeasurePowerLimit
IfCondition=(MeasurePowerLimit < 0)
IfTrueAction=[!SetOption MeterPowerLimit FontColor "255,90,90,255"][!SetOption MeterPowerLimit Text "功耗上限: 不可用 (-1)"]
IfFalseAction=[!SetOption MeterPowerLimit FontColor "0,200,255,255"][!SetOption MeterPowerLimit Text "功耗上限: [CalcPowerLimit] W"]
IfConditionMode=1

[MeterPowerLimit]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=功耗上限: ...

; ============================================================
; 第二部分：多 GPU 测试
; ============================================================
[MeterMultiHeader]
Meter=String
X=#Padding#
Y=12R
FontFace=#FontName#
FontSize=11
FontColor=0,140,200,255
StringStyle=Bold
AntiAlias=1
Text=> 多 GPU 测试

[MeasureTempDev1]
Measure=Plugin
Plugin=NGPUInfo
InfoType=Temperature
Device=1
IfCondition=(MeasureTempDev1 < 0)
IfTrueAction=[!SetOption MeterTempDev1 FontColor "140,140,150,255"][!SetOption MeterTempDev1 Text "设备 1 温度: 未检测到设备（单卡正常）"]
IfFalseAction=[!SetOption MeterTempDev1 FontColor "0,200,255,255"][!SetOption MeterTempDev1 Text "设备 1 温度: [MeasureTempDev1] ℃"]
IfConditionMode=1

[MeterTempDev1]
Meter=String
X=#Padding#
Y=6R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=设备 1 温度: ...

[MeasureTempDev2]
Measure=Plugin
Plugin=NGPUInfo
InfoType=Temperature
Device=2
IfCondition=(MeasureTempDev2 < 0)
IfTrueAction=[!SetOption MeterTempDev2 FontColor "140,140,150,255"][!SetOption MeterTempDev2 Text "设备 2 温度: 未检测到设备（单卡正常）"]
IfFalseAction=[!SetOption MeterTempDev2 FontColor "0,200,255,255"][!SetOption MeterTempDev2 Text "设备 2 温度: [MeasureTempDev2] ℃"]
IfConditionMode=1

[MeterTempDev2]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=设备 2 温度: ...

; ============================================================
; 第三部分：边界与异常测试
; ============================================================
[MeterEdgeHeader]
Meter=String
X=#Padding#
Y=12R
FontFace=#FontName#
FontSize=11
FontColor=0,140,200,255
StringStyle=Bold
AntiAlias=1
Text=> 边界与异常测试

[MeasureTempDev99]
Measure=Plugin
Plugin=NGPUInfo
InfoType=Temperature
Device=99
IfCondition=(MeasureTempDev99 >= 0)
IfTrueAction=[!SetOption MeterTempDev99 FontColor "255,90,90,255"][!SetOption MeterTempDev99 Text "越界设备 (Device=99): [MeasureTempDev99] ℃ [BUG 应返回 -1]"]
IfFalseAction=[!SetOption MeterTempDev99 FontColor "0,200,255,255"][!SetOption MeterTempDev99 Text "越界设备 (Device=99): [MeasureTempDev99]（越界保护正常 [OK]）"]
IfConditionMode=1

[MeterTempDev99]
Meter=String
X=#Padding#
Y=6R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=越界设备: ...

[MeasureBogus]
Measure=Plugin
Plugin=NGPUInfo
InfoType=BogusMetric
Device=0
IfCondition=(MeasureBogus >= 0)
IfTrueAction=[!SetOption MeterBogus FontColor "0,200,255,255"][!SetOption MeterBogus Text "非法指标名 (BogusMetric): [MeasureBogus] ℃ [OK 回退成功]"]
IfFalseAction=[!SetOption MeterBogus FontColor "255,90,90,255"][!SetOption MeterBogus Text "非法指标名 (BogusMetric): [MeasureBogus] [BUG 回退未生效]"]
IfConditionMode=1

[MeterBogus]
Meter=String
X=#Padding#
Y=#RowGap#R
FontFace=#FontName#
FontSize=10
AntiAlias=1
DynamicVariables=1
Text=非法指标名: ...
```
