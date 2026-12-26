#pragma once
// Queries OS/architecture metadata via POSIX uname() and high-resolution monotonic timers.

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace sys {

    struct HostInfo {
        std::string sysname;
        std::string machine;
        std::string release;
        std::string libc_type;
        long pid;
    };

    HostInfo query_host_info();
    std::uint64_t monotonic_now_us() noexcept;
    std::vector<std::string> capture_stack_frames(std::size_t max_frames = 4);

} // namespace sys
