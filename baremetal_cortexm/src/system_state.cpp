#include "app/system_state.hpp"
#include "hal/critical_section.hpp"
// Implements SystemState and allocates the single global g_state instance in .bss RAM. Notice that hal/critical_section.hpp is included only here, keeping system_state.hpp clean.

namespace app {

    // Global instance requiring constructor execution during startup
    SystemState g_state;

    SystemState::SystemState() noexcept
        : ticks_(0), lut_index_(0) {}

    void SystemState::on_tick() noexcept {
        ticks_ = ticks_ + 1U;
    }

    std::uint32_t SystemState::ticks() const noexcept {
        hal::CriticalSection lock; // Ensures atomic read on 8/16-bit or multi-word access
        return ticks_;
    }

    std::uint32_t SystemState::next_wave_sample() noexcept {
        const std::uint32_t val = WAVE_LUT[lut_index_];
        lut_index_ = (lut_index_ + 1U) % WAVE_LUT.size();
        return val;
    }

} // namespace app
