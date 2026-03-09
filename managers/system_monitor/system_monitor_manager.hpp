#pragma once

#include <cstddef>
#include <cstdint>

#include "libxr.hpp"
#include "modules/system_monitor/system_monitor_probe.hpp"

// Manager 层：
// 对 Module 层原始快照应用阈值策略，并输出健康状态。
namespace Manager {

struct SystemMonitorPolicy {
  uint32_t min_stack_high_watermark_words = 96U;  // 单位：word
  size_t min_free_heap_bytes = 8U * 1024U;        // 单位：byte
};

struct SystemMonitorReport {
  Module::SystemMonitorSnapshot snapshot;
  bool low_stack = false;
  bool low_heap = false;
  bool healthy = true;
};

class SystemMonitorManager {
 public:
  explicit SystemMonitorManager(
      Module::SystemMonitorProbe* probe,
      const SystemMonitorPolicy& policy = SystemMonitorPolicy{});

  LibXR::ErrorCode Collect(SystemMonitorReport* report);
  void SetPolicy(const SystemMonitorPolicy& policy);
  const SystemMonitorPolicy& GetPolicy() const;

 private:
  Module::SystemMonitorProbe* probe_;
  SystemMonitorPolicy policy_;
};

}  // namespace Manager
