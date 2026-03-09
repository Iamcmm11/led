#include "managers/system_monitor/system_monitor_manager.hpp"

// Manager 层实现：
// 将原始快照转换为带阈值判断的健康结果。
namespace Manager {

SystemMonitorManager::SystemMonitorManager(Module::SystemMonitorProbe* probe,
                                           const SystemMonitorPolicy& policy)
    : probe_(probe), policy_(policy) {}

LibXR::ErrorCode SystemMonitorManager::Collect(SystemMonitorReport* report) {
  if (probe_ == nullptr || report == nullptr) {
    return LibXR::ErrorCode::PTR_NULL;
  }

  // 先采集原始系统快照。
  if (!probe_->Capture(&report->snapshot)) {
    return LibXR::ErrorCode::FAILED;
  }

  // 再根据阈值策略生成健康状态。
  report->low_stack = report->snapshot.min_stack_high_watermark_words <=
                      policy_.min_stack_high_watermark_words;
  report->low_heap = report->snapshot.free_heap_bytes <= policy_.min_free_heap_bytes;
  report->healthy = !(report->low_stack || report->low_heap);
  return LibXR::ErrorCode::OK;
}

void SystemMonitorManager::SetPolicy(const SystemMonitorPolicy& policy) {
  policy_ = policy;
}

const SystemMonitorPolicy& SystemMonitorManager::GetPolicy() const {
  return policy_;
}

}  // namespace Manager
