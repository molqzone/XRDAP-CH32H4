# Peripherals

该目录由 `EVT/EXAM/SRC/Peripheral` 整理而来，用于对齐 `CH32V307_LibXR_Template` 的外设库组织方式。

## 目录结构

- `Peripherals/inc`: 外设驱动头文件
- `Peripherals/src`: 外设驱动源码

## 来源映射

- `Peripherals/inc/*` <- `EVT/EXAM/SRC/Peripheral/inc/*`
- `Peripherals/src/*` <- `EVT/EXAM/SRC/Peripheral/src/*`

当前为“抽取同步”模式：保留原始 `EVT` 目录不变，便于继续使用官方示例工程。
