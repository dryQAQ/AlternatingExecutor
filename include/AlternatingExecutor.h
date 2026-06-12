#pragma once

#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <functional>
#include <chrono>

namespace alt_exec {

template <typename DurationT = std::chrono::milliseconds>
class AlternatingExecutor
{
public:
    using Action = std::function<void()>;

    AlternatingExecutor(Action actionA, Action actionB,
                        DurationT durA, DurationT durB,
                        DurationT delayB = DurationT::zero(),
                        bool aStartsFirst = true)
        : m_actionA(std::move(actionA)), m_actionB(std::move(actionB)),
          m_durA(durA), m_durB(durB), m_delayB(delayB),
          m_aStartsFirst(aStartsFirst), m_isATurn(aStartsFirst),
          m_running(false), m_bJoined(false) {}

    ~AlternatingExecutor() { Stop(); }

    void Start() {
        if (m_running.exchange(true)) return;
        m_isATurn = m_aStartsFirst;
        m_bJoined = false;
        m_threadA = std::thread(&AlternatingExecutor::threadFuncA, this);
        m_threadB = std::thread(&AlternatingExecutor::threadFuncB, this);
    }

    void Stop() {
        if (!m_running.exchange(false)) return;
        { std::lock_guard<std::mutex> lock(m_mutex); }
        m_cv.notify_all();
        if (m_threadA.joinable()) m_threadA.join();
        if (m_threadB.joinable()) m_threadB.join();
    }

    bool IsRunning() const { return m_running.load(); }

private:
    void threadFuncA() {
        while (m_running.load(std::memory_order_relaxed)) {
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_cv.wait(lock, [this] {
                    return m_isATurn || !m_running.load(std::memory_order_relaxed);
                });
            }
            if (!m_running.load(std::memory_order_relaxed)) break;
            if (m_actionA) m_actionA();
            if (m_durA.count() > 0) std::this_thread::sleep_for(m_durA);
            { std::lock_guard<std::mutex> lock(m_mutex); m_isATurn = false; }
            m_cv.notify_one();
        }
        { std::lock_guard<std::mutex> lock(m_mutex); m_isATurn = false; }
        m_cv.notify_all();
    }

    void threadFuncB() {
        if (m_delayB.count() > 0) std::this_thread::sleep_for(m_delayB);
        m_bJoined.store(true, std::memory_order_relaxed);
        while (m_running.load(std::memory_order_relaxed)) {
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                m_cv.wait(lock, [this] {
                    return !m_isATurn || !m_running.load(std::memory_order_relaxed);
                });
            }
            if (!m_running.load(std::memory_order_relaxed)) break;
            if (m_actionB) m_actionB();
            if (m_durB.count() > 0) std::this_thread::sleep_for(m_durB);
            { std::lock_guard<std::mutex> lock(m_mutex); m_isATurn = true; }
            m_cv.notify_one();
        }
        { std::lock_guard<std::mutex> lock(m_mutex); m_isATurn = true; }
        m_cv.notify_all();
    }

private:
    Action m_actionA;
    Action m_actionB;
    DurationT m_durA;
    DurationT m_durB;
    DurationT m_delayB;
    bool m_aStartsFirst;

    std::mutex m_mutex;
    std::condition_variable m_cv;
    bool m_isATurn;
    std::atomic<bool> m_running;
    std::atomic<bool> m_bJoined;

    std::thread m_threadA;
    std::thread m_threadB;
};

} // namespace alt_exec
