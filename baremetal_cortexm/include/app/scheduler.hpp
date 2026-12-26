#pragma once

#include <cstdint>

namespace app {

    template <typename Callback>
    class PeriodicTask {
    public:
        constexpr PeriodicTask(std::uint32_t interval_ms, Callback cb) noexcept
            : interval_(interval_ms), last_run_(0), callback_(cb) {}

        void poll(std::uint32_t now) noexcept {
            if ((now - last_run_) >= interval_) {
                last_run_ = now;
                callback_();
            }
        }

    private:
        std::uint32_t interval_;
        std::uint32_t last_run_;
        Callback callback_;
    };

} // namespace app
