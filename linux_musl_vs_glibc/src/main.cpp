#include <atomic>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

#include "sys/platform_info.hpp"
#include "worker/thread_pool.hpp"

namespace fs = std::filesystem;

namespace {

    std::uint64_t compute_range_hash(std::uint64_t start, std::uint64_t count) noexcept {
        std::uint64_t acc = 14695981039346656037ULL; // FNV-1a offset basis
        for (std::uint64_t i = 0; i < count; ++i) {
            acc ^= (start + i);
            acc *= 1099511628211ULL;
        }
        return acc;
    }

    bool verify_filesystem_roundtrip(const std::string& marker) {
        const fs::path tmp_file = fs::temp_directory_path() / "linux_musl_vs_glibc_demo_check.txt";

        {
            std::ofstream out(tmp_file, std::ios::trunc);
            if (!out) {
                return false;
            }
            out << marker << '\n';
        }

        std::string read_back;
        {
            std::ifstream in(tmp_file);
            if (!in || !std::getline(in, read_back)) {
                return false;
            }
        }

        std::error_code ec;
        fs::remove(tmp_file, ec);
        return read_back == marker;
    }

} // namespace

int main() {
    const auto info = sys::query_host_info();
    std::cout << "[linux_musl_vs_glibc_demo] OS=" << info.sysname
              << " Arch=" << info.machine
              << " Kernel=" << info.release
              << " Libc=" << info.libc_type
              << " PID=" << info.pid << '\n';

    const auto frames = sys::capture_stack_frames(4);
    std::cout << "[linux_musl_vs_glibc] StackInfo=" << frames.front() << '\n';
    const std::uint64_t t0 = sys::monotonic_now_us();

    constexpr std::size_t NUM_THREADS = 4;
    constexpr std::size_t NUM_JOBS = 16;
    constexpr std::uint64_t ITEMS_PER_JOB = 10'000;

    std::vector<std::uint64_t> job_results(NUM_JOBS, 0);
    {
        worker::ThreadPool pool(NUM_THREADS);
        for (std::size_t j = 0; j < NUM_JOBS; ++j) {
            pool.enqueue([&job_results, j]() {
                job_results[j] = compute_range_hash(j * ITEMS_PER_JOB, ITEMS_PER_JOB);
            });
        }
        pool.wait_idle();

        if (pool.completed_tasks() != NUM_JOBS) {
            std::cerr << "ERROR: Expected " << NUM_JOBS << " completed tasks, got "
                      << pool.completed_tasks() << '\n';
            return 1;
        }
    }

    const std::uint64_t total_checksum =
        std::accumulate(job_results.begin(), job_results.end(), std::uint64_t{0});

    const bool fs_ok = verify_filesystem_roundtrip("musl-verify-" + std::to_string(total_checksum));
    if (!fs_ok) {
        std::cerr << "ERROR: std::filesystem roundtrip check failed\n";
        return 1;
    }

    const std::uint64_t elapsed_us = sys::monotonic_now_us() - t0;
    std::cout << "[linux_musl_vs_glibc_demo] Checksum=0x" << std::hex << total_checksum << std::dec
              << " Elapsed=" << elapsed_us << "us [OK]\n";

    return 0;
}
