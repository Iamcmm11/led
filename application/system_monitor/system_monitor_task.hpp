#pragma once

#include <cstdint>

#include "gpio.hpp"
#include "libxr.hpp"
#include "managers/system_monitor/system_monitor_manager.hpp"

// Application 层：
// 运行系统监控线程，执行心跳和周期状态上报。
namespace Application {

class SystemMonitorTask {
 public:
  struct Config {
    uint32_t heartbeat_interval_ms = 500U;  // 心跳周期（ms）
    uint32_t report_interval_cycles = 10U;  // 报告周期（按心跳计数）
    uint32_t priority = static_cast<uint32_t>(LibXR::Thread::Priority::LOW);
    uint32_t stack_size_words = 512U;       // 栈大小（word）
  };

  SystemMonitorTask(Manager::SystemMonitorManager* manager,
                    LibXR::GPIO* heartbeat_led,
                    const Config& config);

  LibXR::ErrorCode Start();
  void Stop();

  static void TaskEntry(SystemMonitorTask* self);
  void Run();

 private:
  Manager::SystemMonitorManager* manager_;
  LibXR::GPIO* heartbeat_led_;
  Config config_;
  LibXR::Thread thread_;
  volatile bool running_;
  bool led_state_;
  uint32_t cycles_;
};

}  // namespace Application
