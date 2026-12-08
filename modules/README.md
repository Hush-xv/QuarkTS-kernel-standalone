# QuarkTS standalone modules

从 QuarkTS 内核（`QuarkTS/src/os`，7.3.2 kernel 分支）抽离的单模块包。
每个文件夹自包含：模块 `.c/.h` + 依赖闭包（`qtypes.h`、`qconfig.h` 及伴随模块）+ `example.c` 可运行检查 + `BUILD.txt` 编译命令。

## 一键验证

```bash
bash run_examples.sh            # 需要本机有 gcc（默认）；交叉编译器：bash run_examples.sh arm-none-eabi-gcc
```

单模块验证（任一文件夹内）：

```bash
gcc -std=c99 -I. <BUILD.txt 里列出的 .c> example.c -o example && ./example
```

## 依赖分类表

可移植性评级含义：★★★★★ 无约束即用 / ★★★★☆ 有明确使用注意点 / ★★★☆☆ 需要 BSP 桩或遵循关键约束 / ★★☆☆☆ 仅编译级或强耦合运行环境。
每个模块的详细中文说明、API 速览、bug 审查、移植注意点见各文件夹内的 `模块说明.md`。

| 文件夹 | 编译需要的 .c | 链接依赖原因 | 可移植性 | example 覆盖 |
| --- | --- | --- | --- | --- |
| `qlists` | qlists.c | — | ★★★★★ | 增删/长度/成员检查 |
| `qclock` | qclock.c | — | ★★★★★ | SysTick 计数 + 时间换算 |
| `qbsbuffers` | qbsbuffers.c | — | ★★★★★ | 环形写入读出 + 满保护 |
| `qcritical` | qcritical.c | — | ★★★☆☆ | 中断开关桩 + 临界区进出 |
| `qcoroutine` | qcoroutine.c + qstimers.c + qclock.c | `qCR_Delay` 宏展开出 `qSTimer_*` | ★★★★☆ | 挂起/恢复两步协程 |
| `qstimers` | qstimers.c + qclock.c | 调 `qClock_*` | ★★★★☆ | 软件定时到期 |
| `qedgecheck` | qedgecheck.c + qclock.c | 调 `qClock_*` | ★★★☆☆ | 模拟寄存器边沿检测+消抖 |
| `qqueues` | qqueues.c + qcritical.c | 调 `qCritical_Enter/Exit` | ★★★★☆ | FIFO 收发计数 |
| `qmemmang` | qmemmang.c | — | ★★★☆☆ | 池初始化/分配/释放/余量 |
| `qioutils` | qioutils.c | — | ★★★★☆ | 字符串/字节序/交换 |
| `qtrace` | qtrace.c + qioutils.c + qclock.c | 调 `qIOUtil_*`；读函数指针变量 `qClock_GetTick` | ★★★★☆ | 输出重定向 + 消息/数值打印 |
| `qresponse` | qresponse.c + qstimers.c + qclock.c + qioutils.c | 调 `qSTimer_*`、`qIOUtil_*` | ★★★☆☆ | 三步轮询匹配 "OK" |
| `qatcli` | qatcli.c + qioutils.c | 调 8 个 `qIOUtil_*` | ★★★☆☆ | 注册命令并 Exec |
| `qfsm` | qfsm.c + qqueues.c + qcritical.c + qstimers.c + qclock.c | 调 `qQueue_*` + `qSTimer_*` | ★★☆☆☆ | 仅编译链接检查（运行需内核任务驱动）|

不可单模块抽离：`qkernel.c`、`qtasks.c`（相互引用并牵出全部模块）。需要调度器用上一级目录的完整内核包（`QuarkTS-kernel/`）。

## 源码审查发现（截至 7.3.2 kernel 分支，逐模块细节见各 模块说明.md）

上游代码问题（使用规避，未改源码）：

1. **qioutils `qIOUtil_StrlCat` 截断分支缓冲区越界写**（高危）——超长拼接时
   `memcpy(&dst[dstlen], src, maxlen-1)` 超出 dst 容量。规避：调用前确保总长 < maxlen。
2. **qioutils `qIOUtil_StrlCpy(dst, NULL, n)` 解引用空指针**——入口缺 NULL 检查。
3. **qcritical 不支持嵌套临界区**——`Enter` 无条件覆盖 saved-flags 槽，嵌套配对后中断状态错。
4. **qmemmang 默认池陷阱**——对 `defaultMemPool` 调 `Pool_Setup` 后，首次分配会被
   `HeapInit` 重置回内置 512B 区域，自定义区域静默失效。
5. **qlists `qList_Move` 中段插入断 prev 链**（疑似上游 bug）——后继节点 `prev` 未回改。
6. qstimers `Remaining` 过期后无符号下溢；qbsbuffers `Setup` 容量静默向上取 2 的幂；
   qresponse 轮询返回值歧义——均为语义约束，见对应说明文档。

## qconfig.h 开关约束

`example.c` 能跑通要求以下保持默认值 1：

- `Q_MEMORY_MANAGER`（qmemmang）
- `Q_EDGE_CHECK_IOGROUPS`（qedgecheck）
- `Q_TRACE_VARIABLES`（qtrace）
- `Q_BYTE_SIZED_BUFFERS`（qbsbuffers）

## 重新抽取（内核更新后）

```bash
bash extract_module.sh <模块名> [内核目录] [输出根目录]
# 注意：脚本算不出头文件宏展开的链接依赖（如 qCR_Delay -> qSTimer_*），
# qcoroutine 请以本目录的手工版本为准。
```
