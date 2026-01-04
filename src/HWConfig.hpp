#pragma once

struct DbgPres {
    bool operator()() { return true; }
};

#include "uc_log/DefaultRttComBackend.hpp"

namespace uc_log {
template<>
struct ComBackend<uc_log::Tag::User>
  : public uc_log::DefaultRttComBackend<DbgPres, 32768, 32768, rtt::BufferMode::skip> {};
}   // namespace uc_log

#include "chip/rp_common/PinConfig.hpp"

namespace Kvasir::PinConfig { constexpr ChipVariant CurrentChip = ChipVariant::RP2040; }
// need to be included first

#include "chip/Interrupt.hpp"
#include "core/core.hpp"
#include "uc_log/uc_log.hpp"

namespace HW {
static constexpr auto ClockSpeed   = 133'000'000;
static constexpr auto CrystalSpeed = 12'000'000;

struct SystickClockConfig {
    static constexpr auto clockBase = Kvasir::Systick::useProcessorClock;

    static constexpr auto clockSpeed     = ClockSpeed;
    static constexpr auto minOverrunTime = std::chrono::hours(24);
};

using SystickClock = Kvasir::Systick::SystickClockBase<SystickClockConfig>;
}   // namespace HW

namespace uc_log {
template<>
struct LogClock<uc_log::Tag::User> : public HW::SystickClock {};
}   // namespace uc_log

#include "chip/chip.hpp"

namespace HW {
using ComBackend = uc_log::ComBackend<uc_log::Tag::User>;

    namespace Pin {
        using EnableMuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin12));
        using EnableMuxHi = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin1));
        using EnableMuxLo = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin0));

        using DataMuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin13));

        using A0MuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin2));
        using A1MuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin3));
        using A2MuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin4));
        using B0MuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin5));
        using B1MuxData = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin6));

        using A0MuxHiLo = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin7));
        using A1MuxHiLo = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin8));
        using A2MuxHiLo = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin9));
        using B0MuxHiLo = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin10));
        using B1MuxHiLo = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin11));

        using uart0_tx = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin16));
        using uart0_rx = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin17));
        using Led = decltype(makePinLocation(Kvasir::Io::port0, Kvasir::Io::pin25));
    }   // namespace Pin

struct ClockSettings {
    static void coreClockInit() {
        Kvasir::DefaultClockSettings::coreClockInit<ClockSpeed, CrystalSpeed>();
    }

    static void peripheryClockInit() {
        Kvasir::DefaultClockSettings::peripheryClockInit<ClockSpeed, CrystalSpeed>();
    }
};

struct UartConfig {
    static constexpr auto clockSpeed = ClockSpeed;

    static constexpr auto instance      = 0;
    static constexpr auto rxPinLocation = Pin::uart0_rx{};
    static constexpr auto txPinLocation = Pin::uart0_tx{};
    static constexpr auto baudRate      = 115'200;
    static constexpr auto dataBits      = Kvasir::UART::DataBits::_8;
    static constexpr auto parity        = Kvasir::UART::Parity::none;
    static constexpr auto stopBits      = Kvasir::UART::StopBits::_1;
    static constexpr auto isrPriority   = 3;
};

struct Fault_CleanUpAction {
    void operator()() {
    }
};

struct PinConfig {
    static constexpr auto powerClockEnable = list(
      clear(Kvasir::Peripheral::RESETS::Registers<>::RESET::io_bank0),
      clear(Kvasir::Peripheral::RESETS::Registers<>::RESET::pads_bank0));

    static constexpr auto initStepPinConfig = list(
      makeOutput(HW::Pin::Led{}),
      makeOutput(HW::Pin::EnableMuxData{}),
      makeOutput(HW::Pin::EnableMuxHi{}),
      makeOutput(HW::Pin::EnableMuxLo{}),
      makeOutput(HW::Pin::DataMuxData{}),
      makeOutput(HW::Pin::A0MuxData{}),
      makeOutput(HW::Pin::A1MuxData{}),
      makeOutput(HW::Pin::A2MuxData{}),
      makeOutput(HW::Pin::B0MuxData{}),
      makeOutput(HW::Pin::B1MuxData{}),
      makeOutput(HW::Pin::A0MuxHiLo{}),
      makeOutput(HW::Pin::A1MuxHiLo{}),
      makeOutput(HW::Pin::A2MuxHiLo{}),
      makeOutput(HW::Pin::B0MuxHiLo{}),
      makeOutput(HW::Pin::B1MuxHiLo{})
      );
};

}   // namespace HW
