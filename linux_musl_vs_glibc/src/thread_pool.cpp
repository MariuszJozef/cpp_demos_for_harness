#include "worker/thread_pool.hpp"

namespace worker {

    ThreadPool::ThreadPool(std::size_t thread_count) {
        workers_.reserve(thread_count);
        for (std::size_t i = 0; i < thread_count; ++i) {
            workers_.emplace_back([this](std::stop_token stoken) {
                worker_loop(stoken);
            });
        }
    }

    ThreadPool::~ThreadPool() {
        wait_idle();
        for (auto& w : workers_) {
            w.request_stop();
        }
        cv_task_.notify_all();
    }

    void ThreadPool::enqueue(std::function<void()> task) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            tasks_.push(std::move(task));
        }
        cv_task_.notify_one();
    }

    void ThreadPool::wait_idle() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_idle_.wait(lock, [this]() {
            return tasks_.empty() && (active_tasks_ == 0);
        });
    }

    std::size_t ThreadPool::completed_tasks() const noexcept {
        return completed_.load(std::memory_order_acquire);
    }

    void ThreadPool::worker_loop(std::stop_token stoken) {
        while (!stoken.stop_requested()) {
            std::function<void()> task;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                cv_task_.wait(lock, [&]() {
                    return stoken.stop_requested() || !tasks_.empty();
                });

                if (stoken.stop_requested() && tasks_.empty()) {
                    return;
                }

                task = std::move(tasks_.front());
                tasks_.pop();
                ++active_tasks_;
            }

            task();
            completed_.fetch_add(1, std::memory_order_release);

            {
                std::lock_guard<std::mutex> lock(mutex_);
                --active_tasks_;
                if (tasks_.empty() && active_tasks_ == 0) {
                    cv_idle_.notify_all();
                }
            }
        }
    }

} // namespace worker
