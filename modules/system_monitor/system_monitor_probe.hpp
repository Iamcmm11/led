#pragma once

#include <cstddef>
#include <cstdint>

// Module 层：
// 负责从 FreeRTOS 采集原始运行时数据，不做策略判断。
namespace Module {

struct SystemMonitorSnapshot {
  uint32_t uptime_ms = 0;                       // 系统运行时间（ms）
  size_t free_heap_bytes = 0;                   // 当前空闲堆（byte）
  size_t min_ever_free_heap_bytes = 0;          // 历史最小空闲堆（byte）
  uint32_t task_count = 0;                      // 统计到的任务数量
  uint32_t min_stack_high_watermark_words = 0;  // 最小剩余栈（word）
  const char* min_stack_task_name = "n/a";      // 最小剩余栈对应任务名
};

class SystemMonitorProbe {
 public:
  // 采集一帧系统快照，失败返回 false。
  bool Capture(SystemMonitorSnapshot* snapshot) const;
};

}  // namespace Module
