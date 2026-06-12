# AlternatingExecutor

[![License](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-green.svg)](https://github.com/yourusername/AlternatingExecutor)

一个轻量级、高性能的 **C++17 多线程交替执行框架**，支持任意时长的交替调度，开箱即用。

---

## 🌟 特性

- **零依赖**：纯标准 C++17 实现，无需第三方库
- **跨平台**：支持 Windows、Linux、macOS
- **模板设计**：编译期类型安全，零运行时开销
- **RAII 模式**：自动管理线程生命周期
- **灵活配置**：支持自定义延迟启动、执行时长、启动顺序

---

## 🚀 快速开始

### 安装

只需将 `include/AlternatingExecutor.h` 头文件复制到你的项目中即可！

```cpp
#include "AlternatingExecutor.h"
```

### 基础用法

```cpp
#include "AlternatingExecutor.h"
#include <iostream>
#include <chrono>

int main() {
    using namespace std::chrono_literals;

    // 创建交替执行器：A执行3秒 → B延迟3秒加入 → 交替执行各3秒
    AlternatingExecutor<std::chrono::milliseconds> executor(
        []{ std::cout << "[A] Working..." << std::endl; },  // A的任务
        []{ std::cout << "[B] Working..." << std::endl; },  // B的任务
        3000ms,   // A每次执行3秒
        3000ms,   // B每次执行3秒
        3000ms    // B延迟3秒后加入
    );

    executor.Start();
    // ... 主线程做其他事 ...
    std::this_thread::sleep_for(30s);  // 运行30秒
    executor.Stop();

    return 0;
}
```

### 输出示例

```
===== 场景1: A先3秒 → B延迟3秒加入 → 各3秒交替 =====

[16:34:34.733] [A] 执行第 1 轮 -- 工作3秒
[16:34:37.738] [A] 执行第 2 轮 -- 工作3秒
[16:34:40.747] [B] 执行第 1 轮 -- 工作3秒
[16:34:43.738] [A] 执行第 3 轮 -- 工作3秒
[16:34:46.769] [B] 执行第 2 轮 -- 工作3秒

[结果] A执行了 3 轮, B执行了 2 轮
```

---

## 📖 API 文档

### 构造函数

```cpp
template <typename DurationT = std::chrono::milliseconds>
AlternatingExecutor(
    Action actionA,           // A线程的执行动作
    Action actionB,           // B线程的执行动作
    DurationT durA,           // A的执行时长
    DurationT durB,           // B的执行时长
    DurationT delayB = 0,     // B的延迟启动时间（默认立即启动）
    bool aStartsFirst = true  // A是否先执行（默认true）
);
```

### 成员函数

| 函数 | 说明 |
|------|------|
| `Start()` | 启动两个工作线程 |
| `Stop()` | 停止线程并等待退出 |
| `IsRunning()` | 检查是否正在运行 |

---

## 💡 使用场景

### 场景1：延迟加入交替

A先执行，B延迟一段时间后加入，之后交替执行：

```cpp
AlternatingExecutor<std::chrono::milliseconds> executor(
    []{ std::cout << "[A] 执行第 X 轮 -- 工作3秒" << std::endl; },
    []{ std::cout << "[B] 执行第 X 轮 -- 工作3秒" << std::endl; },
    3000ms,  // A执行3秒
    3000ms,  // B执行3秒
    3000ms   // B延迟3秒加入
);
```

### 场景2：直接交替执行

A和B无延迟交替执行，各执行1秒：

```cpp
AlternatingExecutor<std::chrono::milliseconds> executor(
    []{ std::cout << "[A] 执行" << std::endl; },
    []{ std::cout << "[B] 执行" << std::endl; },
    1000ms,  // A执行1秒
    1000ms   // B执行1秒
);
```

### 场景3：使用秒精度

使用 `std::chrono::seconds` 作为模板参数：

```cpp
AlternatingExecutor<std::chrono::seconds> executor(
    []{ std::cout << "A 处理中..." << std::endl; },
    []{ std::cout << "B 处理中..." << std::endl; },
    std::chrono::seconds(2),
    std::chrono::seconds(2)
);
```

---

## 📁 项目结构

```
AlternatingExecutor/
├── include/
│   └── AlternatingExecutor.h    # 核心头文件（仅这一个！）
├── examples/
│   └── main.cpp                 # 使用示例
├── LICENSE                      # MIT许可证
└── README.md                    # 项目文档
```

---

## 🔧 编译

### Windows (MSVC)

```powershell
cl /EHsc /std:c++17 /I include examples/main.cpp /Fe:executor.exe
```

### Linux/macOS (GCC/Clang)

```bash
g++ -std=c++17 -I include examples/main.cpp -o executor -lpthread
```

---

## 📝 许可证

MIT License - 详见 [LICENSE](LICENSE)

---

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

---

## 📧 联系方式

如有问题或建议，欢迎提交 Issue。
