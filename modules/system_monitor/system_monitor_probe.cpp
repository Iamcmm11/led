#include "system_monitor/system_monitor_probe.hpp"

#include <cstring>
#include <limits>

extern "C" {
#include "FreeRTOS.h"
#include "task.h"
}

#include "thread.hpp"

// Module 层实现：
// 通过 FreeRTOS API 获取底层运行时状态。
namespace Module {
namespace {

// 过滤固定系统线程，避免其小栈配置长期触发业务告警。
bool ShouldIgnoreForStackAlert(const char* task_name) {
  if (task_name == nullptr) {
    return false;
  }
  return std::strcmp(task_name, "EthIf") == 0;
}

}  // namespace

bool SystemMonitorProbe::Capture(SystemMonitorSnapshot* snapshot) const {
  if (snapshot == nullptr) {
    return false;
  }

  snapshot->uptime_ms = LibXR::Thread::GetTime();
  snapshot->free_heap_bytes = static_cast<size_t>(xPortGetFreeHeapSize());
  snapshot->min_ever_free_heap_bytes =
      static_cast<size_t>(xPortGetMinimumEverFreeHeapSize());
  snapshot->task_count = 0;
  snapshot->min_stack_high_watermark_words =
      std::numeric_limits<uint32_t>::max();
  snapshot->min_stack_task_name = "n/a";

  // 放到静态区，避免在监控任务栈上分配大数组导致栈紧张。
  // 当前仅由系统监控任务调用，按单调用者使用。
  static TaskStatus_t task_status[24];
  UBaseType_t task_count = uxTaskGetNumberOfTasks();
  if (task_count > 24U) {
    task_count = 24U;
  }

  const UBaseType_t captured = uxTaskGetSystemState(task_status, task_count, nullptr);
  snapshot->task_count = static_cast<uint32_t>(captured);

  if (captured == 0U) {
    snapshot->min_stack_high_watermark_words = 0;
    return false;
  }

  bool found_stack_candidate = false;
  for (UBaseType_t i = 0; i < captured; ++i) {
    if (ShouldIgnoreForStackAlert(task_status[i].pcTaskName)) {
      continue;
    }

    const uint32_t high_watermark =
        static_cast<uint32_t>(task_status[i].usStackHighWaterMark);
    if (high_watermark < snapshot->min_stack_high_watermark_words) {
      found_stack_candidate = true;
      snapshot->min_stack_high_watermark_words = high_watermark;
      snapshot->min_stack_task_name = task_status[i].pcTaskName;
    }
  }

  if (!found_stack_candidate) {
    snapshot->min_stack_high_watermark_words =
        std::numeric_limits<uint32_t>::max();
    snapshot->min_stack_task_name = "n/a";
  }

  return true;
}

}  // namespace Module
