#pragma once
// Exposes glibc-specific diagnostics (gnu_get_libc_version and backtrace).

#include <cstddef>
#include <string>
#include <vector>

namespace diag {

std::string glibc_runtime_info();
std::vector<std::string> capture_backtrace(std::size_t max_frames = 8);

} // namespace diag
