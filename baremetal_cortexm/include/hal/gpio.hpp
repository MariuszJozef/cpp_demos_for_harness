#pragma once
// A minimal GPIO driver template parameterized by a port's base memory address.
#include <cstdint>
#include "hal/register.hpp"

namespace hal {

    template <std::uintptr_t BaseAddr>
    struct GpioPort {
        using MODER = Register<BaseAddr + 0x00>;
        using ODR   = Register<BaseAddr + 0x14>;

        static void configure_output(std::uint8_t pin) noexcept {
            const std::uint32_t shift = pin * 2U;
            MODER::clear_bits(0b11U << shift);
            MODER::set_bits(0b01U << shift); // General purpose output mode
        }

        static void toggle(std::uint8_t pin) noexcept {
            ODR::toggle_bits(1U << pin);
        }
    };

} // namespace hal
