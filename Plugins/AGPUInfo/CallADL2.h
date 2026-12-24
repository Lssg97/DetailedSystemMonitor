// CallADL2.h                                                                       ADL2 动态加载：备用路径，补 ADLX 没有的指标

#pragma once                                                                        // 确保本头文件只被包含一次

#include <Windows.h>                                                                // 引入 Windows 基础类型与 API
#include <cstdint>                                                                  // 引入固定宽度整数类型
#include <cstdio>                                                                   // 引入 C 标准输入输出函数声明
#include <cstdlib>                                                                  // 引入 malloc/free
#include <string>                                                                   // 引入标准字符串类型
#include <set>                                                                      // 引入有序集合容器
#include <vector>                                                                   // 引入动态数组容器

#include "../API/AMD/ADL2/adl_sdk.h"                                                // 引入 ADL SDK 头文件
#include "CallADLX.h"                                                               // 共享 GpuMetricId 定义

class Adl2Caller                                                                    // 封装 ADL2 初始化、读取与释放的类
{
public:
    static Adl2Caller& Instance()                                                   // 获取全局单例
    {
        static Adl2Caller inst;                                                     // 函数内静态变量保证只构造一次
        return inst;                                                                // 返回单例引用
    }

    bool Initialize()                                                               // 加载 atiadlxx.dll 并初始化 ADL2
    {
        if (m_attempted) return IsAvailable();                                      // 已经尝试过初始化则直接返回当前可用状态
        m_attempted = true;                                                         // 标记已经尝试过初始化

        m_hMod = LoadLibraryW(L"atiadlxx.dll");                                     // 动态加载 ADL2 运行库
        if (!m_hMod) return false;                                                  // 加载失败则返回 false

        if (!LoadFunctions()) { FreeLibrary(m_hMod); m_hMod = nullptr; return false; } // 解析函数失败则卸载模块

        if (FP<FnCreate>(m_Create)(ADL_Alloc, 1, &m_ctx) != ADL_OK || !m_ctx)       // 创建 ADL2 上下文
        {
            FreeLibrary(m_hMod); m_hMod = nullptr;                                  // 创建失败则卸载模块
            return false;                                                           // 返回初始化失败
        }

        EnumerateAdapters();                                                        // 枚举 AMD 适配器
        m_deviceCount = static_cast<uint32_t>(m_adapterIndices.size());             // 记录设备数量
        m_available = m_deviceCount > 0;                                            // 有设备才算可用
        return m_available;                                                         // 返回可用状态
    }

    void Shutdown()                                                                 // 销毁 ADL2 上下文并卸载运行库
    {
        if (m_ctx && m_Destroy)                                                     // 如果上下文和销毁函数都存在
            FP<FnDestroy>(m_Destroy)(m_ctx);                                        // 调用 ADL2_Main_Control_Destroy
        m_ctx = nullptr;                                                            // 清空上下文

        if (m_hMod) { FreeLibrary(m_hMod); m_hMod = nullptr; }                      // 卸载 atiadlxx.dll

        m_adapterIndices.clear();                                                   // 清空适配器索引列表
        m_adapterNames.clear();                                                     // 清空适配器名称列表
        m_deviceCount = 0;                                                          // 清零设备数量
        m_available = false;                                                        // 标记不可用
        m_attempted = false;                                                        // 重置尝试标志
    }

    ~Adl2Caller()                                                                   // 析构函数，不在其中释放 ADL2 资源
    {
    }

    bool     IsAvailable()   const { return m_available; }                          // 返回后端是否可用
    uint32_t GetDeviceCount() const { return m_deviceCount; }                       // 返回设备数量

    bool Read(uint32_t index, GpuMetricId metric, double& out) const                // 读取指定设备的指定指标
    {
        if (!IsAvailable() || index >= m_adapterIndices.size()) return false;       // 不可用或索引越界则失败
        int adIdx = m_adapterIndices[index];                                        // 取出对应的 ADL 适配器索引

        switch (metric)                                                             // 先尝试 Overdrive5 基础读数
        {
        case GpuMetricId::Usage:                                                    // 使用率
        {
            ADLPMActivity act{}; act.iSize = sizeof(act);                           // 初始化活动信息结构体
            if (m_Activity && FP<FnActivity>(m_Activity)(m_ctx, adIdx, &act) == ADL_OK) // 调用 Overdrive5 活动查询
            { out = act.iActivityPercent; return true; }                            // 读取使用率
            break;                                                                  // 结束该分支
        }
        case GpuMetricId::CoreClock:                                                // 核心频率
        {
            ADLPMActivity act{}; act.iSize = sizeof(act);                           // 初始化活动信息结构体
            if (m_Activity && FP<FnActivity>(m_Activity)(m_ctx, adIdx, &act) == ADL_OK) // 调用 Overdrive5 活动查询
            { out = act.iEngineClock * 10000.0; return true; }                      // 10kHz 换算为 Hz
            break;                                                                  // 结束该分支
        }
        case GpuMetricId::MemoryClock:                                              // 显存频率
        {
            ADLPMActivity act{}; act.iSize = sizeof(act);                           // 初始化活动信息结构体
            if (m_Activity && FP<FnActivity>(m_Activity)(m_ctx, adIdx, &act) == ADL_OK) // 调用 Overdrive5 活动查询
            { out = act.iMemoryClock * 10000.0; return true; }                      // 10kHz 换算为 Hz
            break;                                                                  // 结束该分支
        }
        case GpuMetricId::Temperature:                                              // 核心温度
        {
            ADLTemperature t{}; t.iSize = sizeof(t);                                // 初始化温度结构体
            if (m_Temperature && FP<FnTemperature>(m_Temperature)(m_ctx, adIdx, 0, &t) == ADL_OK) // 调用 Overdrive5 温度查询
            { out = t.iTemperature / 1000.0; return true; }                         // 毫度换算为度
            break;                                                                  // 结束该分支
        }
        case GpuMetricId::FanSpeed:                                                 // 风扇百分比
        {
            ADLFanSpeedValue f{}; f.iSize = sizeof(f);                              // 初始化风扇结构体
            f.iSpeedType = ADL_DL_FANCTRL_SPEED_TYPE_PERCENT;                       // 指定按百分比读取
            if (m_FanSpeed && FP<FnFanSpeed>(m_FanSpeed)(m_ctx, adIdx, 0, &f) == ADL_OK) // 调用 Overdrive5 风扇查询
            { out = f.iFanSpeed; return true; }                                     // 读取风扇百分比
            break;                                                                  // 结束该分支
        }
        default:                                                                    // 其他指标
            break;                                                                  // 交给 PMLog 处理
        }

        if (m_PMLog)                                                                // 如果 PMLog 接口可用
        {
            ADLPMLogDataOutput pm{};                                                // 初始化 PMLog 数据输出结构体
            if (FP<FnPMLog>(m_PMLog)(m_ctx, adIdx, &pm) == ADL_OK)                  // 查询 PMLog 遥测
            {
                auto sensor = [&](int id, double& v) -> bool                        // 定义读取单个传感器的辅助 lambda
                {
                    if (id < 0 || id >= ADL_PMLOG_MAX_SENSORS) return false;        // 传感器 ID 越界则失败
                    if (!pm.sensors[id].supported) return false;                    // 传感器不支持则失败
                    v = static_cast<double>(pm.sensors[id].value);                  // 取出传感器数值
                    return true;                                                    // 读取成功
                };

                double v = 0;                                                       // 暂存传感器数值
                switch (metric)                                                     // 按指标类型分派 PMLog 读数
                {
                case GpuMetricId::HotspotTemperature:                               // 热点温度
                    if (sensor(ADL_PMLOG_TEMPERATURE_HOTSPOT, v)) { out = v; return true; } // 读取热点温度
                    break;                                                          // 结束该分支
                case GpuMetricId::MemoryTemperature:                                // 显存温度
                    if (sensor(ADL_PMLOG_TEMPERATURE_MEM, v)) { out = v; return true; } // 读取显存温度
                    break;                                                          // 结束该分支
                case GpuMetricId::FanSpeedRPM:                                      // 风扇 RPM
                    if (sensor(ADL_PMLOG_FAN_RPM, v)) { out = v; return true; }     // 读取风扇转速
                    break;                                                          // 结束该分支
                case GpuMetricId::Power:                                            // 当前功耗
                    if (sensor(ADL_PMLOG_GFX_POWER, v)) { out = v; return true; }   // 读取 GFX 功耗
                    break;                                                          // 结束该分支
                case GpuMetricId::Temperature:                                      // 核心温度
                    for (int id : { ADL_PMLOG_TEMPERATURE_EDGE, ADL_PMLOG_TEMPERATURE_GFX, // 遍历温度优先级链：EDGE → GFX → SOC → HOTSPOT
                                    ADL_PMLOG_TEMPERATURE_SOC, ADL_PMLOG_TEMPERATURE_HOTSPOT })
                    {
                        if (sensor(id, v)) { out = v; return true; }                // 命中首个可用温度
                    }
                    break;                                                          // 结束该分支
                case GpuMetricId::CoreClock:                                        // 核心频率
                    if (sensor(ADL_PMLOG_CLK_GFXCLK, v)) { out = v * 1e6; return true; } // MHz 换算为 Hz
                    break;                                                          // 结束该分支
                case GpuMetricId::MemoryClock:                                      // 显存频率
                    if (sensor(ADL_PMLOG_CLK_MEMCLK, v)) { out = v * 1e6; return true; } // MHz 换算为 Hz
                    break;                                                          // 结束该分支
                default:                                                            // 其他指标
                    break;                                                          // 不处理
                }
            }
        }

        if (metric == GpuMetricId::VramUsed && m_VramUsage)                         // 如果请求已用显存且接口可用
        {
            int mb = 0;                                                             // 暂存已用显存，单位 MB
            if (FP<FnVramUsage>(m_VramUsage)(m_ctx, adIdx, &mb) == ADL_OK && mb >= 0) // 查询已用显存
            { out = mb * 1024.0 * 1024.0; return true; }                            // MB 换算为字节
        }
        if (metric == GpuMetricId::VramTotal && m_MemoryInfo2)                      // 如果请求显存总量且接口可用
        {
            ADLMemoryInfo2 mi{};                                                    // 初始化显存信息结构体
            if (FP<FnMemoryInfo2>(m_MemoryInfo2)(m_ctx, adIdx, &mi) == ADL_OK && mi.iMemorySize > 0) // 查询显存信息
            { out = static_cast<double>(mi.iMemorySize); return true; }             // 读取总显存字节数
        }

        return false;                                                               // 所有来源都失败
    }

private:
    Adl2Caller() = default;                                                         // 私有默认构造函数，防止外部实例化

    static void* __stdcall ADL_Alloc(int size) { return malloc(size); }             // ADL 内部内存分配回调

    using FnCreate      = int (__stdcall*)(ADL_MAIN_MALLOC_CALLBACK, int, ADL_CONTEXT_HANDLE*); // 创建上下文函数类型
    using FnDestroy     = int (__stdcall*)(ADL_CONTEXT_HANDLE);                      // 销毁上下文函数类型
    using FnNumAdapters = int (__stdcall*)(ADL_CONTEXT_HANDLE, int*);                // 适配器数量查询函数类型
    using FnAdapterInfo = int (__stdcall*)(ADL_CONTEXT_HANDLE, LPAdapterInfo, int);  // 适配器信息查询函数类型
    using FnActivity    = int (__stdcall*)(ADL_CONTEXT_HANDLE, int, ADLPMActivity*); // 活动信息查询函数类型
    using FnTemperature = int (__stdcall*)(ADL_CONTEXT_HANDLE, int, int, ADLTemperature*); // 温度查询函数类型
    using FnFanSpeed    = int (__stdcall*)(ADL_CONTEXT_HANDLE, int, int, ADLFanSpeedValue*); // 风扇查询函数类型
    using FnPMLog       = int (__stdcall*)(ADL_CONTEXT_HANDLE, int, ADLPMLogDataOutput*); // PMLog 查询函数类型
    using FnVramUsage   = int (__stdcall*)(ADL_CONTEXT_HANDLE, int, int*);           // 已用显存查询函数类型
    using FnMemoryInfo2 = int (__stdcall*)(ADL_CONTEXT_HANDLE, int, ADLMemoryInfo2*); // 显存信息查询函数类型

    template<typename T> static T FP(void* p) { return reinterpret_cast<T>(p); }    // 将 void* 转换为指定函数指针类型

    bool LoadFunctions()                                                            // 从 atiadlxx.dll 解析所需函数地址
    {
        m_Create      = GetProcAddress(m_hMod, "ADL2_Main_Control_Create");         // 解析创建上下文函数
        m_Destroy     = GetProcAddress(m_hMod, "ADL2_Main_Control_Destroy");        // 解析销毁上下文函数
        m_NumAdapters = GetProcAddress(m_hMod, "ADL2_Adapter_NumberOfAdapters_Get"); // 解析适配器数量查询函数
        m_AdapterInfo = GetProcAddress(m_hMod, "ADL2_Adapter_AdapterInfo_Get");     // 解析适配器信息查询函数
        m_Activity    = GetProcAddress(m_hMod, "ADL2_Overdrive5_CurrentActivity_Get"); // 解析活动信息查询函数
        m_Temperature = GetProcAddress(m_hMod, "ADL2_Overdrive5_Temperature_Get");  // 解析温度查询函数
        m_FanSpeed    = GetProcAddress(m_hMod, "ADL2_Overdrive5_FanSpeed_Get");     // 解析风扇查询函数
        if (!m_Create || !m_Destroy || !m_NumAdapters || !m_AdapterInfo) return false; // 必需函数缺失则失败

        m_PMLog       = GetProcAddress(m_hMod, "ADL2_New_QueryPMLogData_Get");      // 解析 PMLog 查询函数，可选
        m_VramUsage   = GetProcAddress(m_hMod, "ADL2_Adapter_VRAMUsage_Get");       // 解析已用显存查询函数，可选
        m_MemoryInfo2 = GetProcAddress(m_hMod, "ADL2_Adapter_MemoryInfo2_Get");     // 解析显存信息查询函数，可选
        return true;                                                                // 解析完成
    }

    void EnumerateAdapters()                                                        // 枚举并记录 AMD 适配器
    {
        int count = 0;                                                              // 保存适配器数量
        if (FP<FnNumAdapters>(m_NumAdapters)(m_ctx, &count) != ADL_OK || count <= 0) // 查询适配器数量
            return;                                                                 // 数量无效则返回

        auto* info = static_cast<AdapterInfo*>(malloc(sizeof(AdapterInfo) * count)); // 分配适配器信息数组
        if (!info) return;                                                          // 分配失败则返回

        if (FP<FnAdapterInfo>(m_AdapterInfo)(m_ctx, info, sizeof(AdapterInfo) * count) != ADL_OK) // 获取适配器信息
        { free(info); return; }                                                     // 查询失败则释放并返回

        std::set<int> seenBus;                                                      // 记录已见过的总线号，用于去重
        for (int i = 0; i < count; ++i)                                             // 遍历所有适配器
        {
            if (info[i].iVendorID != 1002 && info[i].iVendorID != 0x1002) continue; // 过滤非 AMD 适配器
            if (!info[i].iExist) continue;                                          // 过滤不存在的适配器
            if (!seenBus.insert(info[i].iBusNumber).second) continue;               // 总线号重复则跳过

            m_adapterIndices.push_back(info[i].iAdapterIndex);                      // 记录适配器索引
            int len = static_cast<int>(strnlen_s(info[i].strAdapterName, ADL_MAX_PATH)); // 计算适配器名称长度
            m_adapterNames.emplace_back(info[i].strAdapterName, info[i].strAdapterName + len); // 记录适配器名称
        }
        free(info);                                                                 // 释放适配器信息数组
    }

    HMODULE   m_hMod = nullptr;                                                     // atiadlxx.dll 模块句柄
    void*     m_ctx  = nullptr;                                                     // ADL2 上下文句柄

    std::vector<int>          m_adapterIndices;                                     // 有效 AMD 适配器索引列表
    std::vector<std::wstring> m_adapterNames;                                       // 有效 AMD 适配器名称列表
    uint32_t                  m_deviceCount = 0;                                    // 设备数量
    bool                      m_available    = false;                               // 后端是否可用
    bool                      m_attempted    = false;                               // 是否已尝试初始化

    void* m_Create      = nullptr;                                                  // 创建上下文函数指针
    void* m_Destroy     = nullptr;                                                  // 销毁上下文函数指针
    void* m_NumAdapters = nullptr;                                                  // 适配器数量查询函数指针
    void* m_AdapterInfo = nullptr;                                                  // 适配器信息查询函数指针
    void* m_Activity    = nullptr;                                                  // 活动信息查询函数指针
    void* m_Temperature = nullptr;                                                  // 温度查询函数指针
    void* m_FanSpeed    = nullptr;                                                  // 风扇查询函数指针
    void* m_PMLog       = nullptr;                                                  // PMLog 查询函数指针，可选
    void* m_VramUsage   = nullptr;                                                  // 已用显存查询函数指针，可选
    void* m_MemoryInfo2 = nullptr;                                                  // 显存信息查询函数指针，可选
};
