# 任务清单: add-dvp-base-and-ch32h7-driver

> **@status:** completed | 2026-03-12 21:04

目录: `helloagents/plan/202603122053_add-dvp-base-and-ch32h7-driver/`

---

## 任务状态符号说明

| 符号 | 状态 | 说明 |
|------|------|------|
| `[ ]` | pending | 待执行 |
| `[√]` | completed | 已完成 |
| `[X]` | failed | 执行失败 |
| `[-]` | skipped | 已跳过 |
| `[?]` | uncertain | 待确认 |

---

## 执行状态
```yaml
总任务: 4
已完成: 4
完成率: 100%
```

---

## 任务列表

### 1. 抽象层设计

- [√] 1.1 在 `libxr/src/driver/dvp.hpp` 中定义轻量的 DVP 父类和配置结构
  - 验证: 新接口能被 `CH32DVP` 继承并进入构建

- [√] 1.2 处理与 WCH `DVP` 寄存器宏的命名冲突
  - 依赖: 1.1
  - 验证: `ch32_dvp.cpp` 能通过编译

### 2. 平台实现

- [√] 2.1 在 `libxr/driver/ch/ch32_dvp.hpp/.cpp` 中实现 CH32H417 DVP 封装
  - 验证: 能调用 SPL 的配置、DMA、中断和状态查询接口

### 3. 验证与文档

- [√] 3.1 更新知识库和模块文档，记录 DVP 驱动新增能力
  - 验证: `helloagents/` 文档与代码一致

- [√] 3.2 重新执行构建验证
  - 验证: `cmake --build build -j4` 成功

---

## 执行备注

> 执行过程中的重要记录

| 任务 | 状态 | 备注 |
|------|------|------|
| 1.1 | [√] | 最终将父类收敛为 `SetConfig/Start/Stop`，更贴近 ADC 风格 |
| 1.2 | [√] | 通过在抽象头内取消 `DVP` 宏解决命名冲突 |
| 2.1 | [√] | CH32 实现直接复用 `ch32h417_dvp.*` SPL，并将平台专有状态接口收敛到 `LowLevel()` 入口 |
| 3.1 | [√] | 需要新增 DVP 驱动模块文档而不是复用原有 build-system 文档 |
| 3.2 | [√] | 双核目标构建通过，仍保留既有 RWX/RAM 警告 |
