#include "app_main.h"

#include "cdc_uart.hpp"
#include "libxr.hpp"
#include "main.h"
#include "stm32_adc.hpp"
#include "stm32_can.hpp"
#include "stm32_canfd.hpp"
#include "stm32_dac.hpp"
#include "stm32_flash.hpp"
#include "stm32_gpio.hpp"
#include "stm32_i2c.hpp"
#include "stm32_power.hpp"
#include "stm32_pwm.hpp"
#include "stm32_spi.hpp"
#include "stm32_timebase.hpp"
#include "stm32_uart.hpp"
#include "stm32_usb_dev.hpp"
#include "stm32_watchdog.hpp"
#include "flash_map.hpp"

using namespace LibXR;

/* User Code Begin 1 */
#include "application/system_monitor/system_monitor_task.hpp"
#include "logger.hpp"
#include "managers/system_monitor/system_monitor_manager.hpp"
#include "modules/system_monitor/system_monitor_probe.hpp"

// 串口运行时缓冲区：统一放到 AXI SRAM。
// UART8 作为 CLI，发送缓冲区增大到 2048 字节。
static uint8_t uart8_tx_buf[2048] __attribute__((section(".axi_ram")));
static uint8_t uart8_rx_buf[128] __attribute__((section(".axi_ram")));
static uint8_t usart1_tx_buf[128] __attribute__((section(".axi_ram")));
static uint8_t usart1_rx_buf[128] __attribute__((section(".axi_ram")));
/* User Code End 1 */
// NOLINTBEGIN
// clang-format off
/* External HAL Declarations */
extern TIM_HandleTypeDef htim1;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart8;

extern "C" void app_main(void) {
  // clang-format on
  // NOLINTEND
  /* User Code Begin 2 */

  /* User Code End 2 */
  // clang-format off
  // NOLINTBEGIN
  // ---------------------------------------------------------------------------
  // 平台初始化
  // ---------------------------------------------------------------------------
  STM32TimerTimebase timebase(&htim1);
  PlatformInit(2, 4096);  // Timer 任务优先级=2，栈深=4096 words(16KB)。
  STM32PowerManager power_manager;

  // ---------------------------------------------------------------------------
  // GPIO 资源
  // ---------------------------------------------------------------------------
  /* GPIO Configuration */
  STM32GPIO PE9(GPIOE, GPIO_PIN_9);

  // ---------------------------------------------------------------------------
  // UART 资源
  // ---------------------------------------------------------------------------
  STM32UART uart8(&huart8,
                  uart8_rx_buf, uart8_tx_buf, 5);

  STM32UART usart1(&huart1,
                   usart1_rx_buf, usart1_tx_buf, 5);

  // ---------------------------------------------------------------------------
  // 终端路由
  // ---------------------------------------------------------------------------
  // UART8 作为 CLI 输入输出通道。
  /* Terminal Configuration */
  STDIO::read_ = uart8.read_port_;
  STDIO::write_ = uart8.write_port_;

  // clang-format on
  // NOLINTEND
  /* User Code Begin 3 */
  // ========================================================================
  // 创建 Module 层实例
  // ========================================================================
  static ::Module::SystemMonitorProbe system_monitor_probe;

  // ========================================================================
  // 创建 Manager 层实例
  // ========================================================================
  static ::Manager::SystemMonitorManager system_monitor_manager(
      &system_monitor_probe);

  // ========================================================================
  // 配置 Manager 阈值策略
  // ========================================================================
  ::Manager::SystemMonitorPolicy monitor_policy;
  monitor_policy.min_stack_high_watermark_words = 96;       // 单位：word，约 384B。
  monitor_policy.min_free_heap_bytes = 8U * 1024U;          // 单位：byte，8KB。
  system_monitor_manager.SetPolicy(monitor_policy);

  // ========================================================================
  // 创建 Application 任务实例（独立线程）
  // ========================================================================
  ::Application::SystemMonitorTask::Config monitor_config;
  monitor_config.heartbeat_interval_ms = 500;                // 心跳周期 500ms。
  monitor_config.report_interval_cycles = 10;                // 每 10 个心跳周期打印一次状态。
  monitor_config.priority = static_cast<uint32_t>(Thread::Priority::LOW);
  monitor_config.stack_size_words = 1024;                    // 1024 words = 4KB。

  static ::Application::SystemMonitorTask system_monitor_task(
      &system_monitor_manager, &PE9, monitor_config);

  // ========================================================================
  // 启动 Application 任务
  // ========================================================================
  const ErrorCode monitor_start_err = system_monitor_task.Start();
  if (monitor_start_err != ErrorCode::OK) {
    XR_LOG_ERROR("System monitor start failed: %d",
                 static_cast<int>(monitor_start_err));
  }

    // ========================================================================
    // 主循环（空闲）
    // ========================================================================

    while (true)
    {
        Thread::Sleep(UINT32_MAX);
    }
  /* User Code End 3 */
}
