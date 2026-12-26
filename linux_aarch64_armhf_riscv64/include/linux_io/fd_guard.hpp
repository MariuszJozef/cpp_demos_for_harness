#pragma once
// RAII wrapper for Linux file descriptors so epoll, timerfd, and eventfd handles never leak.

#include <unistd.h>
#include <utility>

namespace linux_io {

class FdGuard {
  public:
    FdGuard() noexcept : fd_(-1) {}
    explicit FdGuard(int fd) noexcept : fd_(fd) {}

    ~FdGuard() noexcept { reset(); }

    FdGuard(const FdGuard &) = delete;
    FdGuard &operator=(const FdGuard &) = delete;

    FdGuard(FdGuard &&other) noexcept : fd_(std::exchange(other.fd_, -1)) {}
    FdGuard &operator=(FdGuard &&other) noexcept {
        if (this != &other) {
            reset(std::exchange(other.fd_, -1));
        }
        return *this;
    }

    int get() const noexcept { return fd_; }
    explicit operator bool() const noexcept { return fd_ >= 0; }

    void reset(int new_fd = -1) noexcept {
        if (fd_ >= 0) {
            ::close(fd_);
        }
        fd_ = new_fd;
    }

  private:
    int fd_;
};

} // namespace linux_io
