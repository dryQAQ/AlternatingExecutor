#include "../include/AlternatingExecutor.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>

using namespace alt_exec;

std::string getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                   now.time_since_epoch()) % 1000;
    std::ostringstream oss;
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &t);
#else
    localtime_r(&t, &tm_buf);
#endif
    oss << std::put_time(&tm_buf, "%H:%M:%S")
        << "." << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

void demoScenario1() {
    std::cout << "\n===== 场景1: A先3秒 → B延迟3秒加入 → 各3秒交替 =====\n" << std::endl;
    int countA = 0, countB = 0;
    AlternatingExecutor<std::chrono::milliseconds> executor(
        [&] {
            ++countA;
            std::cout << "[" << getTimestamp() << "] [A] 执行第 " << countA << " 轮 -- 工作3秒" << std::endl;
        },
        [&] {
            ++countB;
            std::cout << "[" << getTimestamp() << "] [B] 执行第 " << countB << " 轮 -- 工作3秒" << std::endl;
        },
        3000ms, 3000ms, 3000ms
    );
    executor.Start();
    std::this_thread::sleep_for(18s);
    executor.Stop();
    std::cout << "\n[结果] A执行了 " << countA << " 轮, B执行了 " << countB << " 轮" << std::endl;
}

void demoScenario2() {
    std::cout << "\n===== 场景2: A和B直接交替，各执行1秒 =====\n" << std::endl;
    int countA = 0, countB = 0;
    AlternatingExecutor<std::chrono::milliseconds> executor(
        [&] { ++countA; std::cout << "[" << getTimestamp() << "] [A] 执行" << std::endl; },
        [&] { ++countB; std::cout << "[" << getTimestamp() << "] [B] 执行" << std::endl; },
        1000ms, 1000ms
    );
    executor.Start();
    std::this_thread::sleep_for(7s);
    executor.Stop();
    std::cout << "\n[结果] A执行了 " << countA << " 轮, B执行了 " << countB << " 轮" << std::endl;
}

void demoScenario3() {
    std::cout << "\n===== 场景3: 使用 seconds 精度 =====\n" << std::endl;
    AlternatingExecutor<std::chrono::seconds> executor(
        [] { std::cout << "[" << getTimestamp() << "] A 处理中..." << std::endl; },
        [] { std::cout << "[" << getTimestamp() << "] B 处理中..." << std::endl; },
        std::chrono::seconds(2), std::chrono::seconds(2)
    );
    executor.Start();
    std::this_thread::sleep_for(std::chrono::seconds(10));
    executor.Stop();
}

int main() {
    demoScenario1();
    demoScenario2();
    demoScenario3();
    std::cout << "\n===== 所有场景演示完毕 =====\n" << std::endl;
    return 0;
}
