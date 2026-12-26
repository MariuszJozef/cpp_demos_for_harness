#include "sys/platform_info.hpp"
#include <cstdlib>
#include <sys/utsname.h>
#include <time.h>
#include <unistd.h>

#if defined(__GLIBC__)
    #include <execinfo.h>
    #include <gnu/libc-version.h>
#endif

// Uses standard <sys/utsname.h>, <time.h>, and <unistd.h>—100% POSIX-compliant so it compiles cleanly under musl on x86_64, aarch64, armhf, and riscv64.

namespace sys {

    HostInfo query_host_info() {
        HostInfo info{};
        struct utsname uts {};

        if (::uname(&uts) == 0) {
            info.sysname = uts.sysname;
            info.machine = uts.machine;
            info.release = uts.release;
        } else {
            info.sysname = "unknown";
            info.machine = "unknown";
            info.release = "unknown";
        }

        // Standard glibc defines __GLIBC__; musl intentionally does not
#if defined(__GLIBC__)
        info.libc_type = std::string("glibc ") + ::gnu_get_libc_version() + " (" + ::gnu_get_libc_release() + ")";
#else
        info.libc_type = "musl (strict POSIX, no GNU extensions)";
#endif

        info.pid = static_cast<long>(::getpid());
        return info;
    }

    std::uint64_t monotonic_now_us() noexcept {
        struct timespec ts {};
        ::clock_gettime(CLOCK_MONOTONIC, &ts);
        return static_cast<std::uint64_t>(ts.tv_sec) * 1'000'000ULL +
               static_cast<std::uint64_t>(ts.tv_nsec) / 1'000ULL;
    }

    std::vector<std::string> capture_stack_frames(std::size_t max_frames) {
        std::vector<std::string> frames;
#if defined(__GLIBC__)
        std::vector<void*> buffer(max_frames, nullptr);
        const int count = ::backtrace(buffer.data(), static_cast<int>(buffer.size()));
        if (count > 0) {
            char** symbols = ::backtrace_symbols(buffer.data(), count);
            if (symbols) {
                frames.reserve(static_cast<std::size_t>(count));
                for (int i = 0; i < count; ++i) {
                    frames.emplace_back(symbols[i]);
                }
                std::free(symbols);
            }
        }
#else
        (void)max_frames;
        frames.emplace_back("[musl: <execinfo.h> backtrace unavailable by design]");
#endif
        return frames;
    }

} // namespace sys
