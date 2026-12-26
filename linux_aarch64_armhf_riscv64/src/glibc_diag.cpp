#include "diag/glibc_diag.hpp"

#include <cstdlib>
#include <execinfo.h>
#include <gnu/libc-version.h>
#include <sys/utsname.h>
#include <vector>

namespace diag {

std::string glibc_runtime_info() {
    struct utsname uts{};
    ::uname(&uts);

    std::string info = "Arch=";
    info += uts.machine;
    info += " Kernel=";
    info += uts.release;
    info += " glibc=";
    info += ::gnu_get_libc_version();
    info += " (";
    info += ::gnu_get_libc_release();
    info += ")";
    return info;
}

std::vector<std::string> capture_backtrace(std::size_t max_frames) {
    std::vector<void *> buffer(max_frames, nullptr);
    const int count = ::backtrace(buffer.data(), static_cast<int>(buffer.size()));

    std::vector<std::string> frames;
    if (count <= 0) {
        return frames;
    }

    char **symbols = ::backtrace_symbols(buffer.data(), count);
    if (!symbols) {
        return frames;
    }

    frames.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        frames.emplace_back(symbols[i]);
    }
    std::free(symbols);
    return frames;
}

} // namespace diag
