# 更新笔记



#### 2026 年 12 月 24 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　弃用 `AMDPlugin` 插件，转而使用 `AGPUInfo` 插件。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了 GPU 引擎信息在部分计算机上的对齐显示问题。


#### 2026 年 12 月 17 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　弃用 `NvidiaGPU` 插件，转而使用 `NGPUInfo` 插件。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　移除 r210726 更新中的温度补充方案。


#### 2026 年 12 月 4 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　根据 Microsoft 官方给出的 `DXGK_ENGINE_TYPE` 对 GPU 引擎重新分类，包含了更全面的 GPU 引擎信息（仅脚本实现，原生方式保持原状）。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了 GPU 引擎最大占用进程监测的一个隐形错误：若 PID 没能成功匹配进程名，会显示错误的信息（仅脚本实现，原生方式未修复）。


#### 2026 年 12 月 1 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加对区分性能核心和能效核心的现代 CPU 的识别。包括对更多逻辑核心数量可能性的识别，及突出显示能效核心。


#### 2026 年 11 月 28 日

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　不再通过 `CoreTemp` 插件监测 AMD 核显温度。


#### 2026 年 11 月 26 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　CPU 温度监控插件替换为 `PawnTemp` ，支持对 AMD CPU 温度的监测（17h+ 已通过验证测试，0F-16h 未测试）。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　通过 Build 号进行更精细的系统版本识别。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化核心显卡和独立显卡的正则表达分类逻辑。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　更新了 `DeviceInfo` 插件，令皮肤以更优雅的方式获取显卡 LUID。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　更新 `NvidiaGPU` 插件的 nvapi 到 560 版本。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了当电脑同时拥有 AMD 核心显卡和独立显卡时独立显卡被隐藏的问题。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　因 `CPUTemp` 插件使用的 WinRing0x64 驱动频繁报高危漏洞，弃用该插件。新插件使用的 PawnIO 驱动有系统要求，因此停止对 Windows<sup>&reg;</sup> 10 1809 以前版本的操作系统及所有 32 位操作系统提供 CPU 温度监测。


#### 2026 年 11 月 11 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　新增对 12 代以后 Intel CPU 能效核的识别（仅测试，依赖 Sysinternals 工具集中的 Coreinfo.exe）。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　引入 GPU 专项优化 Lua 脚本，大幅提升皮肤性能。


> ### 以下为 Version 4.0 以前的公开版本更新笔记


#### 2026 年 9 月 3 日 - Version 3.5
> 基于 Rainmeter 4.5.1 r3540

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　增加对服务器版操作系统的识别。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化了广域网 IP 的获取稳定性。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了部分计算机 CPU 频率识别不准的问题。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了核显 GPU 型号的一个翻译问题。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了更新链接。


#### 2023 年 12 月 21 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　最大可以识别到 20 逻辑核心的 CPU。


#### 2022 年 12 月 5 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　新增最大网速占用进程显示（仅有 TCP 协议）。插件来自 <https://tieba.baidu.com/p/7750895623>。感谢插件作者奴家可是贤狼。


#### 2022 年 4 月 1 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化了一下下 NVIDIA GPU 温度的捕获方案？


#### 2022 年 2 月 27 日 - Version 3.4.b
> 基于 Rainmeter 4.5.1 r3540

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了 Windows<sup>&reg;</sup> 10 计算机识别系统失败的问题。


#### 2022 年 2 月 24 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　可隐藏更新提示。


#### 2022 年 2 月 22 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　右上角新增设置按钮。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　恢复皮肤动态长度模式。


#### 2022 年 2 月 20 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　增加对 Microsoft Windows<sup>&reg;</sup> 11 的识别。


#### 2022 年 1 月 2 日

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了一个翻译错误。


#### 2021 年 9 月 12 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　针对 Rainmeter 4.5.1 做适配性更新。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了集成显卡 GPU 详细信息错误的问题。


#### 2021 年 8 月 19 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　无法准确获取显卡信息时会隐藏全部 GPU 监测部分。


#### 2021 年 8 月 5 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　新增华氏温度显示方式。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　增加对教育版操作系统的识别。


#### 2021 年 7 月 26 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　为无法从 `NvidiaGPU` 插件获取温度的计算机补充一个捕获温度的方案。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化系统图标显示。


#### 2021 年 7 月 21 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　进程最大占用图标化。

<sub><img src="https://img.shields.io/badge/-Changed-green?style=plastic" alt="Changed" align="top" height="20" /></sub>　　Optimize English translation.


#### 2021 年 7 月 12 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　拆分翻译文本和配置参数。


#### 2021 年 7 月 11 日 - Version 3.4.a
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-Added-blue?style=plastic" alt="Added" align="top" height="20" /></sub>　Localization for English (temporary).


#### 2021 年 6 月 29 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化直连公网计算机的局域网 IP 显示效果。


#### 2021 年 6 月 25 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化无分页文件计算机，及仅有系统盘分区计算机的显示效果。


#### 2021 年 6 月 24 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　增加对非 "C:\" 系统盘的识别。


#### 2021 年 6 月 9 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化硬件使用率的警告颜色。


#### 2021 年 6 月 2 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化 IP 地址显示。


#### 2021 年 6 月 1 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化系统图标显示。


#### 2021 年 5 月 12 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　网卡信息不再显示 isatap 信息。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　改进对显卡的识别（Issue #4）。


#### 2021 年 4 月 16 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　针对使用 Windows<sup>&reg;</sup> 7 系统和 AMD 独立显卡的计算机增加了 GPU 使用率及显存信息的监测。


#### 2021 年 4 月 14 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　弃用 `AMDTemperature` 插件，转而使用 `AMDPlugin` 插件。


#### 2021 年 4 月 13 日

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了 Intel 核显温度始终为红色的问题。


#### 2021 年 2 月 16 日 - Version 3.3
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　新增隐藏广域网 IP 功能，点击广域网 IP 地址即可在显示和隐藏状态间切换；增加了默认显示 IP 设置变量，以确定皮肤刷新后的初始显示效果。


#### 2020 年 11 月 28 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　使用 `DeviceInfo` 插件获取显卡相关信息，放弃使用遍历注册表的方案，显卡识别成功率会有大幅提高。插件目前未公开。感谢插件的作者 a1091817957。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　皮肤更新检测地址从 Github 迁移到 Gitee，提高国内用户检测成功率。


#### 2020 年 10 月 5 日

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了显卡详细使用情况中已关闭进程的残留问题。


#### 2020 年 9 月 23 日

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了网卡设备信息重复显示的错误。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　删除变量 TempType。


#### 2020 年 9 月 22 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　针对 Intel 平台计算机，舍弃使用 `CoreTemp` 插件，转而使用 `CPUTemp` 插件。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　针对 Intel 平台计算机，删除对句柄数的监测。


#### 2020 年 9 月 4 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了对 CPU 温度的监测（测试，仅适用于 Intel 平台计算机）。插件来自 <https://tieba.baidu.com/p/6855002141>。感谢插件的作者 DeadUniverse。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　CPU 图标、GPU 图标可以展示出相关平台类型。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　限制了用户名的长度。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　变更了广域网 IP 监测网站。


#### 2020 年 8 月 5 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　使用系统环境变量捕获 CPU 逻辑核心数。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　监测磁盘驱动器类型，不再展示非本地磁盘（如网络磁盘）。


#### 2020 年 8 月 2 日 - Version 3.2
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了 WiFi 图标无法切换信号强度的错误。


#### 2020 年 7 月 31 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重绘所有图标。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　改进部分图标标签名称。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了变更编码方式后部分字符无法显示的错误。


#### 2020 年 7 月 15 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了皮肤更新监测。


#### 2020 年 7 月 11 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化了非 Windows<sup>&reg;</sup> 10 系统 NVIDIA 显卡计算机中 GPU 监控的 UI 间距。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　当笔记本电脑外接电源且电池满电状态下，电池监控中显示 "已充满"。


#### 2020 年 7 月 9 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　将 GPU 引擎使用情况展示在 GPU Bar 上，感谢贴吧用户 mzflh 提供的配色方案。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　皮肤配置文件编码方式改为 `GB2312`，压缩配置文件大小。


#### 2020 年 7 月 2 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　尝试性使用继承节点管理皮肤信息元素和 Bar 元素，压缩配置文件大小。


#### 2020 年 6 月 27 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 NVIDIA GPU CUDA 引擎的监测。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　修改了部分 GPU 引擎的名称。


#### 2020 年 6 月 9 日 - Version 3.1
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　无法获取 DNS 地址时显示为 "N/A"。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　尝试性使用组节点管理那些非 Windows<sup>&reg;</sup> 10 专属的皮肤节点，压缩配置文件大小。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了存在小数缩放倍数时，硬盘监控模块整体上移的错误。


#### 2020 年 5 月 26 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　移动了 I/O 速度的位置，微调 UI 界面。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重绘 CPU、显存图标。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了网卡信息在某些情况下突然消失的错误。


#### 2020 年 5 月 20 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了显示时间设置变量，用户可自主选择是否在皮肤中显示时间。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　添加了信息标签。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　缩减 IP 地址最大显示长度。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化广域网 IP 的归属地信息刷新方式。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重绘硬盘、线程图标。


#### 2020 年 5 月 8 日 - Version 3.0.b
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　调整了整体缩放设置变量顺序。


#### 2020 年 5 月 7 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了电池监测。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了广域网 IP 归属地监测突然失效的问题。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了单网卡计算机上，网卡信息与 CPU 相关信息间空隙较大的问题。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　取消了最大占用进程中的首字母大写，避免出现 "Qq" 这种看起来很蠢的情况……


#### 2020 年 5 月 6 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重做 GPU UI 部分。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　只有 Intel 核显的计算机会默认显示 CPU 温度。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　删除了虚拟内存显示方式和硬盘类型设置变量。


#### 2020 年 5 月 4 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了网卡信息监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 CPU 句柄数监测。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重做 CPU UI 部分。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　改进 CPU 逻辑核心数量的自动监测方式，修复了 CPU 逻辑核心数量自动监测报警的问题


#### 2020 年 4 月 30 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 DNS 服务器的监测。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重做网络 UI 部分。


#### 2020 年 4 月 28 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了系统位数显示。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　重新增加了登陆时长中的天数。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重做系统 UI 部分。


#### 2020 年 4 月 22 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重做存储 UI 部分。

#### 2020 年 4 月 19 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重做内存 UI 部分。

#### 2020 年 4 月 16 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了本地时间。


#### 2020 年 4 月 10 日 - Version 3.0.a
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了点击局域网 IP 进入网关。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　局域网 IP 监测方式交由插件负责。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　系统名称中，"专业工作站版" 中文化。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了广域网 IP 的归属地信息与广域网 IP 匹配不同步的问题。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　不再显示显卡的 luid 信息。


#### 2020 年 4 月 8 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了显示广域网 IP 的归属地。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　删除了登陆时长中的天数，将天数累加到小时。


#### 2020 年 3 月 26 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　虚拟内存为分页文件模式时，调整文字 "虚拟内存" 为 "分页文件"。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　删除了所有颜色配置中的透明度值。


#### 2020 年 2 月 22 日

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了广域网 IP 监测突然失效的问题。


#### 2020 年 2 月 11 日

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　将 CPU 频率监测由基频更改为实时频率。


#### 2020 年 2 月 6 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了对 GPU 专用显存的监测。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　为了长期维护该皮肤，避免字体版权问题，将皮肤字体由 "微软雅黑" 改为 "思源黑体" 


> ### 以下为 Version 3.0 以前的公开版本更新笔记


#### 2020 年 4 月 7 日

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 CPU 温度检测，由配置变量 "TempType" 决定显示 GPU 温度还是 CPU 温度。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　提高了对显卡设备识别的成功度。


#### 2020 年 2 月 22 日

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了广域网 IP 监测突然失效的问题。


#### 2020 年 1 月 3 日 - Version 2.99
> 基于 Rainmeter 4.3 r3266

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了皮肤整体的自动缩放的功能（Zoom）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了更详细的 GPU 引擎使用情况的报告（鼠标移动至 "GPU 1" 或者 "GPU 2" 图标上查看）。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　加入了对逻辑 6 核心 CPU 的自动检测。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　提高了对显卡设备识别的成功度。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　GPU 占用最大进程由 PID 改为显示名称。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　系统名称中，"家庭版" 中文化。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　皮肤 UI 细节调整。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了部分机型虚拟内存在分页文件模式下大小显示负数的错误。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复了核、独双显卡机型，显卡切换后才进行数据刷新的错误。


#### 2019 年 3 月 17 日 - Version 2.95
> 基于 Rainmeter 4.2 r3043

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了虚拟内存显示类型配置（Default 为系统默认方式，Real 为分页文件）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了对 CPU 逻辑核心数量和显卡类别的全自动监控。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　用户存储部分可检测的分区名到 "Z:\" 。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　系统名称中，"旗舰版"、"专业版" 中文化。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　用户名称中，"管理员"、"访客" 中文化。

<sub><img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="20" /></sub>　　删除了 CPU 逻辑核心数量、显卡类型的配置。


#### 2019 年 2 月 17 日 - Version 2.9

> 基于 Rainmeter 4.2 r3043

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了网速监测类型配置（"Bandwidth" 显示带宽 bps，"Speed" 显示实时传输速度 B/s）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 CPU 逻辑核心数量配置（该配置请务必修改为自己设备的 CPU 逻辑核心数量！如双核四线程就改为 "4" 。目前有效值只有 1，2，4，8，12，16）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了显卡类型配置（该配置请务必修改为自己电脑拥有的显卡版本，这是能否成功显示 GPU 温度的关键配置！电脑若有双显卡均要填写，按顺序先集显后独显，用英文逗号分隔。有效值包括 "Intel"、"AMD"、"NVIDIA"。如笔记本电脑有集显和 N 卡独显，就请改为：`GPUType=Intel,NVIDIA`）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了硬盘类型配置（决定存储部分显示的图片。有效值为 "SSD"、"HDD"）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 GPU 使用率监测（正常使用的前提是系统版本必须是 Windows<sup>&reg;</sup> 10 1709 版本及以上，如果不是，本部分内容皮肤会自动隐藏不进行监测。详细内容请转 <https://bbs.rainmeter.cn/thread-274340-1-1.html>）。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 CPU 线程数监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 CPU 以外其余部件最大占用进程的监测。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　整合原来 A 卡、N 卡两个皮肤为一个文件，实现皮肤半自动化。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　CPU 频率监控方式变更为利用 `UsageMonitor` 插件，并将单位 "MHz" 改为 "GHz"。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　CPU 逻辑核心的布局方式更改为双列。缩短皮肤整体长度，适应低分屏。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　提高 GPU 名称捕获成功性，提高皮肤移植性。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　将虚拟内存的监测由 "提交" 改为 "分页文件"。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　存储的显示方式分割为系统存储（C 盘）和用户存储（D、E、F……）两部分。用户存储部分是除 C 盘外其余所有盘的大小总和，只监测到 H 盘。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　皮肤 UI 位置的细小调整。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　优化配置文件，使其结构清晰明确。


#### 2018 年 11 月 11 日 - Version 2.6
> 基于 Rainmeter 4.2 r3004

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了当前计算机的登录用户及登录时长的监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　N 卡版本增加了显卡型号监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 HDD 硬盘类型标识。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　重绘所有图片 UI。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　更换了广域网 IP 的监测网址，修复了因原网页改版导致的正则表达匹配失效的问题。


#### 2018 年 3 月 3 日 - Version 2.0
> 基于 Rainmeter 3.3.3 r2744

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　根据使用的新插件，将皮肤分为 N 卡版本和 A 卡版本。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　A 卡版本增加了显卡型号监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　N 卡版本增加了显卡使用率监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　N 卡版本中将 CPU 逻辑核心数增加到 8 核心。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了对硬盘读写和 C 盘容量的监测。

<sub><img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="20" /></sub>　　增加了 SSD 硬盘类型标识。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　调整各监测项目的排列顺序使其看起来更加合理一些。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　微调布局，防止 UI 各元素相互叠加覆盖。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　调整部分检测不到数据的值从 "0" 变为 "N/A" 。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　CPU 使用率，显卡温度等数值过大时自动变为红色加以警示。

<sub><img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="20" /></sub>　　补充皮肤配置文件注释。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复不能显示 GPU 温度的问题。对 N 卡和 A 卡重选显卡温度监控插件，A 卡插件来自 <https://tieba.baidu.com/p/2221203992>，N 卡插件来自 <https://tieba.baidu.com/p/3242119308>。感谢两个插件的作者 z100s 和 IZZZZZI。

<sub><img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="20" /></sub>　　修复带有无线网卡的双网卡机型单独使用无线局域网络时，本地 IP 显示本地回环 "127.0.0.1" 的问题。


#### 2017 年 5 月 6 日 - Version 1.1 ???
> 基于 Rainmeter 3.3.3 r2744

完全不记得改动了什么……

