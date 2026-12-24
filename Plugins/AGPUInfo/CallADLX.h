// CallADLX.h                                                                       ADLX 封装：主路径，负责大部分 GPU 指标

#pragma once                                                                        // 确保本头文件只被包含一次

#include <Windows.h>                                                                // 引入 Windows 基础类型与 API
#include <cstdint>                                                                  // 引入固定宽度整数类型
#include <cstdio>                                                                   // 引入 C 标准输入输出函数声明
#include <string>                                                                   // 引入标准字符串类型
#include <vector>                                                                   // 引入动态数组容器

#include "../API/AMD/ADLX/ADLXHelper/Windows/Cpp/ADLXHelper.h"                      // 引入 ADLXHelper 封装头文件
#include "../API/AMD/ADLX/Include/IPerformanceMonitoring.h"                         // 引入性能监控接口头文件
#include "../API/AMD/ADLX/Include/ISystem.h"                                        // 引入系统服务接口头文件

enum class GpuMetricId : uint32_t                                                   // 定义本插件支持的所有 GPU 指标枚举
{
    Usage,                                                                          // GPU 利用率 %
    CoreClock,                                                                      // 核心频率 Hz
    MemoryClock,                                                                    // 显存频率 Hz
    Temperature,                                                                    // 核心温度 °C
    HotspotTemperature,                                                             // 热点温度 °C
    MemoryTemperature,                                                              // 显存温度 °C
    IntakeTemperature,                                                              // 进气温度 °C
    VramUsed,                                                                       // 已用显存 bytes
    VramTotal,                                                                      // 显存总量 bytes
    FanSpeed,                                                                       // 风扇转速 %
    FanSpeedRPM,                                                                    // 风扇转速 RPM
    Power,                                                                          // 功耗 W
    COUNT                                                                           // 指标总数哨兵
};

class AdlxCaller                                                                    // 封装 ADLX 初始化、读取与释放的类
{
public:
    static AdlxCaller& Instance()                                                   // 获取全局单例
    {
        static AdlxCaller inst;                                                     // 函数内静态变量保证只构造一次
        return inst;                                                                // 返回单例引用
    }

    bool Initialize()                                                               // 初始化 ADLX 并枚举 GPU
    {
        if (m_attempted) return IsAvailable();                                      // 已经尝试过初始化则直接返回当前可用状态
        m_attempted = true;                                                         // 标记已经尝试过初始化

        m_helper = new ADLXHelper();                                                // 堆分配 ADLXHelper，便于显式控制终止时机
        if (m_helper->Initialize() != ADLX_OK)                                      // 调用 ADLXHelper 初始化
        {
            delete m_helper; m_helper = nullptr;                                    // 初始化失败则释放并清空指针
            return false;                                                           // 返回初始化失败
        }

        m_system = m_helper->GetSystemServices();                                   // 获取系统服务接口
        if (!m_system)                                                              // 如果系统服务为空
        {
            delete m_helper; m_helper = nullptr;                                    // 释放 helper 并清空
            return false;                                                           // 返回初始化失败
        }

        if (m_system->GetPerformanceMonitoringServices(&m_perf) != ADLX_OK || !m_perf) // 获取性能监控服务
        {
            m_perf = nullptr;                                                       // 清空性能监控服务指针
            m_system = nullptr;                                                     // 清空系统服务指针
            delete m_helper; m_helper = nullptr;                                    // 释放 helper
            return false;                                                           // 返回初始化失败
        }

        adlx::IADLXGPUList* gpuList = nullptr;                                      // 保存 GPU 列表的指针
        if (m_system->GetGPUs(&gpuList) != ADLX_OK || !gpuList)                     // 枚举所有 GPU
        {
            if (m_perf) { m_perf->Release(); m_perf = nullptr; }                    // 释放性能监控服务
            m_system = nullptr;                                                     // 清空系统服务指针
            delete m_helper; m_helper = nullptr;                                    // 释放 helper
            return false;                                                           // 返回初始化失败
        }

        adlx_uint n = gpuList->Size();                                              // 读取 GPU 数量
        for (adlx_uint i = 0; i < n; ++i)                                           // 遍历 GPU 列表
        {
            adlx::IADLXGPU* gpu = nullptr;                                          // 保存当前 GPU 接口
            if (gpuList->At(i, &gpu) == ADLX_OK && gpu)                             // 获取第 i 个 GPU
                m_gpus.push_back(gpu);                                              // 加入内部 GPU 列表
        }
        gpuList->Release();                                                         // 释放 GPU 列表对象

        m_deviceCount = static_cast<uint32_t>(m_gpus.size());                       // 记录设备数量
        m_available = m_deviceCount > 0;                                            // 有设备才算可用
        return m_available;                                                         // 返回可用状态
    }

    void Shutdown()                                                                 // 释放 GPU 接口、性能服务与 ADLXHelper
    {
        for (auto* gpu : m_gpus) if (gpu) gpu->Release();                           // 逐个释放 GPU 接口
        m_gpus.clear();                                                             // 清空 GPU 列表
        if (m_perf) { m_perf->Release(); m_perf = nullptr; }                        // 释放性能监控服务
        m_system = nullptr;                                                         // 系统服务由 ADLXHelper 持有，仅置空

        if (m_helper)                                                               // 如果 helper 存在
        {
            delete m_helper;                                                        // 删除 helper，触发 ADLXTerminate
            m_helper = nullptr;                                                     // 清空指针
        }

        m_deviceCount = 0;                                                          // 清零设备数量
        m_available = false;                                                        // 标记不可用
        m_attempted = false;                                                        // 重置尝试标志
    }

    ~AdlxCaller()                                                                   // 析构函数，不在其中释放 ADLX 资源
    {
    }

    bool     IsAvailable()   const { return m_available; }                          // 返回后端是否可用
    uint32_t GetDeviceCount() const { return m_deviceCount; }                       // 返回设备数量

    bool Read(uint32_t index, GpuMetricId metric, double& out) const                // 读取指定设备的指定指标
    {
        if (!IsAvailable() || index >= m_gpus.size()) return false;                 // 不可用或索引越界则失败

        adlx::IADLXGPUMetrics* metrics = nullptr;                                   // 保存本次采集的指标对象
        if (m_perf->GetCurrentGPUMetrics(m_gpus[index], &metrics) != ADLX_OK || !metrics) // 获取当前 GPU 指标
            return false;                                                           // 获取失败则返回 false

        adlx_double v = 0;                                                          // 暂存浮点型指标值
        adlx_int    i = 0;                                                          // 暂存整数型指标值
        bool ok = false;                                                            // 标记是否成功读取

        switch (metric)                                                             // 按指标类型分派
        {
        case GpuMetricId::Usage:                                                    // 使用率
            if (metrics->GPUUsage(&v) == ADLX_OK) { out = v; ok = true; }           // 读取 GPU 使用率
            break;                                                                  // 结束该分支
        case GpuMetricId::CoreClock:                                                // 核心频率
            if (metrics->GPUClockSpeed(&i) == ADLX_OK) { out = i * 1e6; ok = true; } // MHz 换算为 Hz
            break;                                                                  // 结束该分支
        case GpuMetricId::MemoryClock:                                              // 显存频率
            if (metrics->GPUVRAMClockSpeed(&i) == ADLX_OK) { out = i * 1e6; ok = true; } // MHz 换算为 Hz
            break;                                                                  // 结束该分支
        case GpuMetricId::Temperature:                                              // 核心温度
            if (metrics->GPUTemperature(&v) == ADLX_OK) { out = v; ok = true; }     // 读取核心温度
            break;                                                                  // 结束该分支
        case GpuMetricId::HotspotTemperature:                                       // 热点温度
            if (metrics->GPUHotspotTemperature(&v) == ADLX_OK) { out = v; ok = true; } // 读取热点温度
            break;                                                                  // 结束该分支
        case GpuMetricId::IntakeTemperature:                                        // 进气温度
            if (metrics->GPUIntakeTemperature(&v) == ADLX_OK) { out = v; ok = true; } // 读取进气温度
            break;                                                                  // 结束该分支
        case GpuMetricId::VramUsed:                                                 // 已用显存
            if (metrics->GPUVRAM(&i) == ADLX_OK) { out = i * 1024.0 * 1024.0; ok = true; } // MB 换算为字节
            break;                                                                  // 结束该分支
        case GpuMetricId::VramTotal:                                                // 显存总量
        {
            adlx_uint mb = 0;                                                       // 暂存显存容量，单位 MB
            if (m_gpus[index]->TotalVRAM(&mb) == ADLX_OK) { out = mb * 1024.0 * 1024.0; ok = true; } // 读取总显存并换算为字节
            break;                                                                  // 结束该分支
        }
        case GpuMetricId::FanSpeed:                                                 // 风扇转速百分比
            if (metrics->GPUFanSpeed(&i) == ADLX_OK) { out = i; ok = true; }        // 读取风扇百分比
            break;                                                                  // 结束该分支
        case GpuMetricId::Power:                                                    // 当前功耗
            if (metrics->GPUPower(&v) == ADLX_OK) { out = v; ok = true; }           // 读取当前功耗
            break;                                                                  // 结束该分支
        case GpuMetricId::MemoryTemperature:                                        // 显存温度
        case GpuMetricId::FanSpeedRPM:                                              // 风扇 RPM
            break;                                                                  // ADLX 不直接提供，由 ADL2 的 PMLog 补充
        default:                                                                    // 其他指标
            break;                                                                  // 不处理
        }

        metrics->Release();                                                         // 释放本次采集的指标对象
        return ok;                                                                  // 返回是否成功读取
    }

private:
    AdlxCaller() = default;                                                         // 私有默认构造函数，防止外部实例化

    ADLXHelper*                                m_helper = nullptr;                   // ADLXHelper 实例指针
    adlx::IADLXSystem*                         m_system = nullptr;                   // 系统服务接口指针
    adlx::IADLXPerformanceMonitoringServices*  m_perf   = nullptr;                  // 性能监控服务接口指针
    std::vector<adlx::IADLXGPU*>               m_gpus;                              // GPU 接口列表
    uint32_t                                   m_deviceCount = 0;                   // 设备数量
    bool                                       m_available    = false;              // 后端是否可用
    bool                                       m_attempted    = false;              // 是否已尝试初始化
};
