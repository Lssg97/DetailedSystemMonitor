# 更新笔记



#### 2026年12月5日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修改了“DeviceInfo”插件对“Display”设备的排序方式，以修复拥有较多虚拟显卡的电脑可能无法正常识别显卡的问题。


#### 2026年12月4日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　根据 Microsoft 官方给出的“DXGK_ENGINE_TYPE”对 GPU 引擎重新分类，包含了更全面的 GPU 引擎信息（仅脚本实现，原生方式保持原状）。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了 GPU 引擎最大占用进程监测的一个隐形错误：若 PID 没能成功匹配进程名，会显示错误的信息（仅脚本实现，原生方式未修复）。


#### 2026年12月1日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加对区分性能核心和能效核心的现代 CPU 的识别。包括对更多逻辑核心数量可能性的识别，及突出显示能效核心）。


#### 2026年11月28日

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　不再通过“CoreTemp”插件监测 AMD 核显温度。


#### 2026年11月26日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　CPU 温度监控插件替换为“PawnTemp”，支持对 AMD CPU 温度的监测（17h+ 已通过验证测试，0F-16h 未测试）。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　通过 Build 号进行更精细的系统版本识别。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化核心显卡和独立显卡的正则表达分类逻辑。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　更新了“DeviceInfo”插件，令皮肤以更优雅的方式获取显卡 LUID。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　更新“NvidiaGPU”插件的 nvapi 到 560 版本。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了当电脑同时拥有 AMD 核心显卡和独立显卡时独立显卡被隐藏的问题。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　因“CPUTemp”插件使用的“WinRing0x64”驱动频繁报高危漏洞，弃用该插件。新插件使用的“PawnIO”驱动有系统要求，因此停止对 Windows&reg 10 1809 以前版本的操作系统及所有 32 位操作系统提供 CPU 温度监测。


#### 2026年11月11日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　新增对 12 代以后 Intel CPU 能效核的识别（仅测试，依赖 Sysinternals 工具集中的 Coreinfo.exe）。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　引入 GPU 专项优化 Lua 脚本，大幅提升皮肤性能。


> ### 以下为 Version 4.0 以前的公开版本更新笔记


#### 2026年9月3日 - Version 3.5
> 基于Rainmeter 4.5.1 r3540

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　增加对服务器版操作系统的识别。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化了“广域网 IP”的获取稳定性。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了部分计算机 CPU 频率识别不准的问题。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了核显“GPU 型号”的一个翻译问题。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了更新链接。


#### 2023年12月21日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　最大可以识别到 20 逻辑核心的 CPU。


#### 2022年12月5日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　新增最大网速占用进程显示（仅有 TCP 协议）。插件来自 <https://tieba.baidu.com/p/7750895623>。感谢插件作者奴家可是贤狼。


#### 2022年4月1日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化了一下下“NVIDIA GPU 温度”的捕获方案（？）


#### 2022年2月27日 - Version 3.4.b
> 基于Rainmeter 4.5.1 r3540

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了 Windows&reg; 10 计算机识别系统失败的问题。


#### 2022年2月24日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　可隐藏更新提示。


#### 2022年2月22日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　右上角新增“设置”按钮。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　恢复皮肤动态长度模式。


#### 2022年2月20日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　增加对 Microsoft Windows&reg; 11 的识别。


#### 2022年1月2日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了一个翻译错误。


#### 2021年9月12日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　针对 Rainmeter 4.5.1 做适配性更新。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了集成显卡“GPU 详细信息”错误的问题。


#### 2021年8月19日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　无法准确获取显卡信息时会隐藏全部“GPU 监测“部分。


#### 2021年8月5日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　新增华氏温度显示方式。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　增加对“教育版”操作系统的识别。


#### 2021年7月26日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　为无法从“NvidiaGPU”插件获取温度的计算机补充一个捕获温度的方案。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化“系统图标”显示。


#### 2021年7月21日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“进程最大占用”图标化。

<img src="https://img.shields.io/badge/-Changed-green?style=plastic" alt="Changed" align="top" height="24" />　　Optimize English translation.


#### 2021年7月12日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　拆分翻译文本和配置参数。


#### 2021年7月11日 - Version 3.4.a
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-Added-blue?style=plastic" alt="Added" align="top" height="24" />　Localization for English (temporary).


#### 2021年6月29日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化直连公网计算机的“局域网 IP”显示效果。


#### 2021年6月25日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化无分页文件计算机，及仅有系统盘分区计算机的显示效果。


#### 2021年6月24日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　增加对非“C:\”系统盘的识别。


#### 2021年6月9日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化硬件使用率的警告颜色。


#### 2021年6月2日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化“IP 地址”显示。


#### 2021年6月1日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化“系统图标”显示。


#### 2021年5月12日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“网卡信息”不再显示“isatap”信息。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　改进对显卡的识别（Issue #4）。


#### 2021年4月16日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　针对使用 Windows&reg; 7 系统和 AMD 独立显卡的计算机增加了“GPU 使用率”及“显存”信息的监测。


#### 2021年4月14日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　弃用“AMDTemperature”插件，转而使用“AMDPlugin”插件。


#### 2021年4月13日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“Intel 核显温度”始终为红色的问题。


#### 2021年2月16日 - Version 3.3
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　新增“隐藏广域网 IP”功能，点击“广域网 IP地址”即可在显示和隐藏状态间切换；增加了“默认显示 IP”设置变量，以确定皮肤刷新后的初始显示效果。


#### 2020年11月28日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　使用“DeviceInfo”插件获取显卡相关信息，放弃使用遍历注册表的方案，显卡识别成功率会有大幅提高。插件目前未公开。感谢插件的作者 a1091817957。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　皮肤更新检测地址从 Github 迁移到 Gitee，提高国内用户检测成功率。


#### 2020年10月5日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“显卡详细使用情况”中已关闭进程的残留问题。


#### 2020年9月23日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“网卡设备信息”重复显示的错误。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　删除变量“TempType”。


#### 2020年9月22日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　针对 Intel 平台计算机，舍弃使用“CoreTemp”插件，转而使用“CPUTemp”插件。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　针对 Intel 平台计算机，删除对“句柄数”的监测。


#### 2020年9月4日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了对“CPU 温度”的监测（测试，仅适用于 Intel 平台计算机）。插件来自 <https://tieba.baidu.com/p/6855002141>。感谢插件的作者 DeadUniverse。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“CPU 图标”、“GPU 图标”可以展示出相关平台类型。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　限制了“用户名”的长度。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　变更了“广域网 IP”监测网站。


#### 2020年8月5日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　使用系统环境变量捕获 CPU 逻辑核心数。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　监测磁盘驱动器类型，不再展示非本地磁盘（如网络磁盘）。


#### 2020年8月2日 - Version 3.2
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“WiFi 图标”无法切换信号强度的错误。


#### 2020年7月31日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重绘所有图标。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　改进部分图标标签名称。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了变更编码方式后部分字符无法显示的错误。


#### 2020年7月15日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了皮肤更新监测。


#### 2020年7月11日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化了非 Windows&reg; 10 系统 NVIDIA 显卡计算机中“GPU 监控”的 UI 间距。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　当笔记本电脑外接电源且电池满电状态下，“电池监控”中显示“已充满”。


#### 2020年7月9日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　将“GPU 引擎”使用情况展示在“GPU Bar”上，感谢贴吧用户“mzflh”提供的配色方案。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　皮肤配置文件编码方式改为“GB2312”，压缩配置文件大小。


#### 2020年7月2日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　尝试性使用“继承节点”管理皮肤信息元素和 Bar 元素，压缩配置文件大小。


#### 2020年6月27日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了 NVIDIA GPU “CUDA”引擎的监测。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　修改了部分 GPU 引擎的名称。


#### 2020年6月9日 - Version 3.1
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　无法获取 DNS 地址时显示为“N/A”。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　尝试性使用“Group”管理非 Windows 10 专属皮肤节点，压缩配置文件大小。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了存在小数缩放倍数时，“硬盘”监控模块整体上移的错误。


#### 2020年5月26日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　移动了“I/O 速度”的位置，微调 UI 界面。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重绘“CPU”，“显存”图标。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“网卡信息”在某些情况下突然消失的错误。


#### 2020年5月20日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“显示时间”设置变量，用户可自主选择是否在皮肤中显示时间。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　添加了信息标签。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　缩减“IP 地址”最大显示长度。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化“广域网 IP”的“归属地”信息刷新方式。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重绘“硬盘”，“线程”图标。


#### 2020年5月8日 - Version 3.0.b
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　调整了“整体缩放”设置变量顺序。


#### 2020年5月7日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“电池”监测。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“广域网 IP归属地”监测突然失效的问题。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了单网卡计算机上，“网卡信息”与“CPU”相关信息间空隙较大的问题。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　取消了“最大占用进程”中的首字母大写，避免出现“Qq”这种看起来很蠢的情况……


#### 2020年5月6日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重做“GPU” UI 部分。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　只有 Intel 核显的计算机会默认显示 CPU 温度。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　删除了“虚拟内存显示方式”和“硬盘类型”设置变量。


#### 2020年5月4日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“网卡信息”监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“CPU 句柄数”监测。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重做“CPU” UI 部分。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　改进 CPU 逻辑核心数量的自动监测方式，修复了 CPU 逻辑核心数量自动监测报警的问题


#### 2020年4月30日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“DNS 服务器”的监测。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重做“网络” UI 部分。


#### 2020年4月28日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了系统位数显示。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　重新增加了“登陆时长”中的天数。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重做“系统” UI 部分。


#### 2020年4月22日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重做“存储” UI 部分。

#### 2020年4月19日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重做“内存” UI 部分。

#### 2020年4月16日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“本地时间”。


#### 2020年4月10日 - Version 3.0.a
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了点击“局域网 IP”进入网关。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“局域网 IP”监测方式交由插件负责。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“系统名称”中，“专业工作站版”中文化。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“广域网 IP”的“归属地”信息与“广域网 IP”匹配不同步的问题。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　不再显示显卡的“luid”信息。


#### 2020年4月8日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了显示“广域网 IP”的“归属地”。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　删除了“登陆时长”中的天数，将天数累加到小时。


#### 2020年3月26日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“虚拟内存”为“分页文件”模式时，调整文字“虚拟内存”为“分页文件”。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　删除了所有颜色配置中的透明度值。


#### 2020年2月22日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“广域网 IP”监测突然失效的问题。


#### 2020年2月11日

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　将“CPU 频率”监测由“基频”更改为“实时频率”。


#### 2020年2月6日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了对“GPU 专用显存”的监测。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　为了长期维护该皮肤，避免字体版权问题，将皮肤字体由“微软雅黑”改为“思源黑体”


> ### 以下为 Version 3.0 以前的公开版本更新笔记


#### 2020年4月7日

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“CPU温度”检测，由配置变量“TempType”决定显示GPU温度还是CPU温度。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　提高了对“显卡设备”识别的成功度。


#### 2020年2月22日

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“广域网IP”监测突然失效的问题。


#### 2020年1月3日 - Version 2.99
> 基于Rainmeter 4.3 r3266

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了皮肤整体的自动缩放的功能（Zoom）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了更详细的“GPU引擎使用情况”的报告（鼠标移动至“GPU 1”或者“GPU 2”图标上查看）。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　加入了对“逻辑6核心”CPU的自动检测。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　提高了对“显卡设备”识别的成功度。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“GPU占用最大进程”由PID改为显示名称。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“系统名称”中，“家庭版”中文化。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　皮肤UI细节调整。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了部分机型“虚拟内存”在“分页文件”模式下大小显示负数的错误。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复了“核显-独显“双显卡机型，显卡切换后才进行数据刷新的错误。


#### 2019年3月17日 - Version 2.95
> 基于Rainmeter 4.2 r3043

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“虚拟内存显示类型”配置（Default为系统默认方式，Real为分页文件）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了对“CPU逻辑核心数量”和“显卡类别”的全自动监控。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“用户存储”部分可检测的分区名到“Z:”。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“系统名称”中，“旗舰版”、“专业版”中文化。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“用户名称”中，“管理员”、“访客”中文化。

<img src="https://img.shields.io/badge/-%E5%88%A0%E9%99%A4-red?style=plastic" alt="删除" align="top" height="24" />　　删除了“CPU逻辑核心数量”、“显卡类型”配置。


#### 2019年2月17日 - Version 2.9

> 基于Rainmeter 4.2 r3043

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“网速监测类型”配置（Bandwidth显示带宽bps，Speed显示实时传输速度B/s）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“CPU逻辑核心数量”配置（该配置请务必修改为自己设备的CPU逻辑核心数量！如双核四线程就改为“4”。目前有效值只有 1，2，4，8，12，16）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“显卡类型”配置（该配置请务必修改为自己电脑拥有的显卡版本，这是能否成功显示GPU温度的关键配置！电脑若有双显卡均要填写，按顺序先集显后独显，用英文逗号分隔。有效值为 Intel，AMD，NVIDIA 。如笔记本电脑有集显和N卡独显，就请改为：GPUType=Intel,NVIDIA）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“硬盘类型”配置（决定存储部分显示的图片。有效值为SSD，HDD）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了GPU使用率监测（正常使用的前提是Windows系统版本必须是Windows 10 1709版本及以上，如果不是Windows 10系统，本部分内容皮肤会自动隐藏不进行监测。详细内容请转https://bbs.rainmeter.cn/thread-274340-1-1.html）。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“CPU线程数”监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了CPU以外其余部件“最大占用进程”监测。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　整合原来“A卡”、“N卡”两个皮肤为一个文件，实现皮肤半自动化。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“CPU频率”监控方式变更为利用“UsageMonitor”插件，并将单位“MHz”改为“GHz”。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“CPU逻辑核心”的布局方式更改为双列。缩短皮肤整体长度，适应低分屏。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　提高“GPU名称”捕获成功性，提高皮肤移植性。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　将“虚拟内存”的监测由“提交”改为“分页文件”。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“存储”的显示方式分割为“系统存储”（C盘）和“用户存储”（D、E、F……）两部分。“用户存储”部分是除C盘外其余所有盘的大小总和，只监测到H盘。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　皮肤UI位置的细小调整。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　优化配置文件，使其结构清晰明确。


#### 2018年11月11日 - Version 2.6
> 基于Rainmeter 4.2 r3004

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了当前计算机的“登录用户”及“登录时长”的监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　“N卡”版本增加了“显卡型号”监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“HDD”硬盘类型标识。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　重绘所有图片UI。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　更换了“广域网IP”的监测网址，修复了因原网页改版导致的正则表达匹配失效的问题。


#### 2018年3月3日 - Version 2.0
> 基于Rainmeter 3.3.3 r2744

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　根据使用的新插件，将皮肤分为“N卡”版本和“A卡”版本。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　“A卡”版本增加了“显卡型号”监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　“N卡”版本增加了“显卡使用率”监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　“N卡”版本中将“CPU逻辑核心数”增加到“8核心”。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了对“硬盘读写”和“C盘容量”的监测。

<img src="https://img.shields.io/badge/-%E6%96%B0%E5%A2%9E-blue?style=plastic" alt="新增" align="top" height="24" />　　增加了“SSD”硬盘类型标识。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　调整各监测项目的排列顺序使其看起来更加合理一些。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　微调布局，防止UI各元素相互叠加覆盖。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　调整部分检测不到数据的值从“0”变为“N/A”。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　“CPU使用率”，“显卡温度”等数值过大时自动变为“红色”加以警示。

<img src="https://img.shields.io/badge/-%E4%BC%98%E5%8C%96-green?style=plastic" alt="优化" align="top" height="24" />　　补充皮肤配置文件注释。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复不能显示GPU温度的问题。对N卡和A卡重选显卡温度监控插件，A卡插件来自<https://tieba.baidu.com/p/2221203992>，N卡插件来自<https://tieba.baidu.com/p/3242119308>。感谢两个插件的作者z100s和IZZZZZI。

<img src="https://img.shields.io/badge/-%E4%BF%AE%E5%A4%8D-yello?style=plastic" alt="修复" align="top" height="24" />　　修复带有无线网卡的双网卡机型单独使用无线局域网络时，“本地IP”显示本地回环“127.0.0.1”的问题。


#### 2017年5月6日 - Version 1.1 ???
> 基于Rainmeter 3.3.3 r2744

完全不记得改动了什么……

