#ifndef HTTP_THREAD_POOL_HPP
#define HTTP_THREAD_POOL_HPP

#pragma once
#include <pthread.h>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <vector>
#include <memory>

class ThreadPool
{
public:
    using Task = std::function<void()>;

    enum class WaitStrategy
    {
        BLOCK,      // 阻塞等待直到有可用线程
        REJECT,     // 拒绝新任务
        CALLER_RUNS // 调用者线程执行
    };

    explicit ThreadPool(size_t max_threads,
                        size_t max_queue_size = 1000,
                        WaitStrategy strategy = WaitStrategy::BLOCK)
        : max_threads_(max_threads), max_queue_size_(max_queue_size), wait_strategy_(strategy), stop_(false)
    {

        threads_.reserve(max_threads_);
        for (size_t i = 0; i < max_threads_; ++i)
        {
            pthread_t thread;
            pthread_create(&thread, nullptr, worker_thread, this);
            threads_.push_back(thread);
        }
    }

    ~ThreadPool()
    {
        shutdown();
    }

    bool submit(Task task)
    {
        std::unique_lock<std::mutex> lock(mutex_);

        // 根据等待策略处理队列满的情况
        if (tasks_.size() >= max_queue_size_)
        {
            switch (wait_strategy_)
            {
            case WaitStrategy::BLOCK:
                queue_not_full_.wait(lock, [this]
                                     { return tasks_.size() < max_queue_size_ || stop_; });
                break;
            case WaitStrategy::REJECT:
                return false;
            case WaitStrategy::CALLER_RUNS:
                lock.unlock();
                task(); // 在调用者线程执行
                return true;
            }
        }

        if (stop_)
            return false;

        tasks_.push(std::move(task));
        queue_not_empty_.notify_one();
        return true;
    }

    void shutdown()
    {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }

        queue_not_empty_.notify_all();
        queue_not_full_.notify_all();

        for (pthread_t thread : threads_)
        {
            pthread_join(thread, nullptr);
        }
        threads_.clear();
    }

    size_t active_threads() const
    {
        return active_count_.load();
    }

private:
    static void *worker_thread(void *arg)
    {
        auto *pool = static_cast<ThreadPool *>(arg);
        pool->run();
        return nullptr;
    }

    void run()
    {
        while (true)
        {
            Task task;
            {
                std::unique_lock<std::mutex> lock(mutex_);
                queue_not_empty_.wait(lock, [this]
                                      { return !tasks_.empty() || stop_; });

                if (stop_ && tasks_.empty())
                {
                    return;
                }

                task = std::move(tasks_.front());
                tasks_.pop();
                queue_not_full_.notify_one();
            }

            active_count_++;
            task();
            active_count_--;
        }
    }

    size_t max_threads_;
    size_t max_queue_size_;
    WaitStrategy wait_strategy_;
    std::vector<pthread_t> threads_;
    std::queue<Task> tasks_;
    std::mutex mutex_;
    std::condition_variable queue_not_empty_;
    std::condition_variable queue_not_full_;
    std::atomic<bool> stop_;
    std::atomic<size_t> active_count_{0};
};

#endif // HTTP_THREAD_POOL_HPP