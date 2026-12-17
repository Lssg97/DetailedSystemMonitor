// CallNVAPI.h                                                                      NVAPI 封装，静态链接，32/64 位 + Win7 可用

#pragma once                                                                        // 确保该头文件只被包含一次

#include <Windows.h>                                                                // 引入 Windows 基础类型与 API
#include <cstdint>                                                                  // 引入固定宽度整数类型
#include <cstdio>                                                                   // 引入 C 标准输入输出函数声明

#include "../API/NVIDIA/NVAPI/nvapi.h"                                              // 引入 NVIDIA NVAPI 官方头文件
#include "CallNVML.h"                                                               // 引入 GpuMetricId 枚举定义所在的头文件

class NvapiCaller                                                                   // 封装 NVAPI 初始化、读取与卸载的类
{
public:
    static NvapiCaller& Instance()                                                  // 获取全局单例
    {
        static NvapiCaller inst;                                                    // 函数内静态变量保证只构造一次
        return inst;                                                                // 返回单例引用
    }

    bool Initialize()                                                               // 初始化 NVAPI 并枚举物理 GPU
    {
        if (m_attempted) return IsAvailable();                                      // 已经尝试过初始化则直接返回当前可用状态
        m_attempted = true;                                                         // 标记已经尝试过初始化

        if (NvAPI_Initialize() != NVAPI_OK) return false;                           // 调用 NVAPI 初始化，失败则返回 false

        if (NvAPI_EnumPhysicalGPUs(m_handles, &m_nDev) != NVAPI_OK) {               // 枚举所有物理 GPU
            NvAPI_Unload();                                                         // 枚举失败则卸载 NVAPI
            return false;                                                           // 返回初始化失败
        }

        if (m_nDev == 0) {                                                          // 如果枚举到的 GPU 数量为 0
            NvAPI_Unload();                                                         // 卸载 NVAPI
            return false;                                                           // 返回初始化失败
        }

        return true;                                                                // 初始化成功
    }

    void Shutdown()                                                                 // 卸载 NVAPI 并重置状态
    {
        if (!m_attempted) return;                                                   // 如果从未初始化则直接返回
        NvAPI_Unload();                                                             // 卸载 NVAPI
        m_nDev = 0;                                                                 // 清空设备数量
        m_attempted = false;                                                        // 重置尝试标志
    }

    bool     IsAvailable()   const { return m_attempted && m_nDev > 0; }            // 判断 NVAPI 是否已初始化且枚举到设备
    uint32_t GetDeviceCount() const { return m_nDev; }                              // 返回 NVAPI 枚举到的设备数量

    bool Read(uint32_t index, GpuMetricId metric, double& out) const                // 读取指定设备的指定指标
    {
        if (!IsAvailable() || index >= m_nDev) return false;                        // 后端不可用或索引越界则返回 false
        const NvPhysicalGpuHandle h = m_handles[index];                             // 取出对应设备的句柄
        if (!h) return false;                                                       // 句柄为空则返回 false

        switch (metric) {                                                           // 根据指标类型分派到对应的 NVAPI 调用
        case GpuMetricId::Usage: {                                                  // 使用率指标
            NV_GPU_DYNAMIC_PSTATES_INFO_EX info{};                                  // 动态 P-State 信息结构体并清零
            info.version = NV_GPU_DYNAMIC_PSTATES_INFO_EX_VER;                      // 填入结构体版本号
            if (NvAPI_GPU_GetDynamicPstatesInfoEx(h, &info) != NVAPI_OK)            // 调用 API 获取动态 P-State 信息
                return false;                                                       // 调用失败则返回 false
            if (!info.utilization[0].bIsPresent) return false;                      // 如果 GPU 利用率域不存在则返回 false
            out = static_cast<double>(info.utilization[0].percentage);              // 取出 GPU 利用率百分比并转为 double
            return true;                                                            // 读取成功
        }
        case GpuMetricId::CoreClock:                                                // 核心频率指标
        case GpuMetricId::MemoryClock: {                                            // 显存频率指标
            NV_GPU_CLOCK_FREQUENCIES freq{};                                        // 时钟频率结构体并清零
            freq.version = NV_GPU_CLOCK_FREQUENCIES_VER;                            // 填入结构体版本号
            if (NvAPI_GPU_GetAllClockFrequencies(h, &freq) != NVAPI_OK)             // 调用 API 获取全部时钟频率
                return false;                                                       // 调用失败则返回 false

            const NV_GPU_PUBLIC_CLOCK_ID domain =                                   // 根据指标选择对应的时钟域
                (metric == GpuMetricId::CoreClock)                                  // 如果是核心频率
                    ? NVAPI_GPU_PUBLIC_CLOCK_GRAPHICS                               // 选择图形时钟域
                    : NVAPI_GPU_PUBLIC_CLOCK_MEMORY;                                // 否则选择显存时钟域

            if (!freq.domain[domain].bIsPresent) return false;                      // 如果该时钟域不存在则返回 false
            out = static_cast<double>(freq.domain[domain].frequency) * 1000.0;      // 频率单位为 kHz，转换为 Hz 后返回
            return true;                                                            // 读取成功
        }
        case GpuMetricId::Temperature:                                              // 核心温度指标
        case GpuMetricId::MemoryTemperature: {                                      // 显存温度指标
            NV_GPU_THERMAL_SETTINGS thermal{};                                      // 热设置结构体并清零
            thermal.version = NV_GPU_THERMAL_SETTINGS_VER;                          // 填入结构体版本号
            thermal.count   = NVAPI_MAX_THERMAL_SENSORS_PER_GPU;                    // 设置最多可容纳的传感器数量
            if (NvAPI_GPU_GetThermalSettings(h, 0, &thermal) != NVAPI_OK)           // 调用 API 获取热设置信息
                return false;                                                       // 调用失败则返回 false

            const NV_THERMAL_TARGET want =                                          // 根据指标选择目标传感器类型
                (metric == GpuMetricId::Temperature)                                // 如果是核心温度
                    ? NVAPI_THERMAL_TARGET_GPU                                      // 选择 GPU 核心目标
                    : NVAPI_THERMAL_TARGET_MEMORY;                                  // 否则选择显存目标

            double sum = 0; uint32_t cnt = 0;                                       // 累加温度与计数，初始为 0
            for (uint32_t i = 0;                                                   // 遍历传感器数组
                 i < thermal.count && i < NVAPI_MAX_THERMAL_SENSORS_PER_GPU;        // 同时受返回数量和数组容量限制
                 ++i) {                                                             // 逐个递增索引
                const auto& s = thermal.sensor[i];                                  // 取出当前传感器条目
                if (s.target == want && s.currentTemp > 0 && s.currentTemp < 150) { // 目标匹配且温度在合理范围内
                    sum += s.currentTemp;                                           // 累加有效温度
                    ++cnt;                                                          // 有效传感器计数加一
                }
            }
            if (cnt == 0) return false;                                             // 如果没有任何有效传感器则返回 false
            out = sum / static_cast<double>(cnt);                                   // 取有效温度的平均值作为结果
            return true;                                                            // 读取成功
        }
        case GpuMetricId::VramTotal: {                                              // 显存总量指标
            NV_DISPLAY_DRIVER_MEMORY_INFO mem{};                                    // 显存信息结构体并清零
            mem.version = NV_DISPLAY_DRIVER_MEMORY_INFO_VER;                        // 填入结构体版本号
            if (NvAPI_GPU_GetMemoryInfo(h, &mem) != NVAPI_OK) return false;         // 调用 API 获取显存信息，失败则返回 false
            out = static_cast<double>(mem.dedicatedVideoMemory);                    // 取出专用显存总量并转为 double
            return true;                                                            // 读取成功
        }
        case GpuMetricId::FanSpeed: {                                               // 风扇百分比指标
            return false;                                                           // 交由 NVML 读取，此处直接返回 false
        }
        case GpuMetricId::FanSpeedRPM: {                                            // 风扇 RPM 指标
            NvU32 rpm = 0;                                                          // 保存转速的变量
            if (NvAPI_GPU_GetTachReading(h, &rpm) != NVAPI_OK) return false;        // 调用 API 获取转速，失败则返回 false
            if (rpm == 0) return false;                                             // 转速为 0 视为读取失败
            out = static_cast<double>(rpm);                                         // 把转速转为 double 写入输出
            return true;                                                            // 读取成功
        }
        default:                                                                    // 其他指标
            return false;                                                           // NVAPI 不提供这些指标，返回 false
        }
    }

private:
    NvapiCaller() = default;                                                        // 私有默认构造函数，防止外部直接实例化

    NvPhysicalGpuHandle m_handles[NVAPI_MAX_PHYSICAL_GPUS] = {};                    // 保存所有物理 GPU 句柄的数组
    NvU32  m_nDev      = 0;                                                         // 保存枚举到的 GPU 数量
    bool   m_attempted = false;                                                     // 记录是否已经尝试过初始化
};
