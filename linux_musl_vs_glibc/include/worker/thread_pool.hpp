#pragma once
// A bounded, multi-threaded worker pool using std::jthread, std::mutex, and std::condition_variable—specifically testing musl's pthreads and C++ concurrency runtime.

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <functional>
#include <mutex>
#include <queue>
#include <stop_token>
#include <thread>
#include <vector>

namespace worker {

    class ThreadPool {
    public:
        explicit ThreadPool(std::size_t thread_count);
        ~ThreadPool();

        ThreadPool(const ThreadPool&) = delete;
        ThreadPool& operator=(const ThreadPool&) = delete;

        void enqueue(std::function<void()> task);
        void wait_idle();
        std::size_t completed_tasks() const noexcept;

    private:
        void worker_loop(std::stop_token stoken);

        std::vector<std::jthread> workers_;
        std::queue<std::function<void()>> tasks_;

        mutable std::mutex mutex_;
        std::condition_variable cv_task_;
        std::condition_variable cv_idle_;

        std::size_t active_tasks_{0};
        std::atomic<std::size_t> completed_{0};
    };

} // namespace worker
