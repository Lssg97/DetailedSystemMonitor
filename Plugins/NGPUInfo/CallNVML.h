// CallNVML.h                                                                       NVML 封装，动态加载驱动的 nvml.dll，仅 64 位进程可用

#pragma once                                                                        // 确保该头文件只被包含一次

#include <Windows.h>                                                                // 引入 Windows 基础类型与 API
#include <cstdint>                                                                  // 引入固定宽度整数类型
#include <cstdio>                                                                   // 引入 C 标准输入输出函数声明
#include <string>                                                                   // 引入标准字符串类型

#define NVML_NO_UNVERSIONED_FUNC_DEFS                                               // 禁用 nvml.h 中未版本化函数名到版本化名的宏映射

#include "../API/NVIDIA/NVML/nvml.h"                                                // 引入 NVIDIA NVML 官方头文件

enum class GpuMetricId : uint32_t                                                   // 定义本插件支持的所有 GPU 指标枚举
{
    Usage,                                                                          // 使用率
    CoreClock,                                                                      // 核心频率
    MemoryClock,                                                                    // 显存频率
    MaxCoreClock,                                                                   // 最大核心频率
    Temperature,                                                                    // 核心温度
    MemoryTemperature,                                                              // 显存温度
    VramUsed,                                                                       // 已用显存
    VramTotal,                                                                      // 显存总量
    FanSpeed,                                                                       // 风扇转速百分比
    FanSpeedRPM,                                                                    // 风扇转速 RPM
    Power,                                                                          // 当前功耗
    PowerLimit,                                                                     // 功耗上限
    COUNT                                                                           // 指标总数哨兵
};

class NvmlCaller                                                                    // 封装 NVML 动态加载与指标读取的类
{
public:
    static NvmlCaller& Instance()                                                   // 获取全局单例
    {
        static NvmlCaller inst;                                                     // 函数内静态变量保证只构造一次
        return inst;                                                                // 返回单例引用
    }

    bool Initialize()                                                               // 动态加载 nvml.dll 并初始化 NVML
    {
        if (m_attempted) return IsAvailable();                                      // 已经尝试过初始化则返回当前可用状态
        m_attempted = true;                                                         // 标记已经尝试过初始化

        m_hMod = LoadLibraryW(L"nvml.dll");                                         // 先从当前搜索路径加载 nvml.dll
        if (!m_hMod) {                                                              // 如果加载失败
            WCHAR pf[MAX_PATH] = {};                                                // 保存 ProgramFiles 环境变量的缓冲区
            DWORD n = GetEnvironmentVariableW(L"ProgramFiles", pf, MAX_PATH);       // 读取 ProgramFiles 路径
            if (n > 0 && n + 40 < MAX_PATH) {                                       // 如果读取成功且缓冲区足够拼接路径
                swprintf_s(pf + n, MAX_PATH - n,                                    // 在 ProgramFiles 路径后追加 NVML 子路径
                           L"\\NVIDIA Corporation\\NVSMI\\nvml.dll");               // 拼接 NVSMI 目录下的 nvml.dll 路径
                m_hMod = LoadLibraryW(pf);                                          // 从拼接后的完整路径再次加载
            }
        }
        if (!m_hMod) return false;                                                  // 两种方式都失败则返回 false

        pInit        = Resolve<tInit>("nvmlInit_v2");                               // 解析 nvmlInit_v2 函数地址
        pShutdown    = Resolve<tShutdown>("nvmlShutdown");                          // 解析 nvmlShutdown 函数地址
        pDevCount    = Resolve<tDevCount>("nvmlDeviceGetCount_v2");                 // 解析 nvmlDeviceGetCount_v2 函数地址
        pHandle      = Resolve<tHandle>("nvmlDeviceGetHandleByIndex_v2");           // 解析 nvmlDeviceGetHandleByIndex_v2 函数地址
        pUtil        = Resolve<tUtil>("nvmlDeviceGetUtilizationRates");             // 解析 nvmlDeviceGetUtilizationRates 函数地址
        pClock       = Resolve<tClock>("nvmlDeviceGetClockInfo");                   // 解析 nvmlDeviceGetClockInfo 函数地址
        pMaxClock    = Resolve<tMaxClock>("nvmlDeviceGetMaxClockInfo");             // 解析 nvmlDeviceGetMaxClockInfo 函数地址
        pTemp        = Resolve<tTemp>("nvmlDeviceGetTemperature");                  // 解析 nvmlDeviceGetTemperature 函数地址
        pMemInfo     = Resolve<tMemInfo>("nvmlDeviceGetMemoryInfo");                // 解析 nvmlDeviceGetMemoryInfo 函数地址
        pFanSpeed    = Resolve<tFanSpeed>("nvmlDeviceGetFanSpeed");                 // 解析 nvmlDeviceGetFanSpeed 函数地址
        pFanSpeedRPM = Resolve<tFanSpeedRPM>("nvmlDeviceGetFanSpeedRPM");           // 解析 nvmlDeviceGetFanSpeedRPM 函数地址
        pPower       = Resolve<tPower>("nvmlDeviceGetPowerUsage");                  // 解析 nvmlDeviceGetPowerUsage 函数地址
        pPowerLimit  = Resolve<tPowerLimit>("nvmlDeviceGetEnforcedPowerLimit");     // 解析 nvmlDeviceGetEnforcedPowerLimit 函数地址

        if (!pInit || !pShutdown || !pDevCount || !pHandle) {                       // 检查必需函数是否全部解析成功
            FreeLibrary(m_hMod);                                                    // 释放已加载的模块
            m_hMod = nullptr;                                                       // 重置模块句柄
            return false;                                                           // 返回初始化失败
        }

        if (pInit() != NVML_SUCCESS) {                                              // 调用 NVML 初始化
            FreeLibrary(m_hMod);                                                    // 初始化失败则释放模块
            m_hMod = nullptr;                                                       // 重置模块句柄
            return false;                                                           // 返回初始化失败
        }

        if (pDevCount(&m_nDev) != NVML_SUCCESS) {                                   // 获取设备数量
            pShutdown();                                                            // 获取失败则关闭 NVML
            FreeLibrary(m_hMod);                                                    // 释放模块
            m_hMod = nullptr;                                                       // 重置模块句柄
            return false;                                                           // 返回初始化失败
        }

        return m_nDev > 0;                                                          // 设备数量大于 0 才算可用
    }

    void Shutdown()                                                                 // 关闭 NVML 并释放模块
    {
        if (!m_hMod) return;                                                        // 如果模块未加载则直接返回
        if (pShutdown) pShutdown();                                                 // 如果解析到了关闭函数则调用
        FreeLibrary(m_hMod);                                                        // 释放模块
        m_hMod = nullptr;                                                           // 重置模块句柄
        m_nDev = 0;                                                                 // 清空设备数量
        m_attempted = false;                                                        // 重置尝试标志
    }

    bool     IsAvailable()   const { return m_hMod != nullptr && m_nDev > 0; }      // 判断模块已加载且设备数大于 0
    uint32_t GetDeviceCount() const { return m_nDev; }                              // 返回 NVML 枚举到的设备数量

    bool Read(uint32_t index, GpuMetricId metric, double& out) const                // 读取指定设备的指定指标
    {
        if (!IsAvailable() || index >= m_nDev) return false;                        // 后端不可用或索引越界则返回 false

        nvmlDevice_t dev = nullptr;                                                 // 保存设备句柄的变量
        if (pHandle(index, &dev) != NVML_SUCCESS) return false;                     // 按索引获取设备句柄，失败则返回 false

        switch (metric) {                                                           // 根据指标类型分派到对应的 NVML 调用
        case GpuMetricId::Usage: {                                                  // 使用率指标
            if (!pUtil) return false;                                               // 如果函数指针为空则返回 false
            nvmlUtilization_t u{};                                                  // 利用率结构体并清零
            if (pUtil(dev, &u) != NVML_SUCCESS) return false;                       // 调用 API 获取利用率，失败则返回 false
            out = static_cast<double>(u.gpu);                                       // 取出 GPU 利用率并转为 double
            return true;                                                            // 读取成功
        }
        case GpuMetricId::CoreClock: {                                              // 核心频率指标
            if (!pClock) return false;                                              // 如果函数指针为空则返回 false
            unsigned int mhz = 0;                                                   // 保存 MHz 单位的频率值
            if (pClock(dev, NVML_CLOCK_SM, &mhz) != NVML_SUCCESS) return false;     // 获取 SM 时钟频率，失败则返回 false
            out = static_cast<double>(mhz) * 1.0e6;                                 // 把 MHz 转换为 Hz
            return true;                                                            // 读取成功
        }
        case GpuMetricId::MemoryClock: {                                            // 显存频率指标
            if (!pClock) return false;                                              // 如果函数指针为空则返回 false
            unsigned int mhz = 0;                                                   // 保存 MHz 单位的频率值
            if (pClock(dev, NVML_CLOCK_MEM, &mhz) != NVML_SUCCESS) return false;    // 获取显存时钟频率，失败则返回 false
            out = static_cast<double>(mhz) * 1.0e6;                                 // 把 MHz 转换为 Hz
            return true;                                                            // 读取成功
        }
        case GpuMetricId::MaxCoreClock: {                                           // 最大核心频率指标
            if (!pMaxClock) return false;                                           // 如果函数指针为空则返回 false
            unsigned int mhz = 0;                                                   // 保存 MHz 单位的频率值
            if (pMaxClock(dev, NVML_CLOCK_SM, &mhz) != NVML_SUCCESS) return false;  // 获取最大 SM 时钟频率，失败则返回 false
            out = static_cast<double>(mhz) * 1.0e6;                                 // 把 MHz 转换为 Hz
            return true;                                                            // 读取成功
        }
        case GpuMetricId::Temperature: {                                            // 核心温度指标
            if (!pTemp) return false;                                               // 如果函数指针为空则返回 false
            unsigned int c = 0;                                                     // 保存摄氏度温度的变量
            if (pTemp(dev, NVML_TEMPERATURE_GPU, &c) != NVML_SUCCESS) return false; // 获取 GPU 温度，失败则返回 false
            out = static_cast<double>(c);                                           // 把温度转为 double 写入输出
            return true;                                                            // 读取成功
        }
        case GpuMetricId::MemoryTemperature:                                        // 显存温度指标
            return false;                                                           // NVML 没有公开的显存温度接口，返回 false
        case GpuMetricId::VramUsed: {                                               // 已用显存指标
            if (!pMemInfo) return false;                                            // 如果函数指针为空则返回 false
            nvmlMemory_t m{};                                                       // 显存信息结构体并清零
            if (pMemInfo(dev, &m) != NVML_SUCCESS) return false;                    // 获取显存信息，失败则返回 false
            out = static_cast<double>(m.used);                                      // 取出已用显存并转为 double
            return true;                                                            // 读取成功
        }
        case GpuMetricId::VramTotal: {                                              // 显存总量指标
            if (!pMemInfo) return false;                                            // 如果函数指针为空则返回 false
            nvmlMemory_t m{};                                                       // 显存信息结构体并清零
            if (pMemInfo(dev, &m) != NVML_SUCCESS) return false;                    // 获取显存信息，失败则返回 false
            out = static_cast<double>(m.total);                                     // 取出显存总量并转为 double
            return true;                                                            // 读取成功
        }
        case GpuMetricId::FanSpeed: {                                               // 风扇百分比指标
            if (!pFanSpeed) return false;                                           // 如果函数指针为空则返回 false
            unsigned int pct = 0;                                                   // 保存风扇百分比的变量
            if (pFanSpeed(dev, &pct) != NVML_SUCCESS) return false;                 // 获取风扇百分比，失败则返回 false
            out = static_cast<double>(pct);                                         // 把百分比转为 double 写入输出
            return true;                                                            // 读取成功
        }
        case GpuMetricId::FanSpeedRPM: {                                            // 风扇 RPM 指标
            if (!pFanSpeedRPM) return false;                                        // 如果函数指针为空则返回 false
            nvmlFanSpeedInfo_t info{};                                              // 风扇转速信息结构体并清零
            info.version = nvmlFanSpeedInfo_v1;                                     // 填入结构体版本号
            info.fan = 0;                                                           // 指定读取 0 号风扇
            if (pFanSpeedRPM(dev, &info) != NVML_SUCCESS) return false;             // 获取风扇转速信息，失败则返回 false
            out = static_cast<double>(info.speed);                                  // 把转速转为 double 写入输出
            return true;                                                            // 读取成功
        }
        case GpuMetricId::Power: {                                                  // 当前功耗指标
            if (!pPower) return false;                                              // 如果函数指针为空则返回 false
            unsigned int mw = 0;                                                    // 保存毫瓦单位的功耗值
            if (pPower(dev, &mw) != NVML_SUCCESS) return false;                     // 获取当前功耗，失败则返回 false
            out = static_cast<double>(mw) / 1000.0;                                 // 把毫瓦转换为瓦特
            return true;                                                            // 读取成功
        }
        case GpuMetricId::PowerLimit: {                                             // 功耗上限指标
            if (!pPowerLimit) return false;                                         // 如果函数指针为空则返回 false
            unsigned int mw = 0;                                                    // 保存毫瓦单位的功耗上限
            if (pPowerLimit(dev, &mw) != NVML_SUCCESS) return false;                // 获取强制功耗上限，失败则返回 false
            out = static_cast<double>(mw) / 1000.0;                                 // 把毫瓦转换为瓦特
            return true;                                                            // 读取成功
        }
        default:                                                                    // 其他指标
            return false;                                                           // 不支持的指标返回 false
        }
    }

private:
    NvmlCaller() = default;                                                         // 私有默认构造函数，防止外部直接实例化

    template<typename T>                                                            // 用于把 GetProcAddress 结果转换为具体函数指针类型的模板
    T Resolve(const char* name) const                                               // 按函数名解析地址并转换类型
    {
        return reinterpret_cast<T>(GetProcAddress(m_hMod, name));                   // 获取地址并重新解释为指定函数指针类型
    }

    using tInit        = nvmlReturn_t(*)();                                         // 定义 nvmlInit_v2 的函数指针类型
    using tShutdown    = nvmlReturn_t(*)();                                         // 定义 nvmlShutdown 的函数指针类型
    using tDevCount    = nvmlReturn_t(*)(unsigned int*);                            // 定义 nvmlDeviceGetCount_v2 的函数指针类型
    using tHandle      = nvmlReturn_t(*)(unsigned int, nvmlDevice_t*);              // 定义 nvmlDeviceGetHandleByIndex_v2 的函数指针类型
    using tUtil        = nvmlReturn_t(*)(nvmlDevice_t, nvmlUtilization_t*);         // 定义 nvmlDeviceGetUtilizationRates 的函数指针类型
    using tClock       = nvmlReturn_t(*)(nvmlDevice_t, nvmlClockType_t, unsigned int*); // 定义 nvmlDeviceGetClockInfo 的函数指针类型
    using tMaxClock    = nvmlReturn_t(*)(nvmlDevice_t, nvmlClockType_t, unsigned int*); // 定义 nvmlDeviceGetMaxClockInfo 的函数指针类型
    using tTemp        = nvmlReturn_t(*)(nvmlDevice_t, nvmlTemperatureSensors_t, unsigned int*); // 定义 nvmlDeviceGetTemperature 的函数指针类型
    using tMemInfo     = nvmlReturn_t(*)(nvmlDevice_t, nvmlMemory_t*);              // 定义 nvmlDeviceGetMemoryInfo 的函数指针类型
    using tFanSpeed    = nvmlReturn_t(*)(nvmlDevice_t, unsigned int*);              // 定义 nvmlDeviceGetFanSpeed 的函数指针类型
    using tFanSpeedRPM = nvmlReturn_t(*)(nvmlDevice_t, nvmlFanSpeedInfo_t*);        // 定义 nvmlDeviceGetFanSpeedRPM 的函数指针类型
    using tPower       = nvmlReturn_t(*)(nvmlDevice_t, unsigned int*);              // 定义 nvmlDeviceGetPowerUsage 的函数指针类型
    using tPowerLimit  = nvmlReturn_t(*)(nvmlDevice_t, unsigned int*);              // 定义 nvmlDeviceGetEnforcedPowerLimit 的函数指针类型

    HMODULE    m_hMod      = nullptr;                                               // 动态加载的 nvml.dll 模块句柄
    uint32_t   m_nDev      = 0;                                                     // NVML 枚举到的设备数量
    bool       m_attempted = false;                                                 // 是否已经尝试过初始化

    tInit        pInit        = nullptr;                                            // nvmlInit_v2 函数指针
    tShutdown    pShutdown    = nullptr;                                            // nvmlShutdown 函数指针
    tDevCount    pDevCount    = nullptr;                                            // nvmlDeviceGetCount_v2 函数指针
    tHandle      pHandle      = nullptr;                                            // nvmlDeviceGetHandleByIndex_v2 函数指针
    tUtil        pUtil        = nullptr;                                            // nvmlDeviceGetUtilizationRates 函数指针
    tClock       pClock       = nullptr;                                            // nvmlDeviceGetClockInfo 函数指针
    tMaxClock    pMaxClock    = nullptr;                                            // nvmlDeviceGetMaxClockInfo 函数指针
    tTemp        pTemp        = nullptr;                                            // nvmlDeviceGetTemperature 函数指针
    tMemInfo     pMemInfo     = nullptr;                                            // nvmlDeviceGetMemoryInfo 函数指针
    tFanSpeed    pFanSpeed    = nullptr;                                            // nvmlDeviceGetFanSpeed 函数指针
    tFanSpeedRPM pFanSpeedRPM = nullptr;                                            // nvmlDeviceGetFanSpeedRPM 函数指针
    tPower       pPower       = nullptr;                                            // nvmlDeviceGetPowerUsage 函数指针
    tPowerLimit  pPowerLimit  = nullptr;                                            // nvmlDeviceGetEnforcedPowerLimit 函数指针
};
