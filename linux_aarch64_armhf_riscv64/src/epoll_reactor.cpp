#include "linux_io/epoll_reactor.hpp"

#include <array>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <sys/timerfd.h>
#include <unistd.h>

namespace linux_io {

namespace {
[[noreturn]] void throw_sys_error(const char *context) {
    throw std::runtime_error(std::string(context) + ": " + std::strerror(errno));
}
} // namespace

EpollReactor::EpollReactor() {
    epoll_fd_.reset(::epoll_create1(EPOLL_CLOEXEC));
    if (!epoll_fd_) {
        throw_sys_error("epoll_create1");
    }

    timer_fd_.reset(::timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC));
    if (!timer_fd_) {
        throw_sys_error("timerfd_create");
    }

    event_fd_.reset(::eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC));
    if (!event_fd_) {
        throw_sys_error("eventfd");
    }

    struct epoll_event ev_timer{};
    ev_timer.events = EPOLLIN;
    ev_timer.data.fd = timer_fd_.get();
    if (::epoll_ctl(epoll_fd_.get(), EPOLL_CTL_ADD, timer_fd_.get(), &ev_timer) < 0) {
        throw_sys_error("epoll_ctl(timer_fd)");
    }

    struct epoll_event ev_event{};
    ev_event.events = EPOLLIN;
    ev_event.data.fd = event_fd_.get();
    if (::epoll_ctl(epoll_fd_.get(), EPOLL_CTL_ADD, event_fd_.get(), &ev_event) < 0) {
        throw_sys_error("epoll_ctl(event_fd)");
    }
}

void EpollReactor::notify_event(std::uint64_t value) {
    const ssize_t rc = ::write(event_fd_.get(), &value, sizeof(value));
    if (rc != sizeof(value)) {
        throw_sys_error("write(event_fd)");
    }
}

void EpollReactor::arm_periodic_timer_ms(std::uint32_t interval_ms) {
    struct itimerspec spec{};
    spec.it_interval.tv_sec = interval_ms / 1000;
    spec.it_interval.tv_nsec = (interval_ms % 1000) * 1'000'000L;
    spec.it_value = spec.it_interval;

    if (::timerfd_settime(timer_fd_.get(), 0, &spec, nullptr) < 0) {
        throw_sys_error("timerfd_settime");
    }
}

ReactorStats EpollReactor::run_until_events(std::uint64_t target_events, int timeout_ms) {
    ReactorStats stats{};
    std::array<struct epoll_event, 8> events{};

    while (stats.event_signals < target_events) {
        const int n = ::epoll_wait(epoll_fd_.get(), events.data(), static_cast<int>(events.size()), timeout_ms);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            throw_sys_error("epoll_wait");
        }
        if (n == 0) {
            throw std::runtime_error("epoll_wait timed out before receiving expected events");
        }

        for (int i = 0; i < n; ++i) {
            const int ready_fd = events[i].data.fd;
            std::uint64_t counter = 0;

            if (ready_fd == timer_fd_.get()) {
                if (::read(timer_fd_.get(), &counter, sizeof(counter)) == sizeof(counter)) {
                    stats.timer_expirations += counter;
                }
            } else if (ready_fd == event_fd_.get()) {
                if (::read(event_fd_.get(), &counter, sizeof(counter)) == sizeof(counter)) {
                    stats.event_signals += 1;
                    stats.event_payload_sum += counter;
                }
            }
        }
    }

    return stats;
}

} // namespace linux_io
