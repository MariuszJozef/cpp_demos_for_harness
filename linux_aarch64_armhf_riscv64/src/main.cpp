#include <chrono>
#include <cstdint>
#include <exception>
#include <iostream>
#include <thread>

#include "diag/glibc_diag.hpp"
#include "linux_io/epoll_reactor.hpp"

int main() {
    try {
        std::cout << "[linux_aarch64_armhf_riscv64_demo] " << diag::glibc_runtime_info() << '\n';

        const auto frames = diag::capture_backtrace(4);
        std::cout << "[linux_aarch64_armhf_riscv64_demo] Captured " << frames.size() << " stack frames\n";

        linux_io::EpollReactor reactor;
        reactor.arm_periodic_timer_ms(10); // 10 ms kernel timerfd

        constexpr std::uint64_t NUM_SIGNALS = 5;
        constexpr std::uint64_t EXPECTED_SUM = 1 + 2 + 3 + 4 + 5; // 15

        // Producer thread wakes the epoll reactor via Linux eventfd
        std::jthread producer([&reactor]() {
            for (std::uint64_t i = 1; i <= NUM_SIGNALS; ++i) {
                std::this_thread::sleep_for(std::chrono::milliseconds(15));
                reactor.notify_event(i);
            }
        });

        const auto stats = reactor.run_until_events(NUM_SIGNALS, 2000);

        if (stats.event_payload_sum != EXPECTED_SUM || stats.timer_expirations == 0) {
            std::cerr << "ERROR: Unexpected reactor stats (sum=" << stats.event_payload_sum
                      << ", timers=" << stats.timer_expirations << ")\n";
            return 1;
        }

        std::cout << "[linux_aarch64_armhf_riscv64_demo] Signals=" << stats.event_signals << " PayloadSum=" << stats.event_payload_sum
                  << " TimerTicks=" << stats.timer_expirations << " [OK]\n";
        return 0;

    } catch (const std::exception &ex) {
        std::cerr << "[linux_aarch64_armhf_riscv64_demo] FATAL: " << ex.what() << '\n';
        return 1;
    }
}
