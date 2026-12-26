#pragma once
// Encapsulates Linux epoll_create1, timerfd_create, and eventfd to multiplex periodic kernel timer ticks and
// cross-thread wakeups.

#include "linux_io/fd_guard.hpp"
#include <cstdint>
#include <functional>

namespace linux_io {

struct ReactorStats {
    std::uint64_t timer_expirations{0};
    std::uint64_t event_signals{0};
    std::uint64_t event_payload_sum{0};
};

class EpollReactor {
  public:
    EpollReactor();

    // Sends an atomic 64-bit counter increment from any worker thread
    void notify_event(std::uint64_t value = 1);

    // Arms a periodic Linux kernel timerfd
    void arm_periodic_timer_ms(std::uint32_t interval_ms);

    // Runs the epoll_wait loop until target_events total signals are received
    ReactorStats run_until_events(std::uint64_t target_events, int timeout_ms = 2000);

  private:
    FdGuard epoll_fd_;
    FdGuard timer_fd_;
    FdGuard event_fd_;
};

} // namespace linux_io
