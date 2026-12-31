#pragma once
#include "HWConfig.hpp"
///

#include <kvasir/Runtime/Standard.hpp>
#include <kvasir/StartUp/StartUp.hpp>

using Clock = HW::SystickClock;

struct DmaConfig {
    static constexpr auto numberOfChannels     = 1;
    static constexpr auto callbackFunctionSize = 4;
    static constexpr auto isrPriority          = 3;
};

using Dma = Kvasir::DMA::DmaBase<DmaConfig>;

// transmits by DMA; received bytes wait in a queue of 256
using Uart = Kvasir::UART::
  UartBehavior<HW::UartConfig, Clock, Dma, Dma::Channel::ch0, Dma::Priority::low, 256>;

// Runtime::Standard: the fault handler, the stack protector, a boot-loop guard and the boot report
using Startup = Kvasir::Startup::Startup<HW::ClockSettings,
                                         Clock,
                                         HW::ComBackend,
                                         Kvasir::Runtime::Standard<Clock>,
                                         HW::PinConfig,
                                         Dma,
                                         Uart>;
