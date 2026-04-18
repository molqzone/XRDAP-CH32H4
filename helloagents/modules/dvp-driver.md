# dvp-driver

## 职责

为 `libxr` 增加统一的 DVP 外设抽象，并提供当前项目可直接使用的 CH32H417 平台实现。

## 接口定义

### 公共API
| 函数/方法 | 参数 | 返回值 | 说明 |
|----------|------|--------|------|
| `LibXR::DVP::SetConfig` | `const Configuration&` | `ErrorCode` | 设置 DVP 采集参数、DMA 缓冲区和窗口裁剪 |
| `LibXR::DVP::Start` / `Stop` | 无 | `ErrorCode` | 启停 DVP 采集流程 |
| `LibXR::CH32DVP` | 无 | 类实例 | CH32H417 的 DVP 实现类 |
| `LibXR::CH32DVP::LowLevel()` | 无 | `LowLevelAccess&` | 获取 CH32 DVP 的显式低层访问入口 |

### 平台扩展API
| 函数/方法 | 参数 | 返回值 | 说明 |
|----------|------|--------|------|
| `LibXR::CH32DVP::LowLevel().EnableDMA` | `bool enable` | `ErrorCode` | 控制 CH32 DVP DMA 请求 |
| `LibXR::CH32DVP::LowLevel().ConfigureInterrupts` | `uint32_t interrupt_mask`, `bool enable` | `ErrorCode` | 配置 CH32 DVP 中断 |
| `LibXR::CH32DVP::LowLevel().GetFlag` / `GetInterruptStatus` | `uint32_t mask` | `bool` | 读取 CH32 DVP 标志位和中断状态 |
| `LibXR::CH32DVP::LowLevel().ReadData` | 无 | `uint32_t` | 读取 CH32 DVP 接收数据寄存器 |

### 数据结构
| 字段 | 类型 | 说明 |
|------|------|------|
| `DVP::Configuration::row_count` | `uint16_t` | 图像行数 |
| `DVP::Configuration::column_count` | `uint16_t` | 图像列数 |
| `DVP::Configuration::dma_buffer0/1` | `RawData` | DVP DMA 目标缓冲区 |
| `DVP::Configuration::window` | `DVP::Window` | 裁剪窗口参数 |
| `DVP::Configuration::data_width` | `DVP::DataWidth` | DVP 数据位宽 |
| `DVP::Configuration::capture_mode` | `DVP::CaptureMode` | 连续/快照采集模式 |
| `DVP::Configuration::dma_enabled` | `bool` | 是否在启动时启用 DMA |

## 行为规范

### 配置 DVP
**条件**: 上层已确定图像尺寸和 DMA 缓冲区  
**行为**: 调用 `SetConfig`，由 `CH32DVP` 映射到 `DVP_InitTypeDef` 并写入外设寄存器  
**结果**: CH32H417 的 DVP 外设完成统一配置

### 控制采集状态
**条件**: DVP 已配置完成  
**行为**: 上层通过 `Start/Stop` 控制采集；如需更底层调试，再通过 `CH32DVP::LowLevel()` 进入平台扩展接口  
**结果**: 普通业务代码只需要关心“配置 + 启停”，不必直接处理底层 flag

### 查询运行状态
**条件**: 需要排查 CH32 DVP 低层状态或处理中断  
**行为**: 通过 `CH32DVP::LowLevel().GetFlag`、`GetInterruptStatus`、`GetRxFIFOCount`、`GetReceiveRowCount` 和 `ReadData` 读取状态  
**结果**: 平台层仍可访问底层细节，但这些能力不进入通用父类

## 依赖关系

```yaml
依赖: libxr/src/driver/dvp.hpp, libxr/driver/ch/ch32_dvp.hpp/.cpp, Peripheral/src/ch32h417_dvp.c
被依赖: 后续所有基于 LibXR 的 DVP/摄像头接入代码
```
