# QuarkTS-kernel-standalone

从 [QuarkTS](https://github.com/kmilo17pet/QuarkTS) 内核（7.3.2 kernel 分支）抽离出来的**可独立使用**的内核源码与单模块包。
上游内核以 git submodule 形式分发，本仓库把它摊平成可直接拷贝、可直接编译的形态，并附带逐模块的中文说明、依赖分析、bug 审查与可移植性评估。

> 许可：MIT，与上游一致，见 `LICENSE`。

## 仓库结构

```
.
├── *.c, include/        完整内核包：16 个内核源文件 + 20 个头文件 + qconfig.h
├── Makefile             make → libquarkts.a + smoke_test
├── main.c               内核冒烟测试（qOS_Setup → 周期任务跑 10 次 → Scheduler_Release）
└── modules/             14 个可独立使用的单模块包，见下
```

## 两种用法

### 1. 完整内核（需要调度器时）

```bash
make && ./smoke_test          # 预期输出 smoke ok: task executed 10 times
```

集成到自己的工程：拷贝 `*.c` + `include/`，加 `-Iinclude`，应用侧 `#include "QuarkTS.h"`。
按目标芯片 RAM/Flash 调整 `include/qconfig.h`。

### 2. 单模块（只要某个功能时）

每个模块文件夹自包含：源码 + 依赖闭包 + `example.c` 可运行示例 + `BUILD.txt` 编译命令 + `模块说明.md` 中文文档。

```bash
cd modules && bash run_examples.sh      # 一键编译运行全部示例（需 gcc）
```

| 模块 | 功能 | 可移植性 |
| --- | --- | --- |
| `qlists` | 侵入式双向链表 | ★★★★★ |
| `qclock` | 系统时钟/时间换算 | ★★★★★ |
| `qbsbuffers` | 字节环形缓冲 | ★★★★★ |
| `qcoroutine` | 协程（protothread 风格） | ★★★★☆ |
| `qstimers` | 软件定时器 | ★★★★☆ |
| `qqueues` | 消息队列 | ★★★★☆ |
| `qioutils` | 字符串/数值转换工具集 | ★★★★☆ |
| `qtrace` | 调试输出 | ★★★★☆ |
| `qcritical` | 临界区/中断开关 | ★★★☆☆ |
| `qedgecheck` | IO 边沿检测/消抖 | ★★★☆☆ |
| `qmemmang` | 内存池/堆管理 | ★★★☆☆ |
| `qresponse` | 响应匹配/超时处理 | ★★★☆☆ |
| `qatcli` | AT 命令行接口 | ★★★☆☆ |
| `qfsm` | 有限状态机（仅编译级，运行需完整内核） | ★★☆☆☆ |

依赖明细、审查发现的上游 bug 清单与规避方法见 [modules/README.md](modules/README.md)。

## 说明

- 本仓库**不修改上游源码**。审查中发现的 bug（如 `qIOUtil_StrlCat` 越界写）以文档形式记录规避方法，不在此处打补丁，以保持与上游 diff 一致。
- `modules/extract_module.sh` 可在上游内核更新后重新抽取任意模块。
- 上游 bug 可向上游仓库反馈。
