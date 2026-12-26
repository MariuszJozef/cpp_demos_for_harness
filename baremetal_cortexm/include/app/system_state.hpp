#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace app {

    // Compile-time calculation of a 16-step parabolic wave table (stored in Flash)
    constexpr auto generate_lut() {
        std::array<std::uint32_t, 16> table{};
        for (std::size_t i = 0; i < table.size(); ++i) {
            std::size_t x = (i < 8) ? i : (15 - i);
            table[i] = (x * x) * 10U;
        }
        return table;
    }

    constexpr auto WAVE_LUT = generate_lut();

    class SystemState {
    public:
        SystemState() noexcept;

        void on_tick() noexcept;
        std::uint32_t ticks() const noexcept;
        std::uint32_t next_wave_sample() noexcept;

    private:
        volatile std::uint32_t ticks_;
        std::size_t lut_index_;
    };

    // Declaration of the global instance (defined in src/system_state.cpp)
    extern SystemState g_state;

} // namespace app
