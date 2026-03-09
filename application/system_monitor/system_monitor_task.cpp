#include "application/system_monitor/system_monitor_task.hpp"

#include "logger.hpp"
#include "thread.hpp"

// Application 层实现：
// 管理监控线程生命周期、LED 心跳和周期日志输出。
namespace Application {

SystemMonitorTask::SystemMonitorTask(Manager::SystemMonitorManager* manager,
                                     LibXR::GPIO* heartbeat_led,
                                     const Config& config)
    : manager_(manager),
      heartbeat_led_(heartbeat_led),
      config_(config),
      running_(false),
      led_state_(false),
      cycles_(0) {}

LibXR::ErrorCode SystemMonitorTask::Start() {
  if (running_) {
    return LibXR::ErrorCode::BUSY;
  }
  if (manager_ == nullptr) {
    return LibXR::ErrorCode::PTR_NULL;
  }

  running_ = true;
  thread_.Create(this, TaskEntry, "SysMon", config_.stack_size_words * 4U,
                 static_cast<LibXR::Thread::Priority>(config_.priority));
  return LibXR::ErrorCode::OK;
}

void SystemMonitorTask::Stop() {
  running_ = false;
}

void SystemMonitorTask::TaskEntry(SystemMonitorTask* self) {
  if (self != nullptr) {
    self->Run();
  }
}

void SystemMonitorTask::Run() {
  XR_LOG_INFO("[SysMon] task started");

  const uint32_t heartbeat_period =
      (config_.heartbeat_interval_ms == 0U) ? 1U : config_.heartbeat_interval_ms;
  const uint32_t report_cycles =
      (config_.report_interval_cycles == 0U) ? 1U : config_.report_interval_cycles;

  LibXR::MillisecondTimestamp last_wakeup(LibXR::Thread::GetTime());
  while (running_) {
    led_state_ = !led_state_;
    if (heartbeat_led_ != nullptr) {
      heartbeat_led_->Write(led_state_);
    }

    if ((cycles_ % report_cycles) == 0U) {
      Manager::SystemMonitorReport report;
      if (manager_->Collect(&report) == LibXR::ErrorCode::OK) {
        XR_LOG_INFO("[SysMon] up=%lu ms tasks=%lu heap=%luB(min=%luB) stack_min=%luw@%s",
                    static_cast<unsigned long>(report.snapshot.uptime_ms),
                    static_cast<unsigned long>(report.snapshot.task_count),
                    static_cast<unsigned long>(report.snapshot.free_heap_bytes),
                    static_cast<unsigned long>(report.snapshot.min_ever_free_heap_bytes),
                    static_cast<unsigned long>(report.snapshot.min_stack_high_watermark_words),
                    report.snapshot.min_stack_task_name);

        if (report.low_stack) {
          XR_LOG_WARN("[SysMon] low stack watermark: %lu words (policy <= %lu words)",
                      static_cast<unsigned long>(report.snapshot.min_stack_high_watermark_words),
                      static_cast<unsigned long>(manager_->GetPolicy().min_stack_high_watermark_words));
        }
        if (report.low_heap) {
          XR_LOG_WARN("[SysMon] low free heap: %luB (policy <= %luB)",
                      static_cast<unsigned long>(report.snapshot.free_heap_bytes),
                      static_cast<unsigned long>(manager_->GetPolicy().min_free_heap_bytes));
        }
      } else {
        XR_LOG_WARN("[SysMon] collect snapshot failed");
      }
    }

    ++cycles_;
    LibXR::Thread::SleepUntil(last_wakeup, heartbeat_period);
  }

  XR_LOG_INFO("[SysMon] task stopped");
}

}  // namespace Application
