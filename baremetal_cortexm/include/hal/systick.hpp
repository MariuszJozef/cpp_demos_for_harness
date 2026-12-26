#pragma once
// Controls the standard 24-bit timer built into every ARM Cortex-M core (0xE000E010 is fixed across all Cortex-M chips).

#include <cstdint>
#include "hal/register.hpp"

namespace hal {

    struct SysTick {
        using CTRL = Register<0xE000E010>;
        using LOAD = Register<0xE000E014>;
        using VAL  = Register<0xE000E018>;

        static constexpr std::uint32_t CTRL_ENABLE    = (1U << 0);
        static constexpr std::uint32_t CTRL_TICKINT   = (1U << 1);
        static constexpr std::uint32_t CTRL_CLKSOURCE = (1U << 2);

        static void init(std::uint32_t reload_ticks) noexcept {
            CTRL::write(0);                         // Disable SysTick
            LOAD::write(reload_ticks - 1U);         // Set reload value
            VAL::write(0);                          // Clear current counter
            CTRL::write(CTRL_CLKSOURCE | CTRL_TICKINT | CTRL_ENABLE);
        }
    };

} // namespace hal
