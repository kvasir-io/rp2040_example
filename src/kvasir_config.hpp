#pragma once
// The image's config header: what the libraries look up by uc_log::Tag::User - the log sink and the log clock, both
// complete - and the chip variant. uc_log/uc_log.hpp includes it first (UC_LOG_CONFIG_HEADER, set by
// target_configure_kvasir for src/kvasir_config.hpp), so every TU that logs sees the same specialisations before any
// log line. Never include uc_log/uc_log.hpp here, directly or through another header (that is a named #error).

#include "chip/rp_common/DebuggerPresent.hpp"

#include <chip/rp_common/WaitBounds.hpp>   // Register::CpuHzCeiling<Tag::User>: the loss policy's CPU ceiling
// the chip variant: the chip headers (core/Systick.hpp, through SystickLogClock.hpp) read it
#include <chip/rp_common/PinConfig.hpp>
#include <chip/rp_common/XoscStartupConfig.hpp>

// Kvasir::Chip::part: from the chip package (chip_rp2040, KVASIR_CHIP_RP2040)

#include <kvasir/Log/SystickLogClock.hpp>
#include <uc_log/LogClock.hpp>
#include <uc_log/RttLog.hpp>

// The default, XoscMeasured, checks the crystal with the chip's frequency counter, which Wokwi's RP2040 does not have: the
// firmware would sit in that wait. XoscDelay gives the crystal a fixed start-up time instead.
template<>
struct Kvasir::Clocks::XoscStartupConfig<Kvasir::Tag::User> {
    using type = Kvasir::Clocks::XoscDelay;
};

namespace uc_log {
// 16 KB RTT rings; a dropped log line says so in the next one ("⚠ N log records lost"). MaskedRecord: the UART and DMA
// interrupts (priority 3) and SysTick (0) share a ring, so a record from an interrupt is written with interrupts masked.
template<>
struct ComBackend<uc_log::Tag::User>
  : public uc_log::RttLog<
      Kvasir::Chip::DebuggerPresent,
      uc_log::Rings<16384>,
      uc_log::IsrPolicy::MaskedRecord,
      uc_log::LossPolicy::Counted<Kvasir::Register::CpuHzCeiling<Kvasir::Tag::User>::value>> {};
}   // namespace uc_log

namespace HW {
static constexpr auto clockSpeedValue = 150'000'000;

// the core's SysTick at the processor clock, its overrun counter good for 15 years
using SystickClock = Kvasir::Log::SystickLogClock<clockSpeedValue>;
}   // namespace HW

namespace uc_log {
template<>
struct LogClock<uc_log::Tag::User> : public HW::SystickClock {};
}   // namespace uc_log
