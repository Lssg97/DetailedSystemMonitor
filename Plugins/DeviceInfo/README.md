# DeviceInfo 插件

　`Plugin=DeviceInfo` 从计算机设备管理器中获取部分信息。包括各类别下包含的设备数量、设备描述和驱动程序关键字。对于显示适配器类设备，还可以查询其本地唯一标识符。指定类别后设备数量将始终通过数值形式返回，其他信息根据配置由字符串值返回。

　该插件对设备信息的访问是只读的，设备枚举过程在每个使用该插件的皮肤初始化时仅会执行一次，且互相不共享缓存。这意味着皮肤加载后不会追踪新连接的设备，需要手动刷新缓存。


## 选项

### [**通用 Measure 选项**](./README.md#%E9%80%9A%E7%94%A8-measure-%E9%80%89%E9%A1%B9)

　所有通用 Measure 选项均有效。

### [**Class**](./README.md#class)

　无默认值。指定设备类名，大小写不敏感。未设置或输入无效时返回数值 `0` 和空字符串。

常见的设备类别如：

* `Class=Processor`：返回 "处理器" 类别下的信息；

* `Class=Display`：返回 "显示适配器" 类别下的信息；

* `Class=Net`：返回 "网络适配器" 类别下的信息。

完整的类名列表可见 Microsoft 公开的 "[系统定义的设备设置类可供供应商使用](https://learn.microsoft.com/en-us/windows-hardware/drivers/install/system-defined-device-setup-classes-available-to-vendors)"。

### [**DeviceDesc**](./README.md#devicedesc)

　默认值：`DeviceDesc=1`。指定该类别下的第 **N** 个设备。有效值是正整数，范围不超过该类别下的总设备数量。其他无效值则会让插件返回空字符串。

> 注：设备排序通常按设备描述名称排序，和设备管理器中展示的顺序一致。唯一例外的是 "显示适配器" 类设备，在这里非虚拟显卡会排在前面。

### [**Type**](./README.md#type)

　默认值：`Type=DescName`。指定要查询的信息。

有效值包括：

* `Type=DescName`：返回设备描述名称；

* `Type=DriveKey`：返回驱动程序关键字，格式类似 `{4d36e968-e325-11ce-bfc1-08002be10318}\0000`。没有此值的虚拟设备将返回空字符串；

* `Type=AdapterLuid`：返回该物理显卡的本地唯一标识符（LUID），格式类似 `luid_0xHHHHHHHH_0xLLLLLLLL`。仅当 `Class=Display` 时有效，其它类别或没有此值的虚拟设备将返回空字符串。

输入其它任何无效值都会回退到 `Type=DescName`


## 插件指令

### [**Update**](./README.md#update)

　如果不想重新加载皮肤，可以使用此指令让插件重新枚举所有设备并刷新缓存数据。

如：`LeftMouseUpAction=!CommandMeasure "MeasureName" "Update"`

> 注：该指令最小刷新间隔限制 1 秒。1 秒内重复触发会被忽略，并向 Rainmeter 写入一条警告日志。刷新后设备顺序可能变化，依赖 DeviceDesc 索引的 Measure 可能需要重新确认。


## 调用函数()

　您可以在皮肤中通过 "内联" 方式使用本插件。将任意使用本插件的 Plugin Measure 作为节变量 `[SectionVariable]` 调用，插件返回的值将替换使用它的内联节变量。任何允许使用节变量的地方都可以使用，包括 Measure、Meter 几乎所有的选项和 Bang 指令中。它们会在皮肤加载或包含它们的 Measure 或 Meter 每次更新时解析。和其它节变量一样，任何包含它们的 Measure 或 Meter 都必须使用 `DynamicVariables=1`。

### [**ClassName(N)**](./README.md#classnamen)

　返回第 **N** 个设备类别的名称。**N** 的有效值是正整数，从 `1` 开始。范围不超过此电脑设备管理器中所有类别的数量。其他无效值则会让返回空字符串。

如使用 String Meter 列出系统中前三个设备类别信息：

``` ini
Text=[&MeasureName:ClassName(1)] / [&MeasureName:ClassName(2)] / [&MeasureName:ClassName(3)]
DynamicVariables=1
```

### [**ClassCount(N)**](./README.md#classcountn)

　返回第 **N** 个设备类别中的设备数量。**N** 的有效值是正整数，从 `1` 开始。范围不超过此电脑设备管理器中所有类别的数量。其他无效值则会让返回空字符串，不会返回 `"0"`。

如使用 String Meter 展示第一个设备类别下的设备数量：

``` ini
Text=[&MeasureName:ClassName(1)]：[&MeasureName:ClassCount(1)] 个
DynamicVariables=1
```


## 例示

获取显卡名称：

``` ini
[MeasureGPUName]
Measure=Plugin
Plugin=DeviceInfo
Class=Display
DeviceDesc=1
Type=DescName
Substitute="tm":"TM","(R)":"[\xAE]","(TM)":"[\x2122]","[R]":"[\xAE]","[TM]":"[\x2122]"
```

获取显卡 LUID 低 32 位值：

``` ini
[MeasureGPUAdapter]
Measure=Plugin
Plugin=DeviceInfo
Class=Display
DeviceDesc=1
Type=AdapterLuid
RegExpSubstitute=1
Substitute="^(.{16})(.{10})(.*)$":"\2"
```
