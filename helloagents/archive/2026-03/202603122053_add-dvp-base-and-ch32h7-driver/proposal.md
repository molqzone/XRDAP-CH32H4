# 变更提案: add-dvp-base-and-ch32h7-driver

## 元信息
```yaml
类型: 新增
方案类型: implementation
优先级: P1
状态: 已完成
创建: 2026-03-12
```

---

## 1. 需求

### 背景
当前仓库已经集成 `libxr`，并且底层 `Peripheral` 提供了 CH32H417 的 DVP SPL，
但 `libxr` 驱动层还没有统一的 DVP 抽象，也没有可直接复用的 CH32 实现。

### 目标
- 在 `libxr/src/driver/` 增加轻量的 DVP 外设父类接口。
- 在 `libxr/driver/ch/` 增加当前项目可用的 CH32H417 DVP 实现。
- 保持与现有 `I2C/SPI/PWM/Flash` 驱动风格一致，并通过工程构建验证。

### 约束条件
```yaml
时间约束: 以现有仓库可落地的最小接口为主
性能约束: 不引入额外拷贝或上层视频管线
兼容性约束: 保持现有 CH32 驱动目录结构和命名习惯
业务约束: 当前实现只覆盖 DVP 外设控制层，不实现摄像头协议栈
```

### 验收标准
- [x] `libxr/src/driver/dvp.hpp` 提供可复用的 DVP 抽象接口
- [x] `libxr/driver/ch/ch32_dvp.hpp/.cpp` 提供 CH32H417 实现
- [x] `cmake --build build -j4` 构建通过

---

## 2. 方案

### 技术方案
采用“抽象接口 + 平台封装”的现有驱动模式：
- `DVP` 父类只负责声明配置结构和 `Start/Stop` 等上层稳定接口；
- `CH32DVP` 在 CH32 驱动目录中直接封装 WCH SPL 的 `DVP_*` API，并通过 `LowLevel()` 显式暴露底层 flag/interrupt 查询能力；
- 对非 `__CH32H417_H` 平台返回 `ErrorCode::NOT_SUPPORT`，避免破坏其他 CH32 配置的编译边界。

### 影响范围
```yaml
涉及模块:
  - libxr/src/driver: 新增 DVP 抽象接口
  - libxr/driver/ch: 新增 CH32 DVP 实现
  - helloagents/modules: 新增 DVP 驱动模块文档
预计变更文件: 9
```

### 风险评估
| 风险 | 等级 | 应对 |
|------|------|------|
| `DVP` 类型名与 WCH `DVP` 寄存器宏冲突 | 中 | 在抽象头中解除宏名冲突 |
| 新增 `.cpp` 文件无法被 CMake `GLOB` 自动收集 | 低 | 重新执行 `cmake -S . -B build` 后构建验证 |
| 抽象层设计过重，偏离现有仓库风格 | 低 | 只封装当前 SPL 已具备的控制与状态能力 |

---

## 3. 技术设计（可选）

### 架构设计
```mermaid
flowchart LR
    App[上层业务/应用] --> DVPBase[LibXR::DVP]
    DVPBase --> CH32Impl[LibXR::CH32DVP]
    CH32Impl --> SPL[WCH DVP SPL]
```

### API设计
- `LibXR::DVP::Configuration`
  - 描述分辨率、DMA 缓冲区、窗口裁剪、极性、抓帧模式等配置
- `LibXR::DVP`
  - 仅提供 `SetConfig/Start/Stop` 这类上层稳定接口
- `LibXR::CH32DVP`
  - 将抽象接口映射到 `DVP_Init`、`DVP_Cmd` 等 CH32H417 SPL 函数，并通过 `LowLevel()` 额外暴露平台专用状态接口

---

## 4. 核心场景

### 场景: 配置 DVP 采集参数
**模块**: dvp-driver
**条件**: 上层已经准备好图像缓冲区并知道行列尺寸
**行为**: 通过 `DVP::Configuration` 设置 DMA 缓冲区、采样宽度和极性
**结果**: CH32 DVP 外设寄存器按统一抽象完成初始化

### 场景: 控制 DVP 采集流程
**模块**: dvp-driver
**条件**: DVP 已完成配置
**行为**: 调用 `Start/Stop`
**结果**: 上层可以像使用其他抽象外设一样控制 CH32H417 的 DVP 外设

### 场景: 查询 DVP 状态
**模块**: dvp-driver
**条件**: 需要进行 CH32 平台调试或处理中断
**行为**: 调用 `CH32DVP::LowLevel()` 的平台扩展方法查询 flag、FIFO 和接收数据
**结果**: 平台层仍能访问底层状态，但这些细节不污染通用父类

---

## 5. 技术决策

### add-dvp-base-and-ch32h7-driver#D001: 保持 DVP 抽象层为轻量控制接口
**日期**: 2026-03-12
**状态**: ✅采纳
**背景**: 当前需求是补齐外设父类和 CH32H7 实现，不需要一次性引入完整摄像头数据管线
**选项分析**:
| 选项 | 优点 | 缺点 |
|------|------|------|
| A: 轻量控制接口 | 与现有驱动模式一致，改动小，易于构建验证 | 不包含更高层的视频流抽象 |
| B: 完整视频采集框架 | 一次性能力更完整 | 超出当前需求，设计成本高 |
**决策**: 选择方案A
**理由**: 当前仓库缺的是统一的 DVP 控制入口，而不是完整图像处理框架
**影响**: 影响 `libxr/src/driver` 和 `libxr/driver/ch` 的 DVP 相关扩展方式
