// AGPUInfo.cpp                                                                     Rainmeter AMD GPU 插件主文件

#include <Windows.h>                                                                // 引入 Windows API 基础定义与函数声明
#include <atomic>                                                                   // 引入 C++ 原子操作类型，用于线程间状态同步
#include <mutex>                                                                    // 引入互斥锁类型，用于保护共享快照
#include <cstdio>                                                                   // 引入 C 标准输入输出函数声明
#include <cstring>                                                                  // 引入 C 字符串操作函数声明

#include "CallADLX.h"                                                               // 引入 ADLX 封装头文件，提供 GpuMetricId 与 AdlxCaller
#include "CallADL2.h"                                                               // 引入 ADL2 封装头文件，提供 Adl2Caller
#include "../API/Rainmeter/RainmeterAPI.h"                                          // 引入 Rainmeter 插件接口声明

static constexpr DWORD COLLECT_INTERVAL_MS = 500;                                   // 采集线程两次采集之间的等待周期，单位毫秒
static constexpr uint32_t MAX_GPUS = 16;                                            // 快照数组支持的 GPU 上限，避免动态扩容
static constexpr uint32_t METRIC_COUNT = static_cast<uint32_t>(GpuMetricId::COUNT); // 指标总数，由 GpuMetricId 枚举末尾 COUNT 决定

struct Snapshot                                                                     // 定义一个快照结构，存放所有 GPU 的所有指标
{
    double value[MAX_GPUS][METRIC_COUNT] = {};                                      // 每个 GPU 每个指标的值，二维数组按 MAX_GPUS 与 METRIC_COUNT 静态分配
    bool   valid[MAX_GPUS][METRIC_COUNT] = {};                                      // 每个 GPU 每个指标是否成功读取的标志
};

static std::mutex            g_snapshotMutex;                                       // 保护共享快照读写的互斥锁
static Snapshot              g_snapshot;                                            // 后台线程写入、Measure 线程读取的共享快照对象
static std::atomic<int>      g_gpuUsers{ 0 };                                       // 当前活跃 Measure 实例数量，用于管理后端生命周期
static std::atomic<bool>     g_running{ false };                                    // 采集线程是否继续运行的标志
static std::atomic<bool>     g_abandoned{ false };                                  // 采集线程已被放弃，永久不再重启
static std::atomic<uint32_t> g_deviceCount{ 0 };                                    // 已枚举到的 GPU 数量，供 Update 做越界判断
static HANDLE                g_hThread    = nullptr;                                // 采集线程句柄
static HANDLE                g_hWakeEvent = nullptr;                                // 用于唤醒采集线程的事件句柄

struct MeasureData                                                                  // 每个 Measure 实例保存的私有数据
{
    uint32_t    device = 0;                                                         // 配置指定的 GPU 序号，默认 0
    GpuMetricId metric = GpuMetricId::Temperature;                                  // 配置指定的指标类型，默认温度
    bool        valid  = false;                                                     // 当前 Measure 的配置是否有效
};

static bool ParseMetric(LPCWSTR name, GpuMetricId& out)                             // 将配置项中的指标名字符串映射为 GpuMetricId 枚举
{
    struct Entry { LPCWSTR name; GpuMetricId id; };                                 // 定义名称与枚举的对应表项结构
    static const Entry entries[] = {                                                // 静态对应表，包含所有支持的指标名
        { L"Usage",             GpuMetricId::Usage },                               // Usage 映射到使用率
        { L"CoreClock",         GpuMetricId::CoreClock },                           // CoreClock 映射到核心频率
        { L"MemoryClock",       GpuMetricId::MemoryClock },                         // MemoryClock 映射到显存频率
        { L"Temperature",       GpuMetricId::Temperature },                         // Temperature 映射到核心温度
        { L"HotspotTemperature", GpuMetricId::HotspotTemperature },                 // HotspotTemperature 映射到热点温度
        { L"MemoryTemperature", GpuMetricId::MemoryTemperature },                   // MemoryTemperature 映射到显存温度
        { L"IntakeTemperature", GpuMetricId::IntakeTemperature },                   // IntakeTemperature 映射到进气温度
        { L"VramUsed",          GpuMetricId::VramUsed },                            // VramUsed 映射到已用显存
        { L"VramTotal",         GpuMetricId::VramTotal },                           // VramTotal 映射到显存总量
        { L"FanSpeed",          GpuMetricId::FanSpeed },                            // FanSpeed 映射到风扇转速百分比
        { L"FanSpeedRPM",       GpuMetricId::FanSpeedRPM },                         // FanSpeedRPM 映射到风扇转速 RPM
        { L"Power",             GpuMetricId::Power },                               // Power 映射到当前功耗
    };
    for (const auto& e : entries) {                                                 // 遍历对应表逐项比较
        if (_wcsicmp(name, e.name) == 0) {                                          // 忽略大小写比较配置名与表项名
            out = e.id;                                                             // 匹配成功时把对应枚举写入输出参数
            return true;                                                            // 返回解析成功
        }
    }
    return false;                                                                   // 遍历结束仍未匹配，返回解析失败
}

static bool ReadMetricMerged(uint32_t device, GpuMetricId metric, double& out)      // 按合并策略从 ADLX 或 ADL2 读取一个指标
{
    if (AdlxCaller::Instance().Read(device, metric, out)) return true;              // 先尝试 ADLX 主路径
    if (Adl2Caller::Instance().Read(device, metric, out)) return true;              // ADLX 失败后尝试 ADL2 兜底
    return false;                                                                   // 两个后端都失败，返回读取失败
}

static void CollectAll()                                                            // 采集所有设备的所有指标并更新共享快照
{
    Snapshot local;                                                                 // 创建本地快照，先在锁外填充数据
    const uint32_t devCount = g_deviceCount.load();                                 // 读取当前 GPU 数量
    for (uint32_t dev = 0; dev < devCount; ++dev) {                                 // 遍历每个 GPU
        for (uint32_t m = 0; m < METRIC_COUNT; ++m) {                               // 遍历每个指标
            double v = 0;                                                           // 暂存本次读取结果
            if (ReadMetricMerged(dev, static_cast<GpuMetricId>(m), v)) {            // 按合并策略读取该 GPU 的该指标
                local.value[dev][m] = v;                                            // 读取成功，把值写入本地快照
                local.valid[dev][m] = true;                                         // 读取成功，把有效标志置为 true
            }
        }
    }
    {
        std::lock_guard<std::mutex> lock(g_snapshotMutex);                          // 进入作用域时锁定互斥锁，离开时自动释放
        g_snapshot = local;                                                         // 把本地快照整体拷贝到共享快照
    }
}

static DWORD WINAPI CollectorThread(LPVOID)                                         // 采集线程入口函数
{
    while (g_running.load()) {                                                      // 只要运行标志为 true 就持续循环
        CollectAll();                                                               // 执行一次全量采集
        WaitForSingleObject(g_hWakeEvent, COLLECT_INTERVAL_MS);                     // 等待唤醒事件或采集周期到期，可被提前唤醒
    }
    return 0;                                                                       // 线程退出时返回 0
}

static void PinModule()                                                             // 将本 DLL 永久 pin 住，防止卸载后代码页被取消映射
{
    HMODULE self = nullptr;                                                         // 接收模块句柄
    if (!GetModuleHandleExW(                                                        // 调用 GetModuleHandleExW 获取并 pin 模块
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN, // 按地址查找并 pin
            reinterpret_cast<LPCWSTR>(&PinModule),                                  // 使用本函数地址定位模块
            &self))                                                                 // 输出模块句柄
    {
        RmLog(LOG_WARNING, L"[AGPUInfo] Failed to pin module; DLL may unload while collector thread is alive"); // 记录 pin 失败日志
    }
}

static void StartCollector()                                                        // 创建采集线程及其唤醒事件
{
    if (g_abandoned.load()) {                                                       // 如果已放弃过采集
        RmLog(LOG_WARNING, L"[AGPUInfo] Collector was abandoned earlier; not restarting"); // 记录不再重启日志
        return;                                                                     // 不再启动第二条线程
    }

    g_running.store(true);                                                          // 先把运行标志置为 true
    g_hWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);                    // 创建自动重置、初始无信号的事件对象
    if (!g_hWakeEvent) {                                                            // 如果事件创建失败
        g_running.store(false);                                                     // 恢复运行标志为 false
        RmLog(LOG_ERROR, L"[AGPUInfo] Failed to create collector event");           // 记录事件创建失败日志
        return;                                                                     // 直接返回，不创建线程
    }

    g_hThread = CreateThread(nullptr, 0, CollectorThread, nullptr, 0, nullptr);     // 创建采集线程
    if (!g_hThread) {                                                               // 如果线程创建失败
        CloseHandle(g_hWakeEvent); g_hWakeEvent = nullptr;                          // 关闭已创建的事件句柄
        g_running.store(false);                                                     // 恢复运行标志为 false
        RmLog(LOG_ERROR, L"[AGPUInfo] Failed to create collector thread");          // 记录线程创建失败日志
        return;                                                                     // 直接返回
    }
    SetThreadPriority(g_hThread, THREAD_PRIORITY_BELOW_NORMAL);                     // 降低采集线程优先级，减少对 UI 线程的影响
}

static bool StopCollector()                                                         // 停止采集线程并等待其退出；true 表示已安全退出
{
    if (g_abandoned.load()) {                                                       // 之前已经放弃过清理
        return false;                                                               // 直接返回 false，不再碰后端状态
    }

    if (!g_hThread) {                                                               // 如果采集线程句柄为空
        if (g_hWakeEvent) {                                                         // 如果唤醒事件仍然存在
            CloseHandle(g_hWakeEvent);                                              // 关闭唤醒事件句柄
            g_hWakeEvent = nullptr;                                                 // 重置事件句柄指针
        }
        g_running.store(false);                                                     // 确保运行标志为 false
        return true;                                                                // 视为已安全停止
    }

    g_running.store(false);                                                         // 置运行标志为 false，通知线程退出循环
    SetEvent(g_hWakeEvent);                                                         // 触发事件，唤醒可能正在等待的采集线程

    DWORD wr = WaitForSingleObject(g_hThread, 3000);                                // 等待线程最多 3000 毫秒
    if (wr == WAIT_TIMEOUT) {                                                       // 如果等待超时，说明线程可能正在驱动调用中
        g_abandoned.store(true);                                                    // 置放弃标志，阻止后续再启动线程
        PinModule();                                                                // pin 模块，保证孤儿线程执行的本 DLL 代码页不被取消映射
        {
            std::lock_guard<std::mutex> lock(g_snapshotMutex);                      // 进入作用域时锁定互斥锁
            g_snapshot = Snapshot{};                                                // 清空快照，让后续 measure 返回 -1
        }
        RmLog(LOG_WARNING, L"[AGPUInfo] Collector stuck in driver call; module pinned, abandoning cleanup"); // 记录警告日志
        g_hThread = nullptr;                                                        // 放弃线程句柄，不关闭
        return false;                                                               // 返回 false，调用方跳过 Shutdown
    }

    CloseHandle(g_hThread);                                                         // 线程已退出，关闭线程句柄
    g_hThread = nullptr;                                                            // 重置线程句柄指针
    CloseHandle(g_hWakeEvent);                                                      // 关闭唤醒事件句柄
    g_hWakeEvent = nullptr;                                                         // 重置事件句柄指针
    return true;                                                                    // 返回已安全停止
}

PLUGIN_EXPORT void Initialize(void** data, void* rm)                                // Rainmeter 创建 Measure 时的回调
{
    MeasureData* m = new MeasureData;                                               // 分配一个 MeasureData 实例
    *data = m;                                                                      // 把实例指针交还给 Rainmeter

    int dev = RmReadInt(rm, L"Device", 0);                                          // 读取 Device 配置，默认 0
    if (dev < 0) dev = 0;                                                           // 若配置为负数则钳制为 0
    m->device = static_cast<uint32_t>(dev);                                         // 把设备序号保存到实例数据

    LPCWSTR infoType = RmReadString(rm, L"InfoType", L"Temperature");               // 读取 InfoType 配置，默认 Temperature
    m->valid = ParseMetric(infoType, m->metric);                                    // 尝试把指标名解析为枚举
    if (!m->valid) {                                                                // 如果解析失败
        RmLogF(rm, LOG_ERROR, L"[AGPUInfo] Invalid InfoType, falling back to Temperature"); // 记录带 Measure 来源的错误日志
        m->metric = GpuMetricId::Temperature;                                       // 回退为温度指标
        m->valid = true;                                                            // 标记配置已回退为有效状态
    }

    if (g_gpuUsers.fetch_add(1) == 0) {                                             // 原子递增用户计数，若之前为 0 则执行首次初始化
        AdlxCaller::Instance().Initialize();                                        // 初始化 ADLX 后端
        Adl2Caller::Instance().Initialize();                                        // 初始化 ADL2 后端

        uint32_t adlxCount = AdlxCaller::Instance().IsAvailable()                   // 计算 ADLX 报告的设备数量
            ? AdlxCaller::Instance().GetDeviceCount() : 0;                          // 可用则取设备数，否则为 0
        uint32_t adl2Count = Adl2Caller::Instance().IsAvailable()                   // 计算 ADL2 报告的设备数量
            ? Adl2Caller::Instance().GetDeviceCount() : 0;                          // 可用则取设备数，否则为 0

        g_deviceCount.store(adlxCount > adl2Count ? adlxCount : adl2Count);         // 取两个后端设备数的较大值作为总设备数

        if (g_deviceCount.load() > 0) {                                             // 如果至少有一个设备
            StartCollector();                                                       // 启动后台采集线程
        } else {                                                                    // 如果没有可用设备
            RmLog(LOG_ERROR, L"[AGPUInfo] No AMD GPU backend available");           // 记录没有可用后端的错误日志
        }
    }
}

PLUGIN_EXPORT void Reload(void* data, void* rm, double* maxValue)                    // Rainmeter 重新加载配置或首次加载时的回调
{
    MeasureData* m = static_cast<MeasureData*>(data);                               // 取回 MeasureData 指针

    int dev = RmReadInt(rm, L"Device", 0);                                          // 重新读取 Device 配置
    m->device = static_cast<uint32_t>(dev < 0 ? 0 : dev);                           // 钳制并保存设备序号
    LPCWSTR infoType = RmReadString(rm, L"InfoType", L"Temperature");               // 重新读取 InfoType 配置
    if (!ParseMetric(infoType, m->metric)) {                                        // 尝试解析指标名
        RmLogF(rm, LOG_ERROR, L"[AGPUInfo] Invalid InfoType on reload, falling back"); // 解析失败则记录日志
        m->metric = GpuMetricId::Temperature;                                       // 回退为温度指标
    }
    m->valid = true;                                                                // 标记配置有效

    switch (m->metric) {                                                            // 根据指标类型决定 maxValue
    case GpuMetricId::Usage:                                                        // 使用率是指标之一
    case GpuMetricId::FanSpeed:                                                     // 风扇百分比同样按百分制
        *maxValue = 100.0;                                                          // 把最大值设置为 100
        break;                                                                      // 结束该分支
    default:                                                                        // 其他指标不做设置
        break;                                                                      // 结束默认分支
    }
}

PLUGIN_EXPORT double Update(void* data)                                             // Rainmeter 每次刷新时获取测量值的回调
{
    MeasureData* m = static_cast<MeasureData*>(data);                               // 取回 MeasureData 指针
    if (!m->valid) return -1.0;                                                     // 配置无效时返回 -1

    const uint32_t devCount = g_deviceCount.load();                                 // 读取当前设备总数
    if (m->device >= devCount) return -1.0;                                         // 设备序号越界时返回 -1

    const uint32_t mi = static_cast<uint32_t>(m->metric);                           // 把指标枚举转换成数组下标
    std::lock_guard<std::mutex> lock(g_snapshotMutex);                              // 锁定互斥锁保护快照读取
    if (g_snapshot.valid[m->device][mi])                                            // 如果该设备该指标的数据有效
        return g_snapshot.value[m->device][mi];                                     // 返回快照中的值

    return -1.0;                                                                    // 数据无效时返回 -1
}

PLUGIN_EXPORT void Finalize(void* data)                                             // Rainmeter 销毁 Measure 时的回调
{
    delete static_cast<MeasureData*>(data);                                         // 释放 MeasureData 实例

    if (g_gpuUsers.fetch_sub(1) == 1) {                                             // 原子递减用户计数，若之前为 1 则是最后一个用户
        if (StopCollector()) {                                                      // 先停止采集线程，成功后再释放后端
            AdlxCaller::Instance().Shutdown();                                      // 释放 ADLX 后端
            Adl2Caller::Instance().Shutdown();                                      // 释放 ADL2 后端
        }
        g_deviceCount.store(0);                                                     // 把设备数量清零
    }
}

PLUGIN_EXPORT LPCWSTR GetPluginName()                                               // 返回插件名称
{
    return L"AGPUInfo";                                                             // 插件名称字符串
}

PLUGIN_EXPORT LPCWSTR GetPluginVersion()                                            // 返回插件版本
{
    return L"1.0.2";                                                                // 版本号字符串
}
