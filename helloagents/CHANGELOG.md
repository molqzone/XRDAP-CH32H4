# 变更日志

## [Unreleased]

### 调整
- **[DVP驱动]**: 将 `CH32DVP` 的 flag/interrupt/FIFO 等低层能力收敛到 `LowLevel()` 显式入口，进一步减少普通业务代码直接接触平台细节。
- **[USBFS连通性]**: 将 `User/V5F/app_main.cpp` 切换为最小 USBFS CDC 回环入口，直接在正式 V5F 应用内复用修复后的 USBFS 底层做连通性回归验证。
- **[USBFS生命周期]**: 将 CH32H417 的 USBFS device-mode 生命周期逻辑收口到 `libxr` 平台驱动，补齐 H417 `USBFSWakeup_IRQHandler` 恢复路径，并移除通用 USB 栈中的 V5F 专属 trace 钩子。
- **[USBFS生命周期]**: 移除 `libxr/driver/ch/ch32_usb_otgfs.cpp` 中仅用于单次排障的 `g_usbfs_*` IRQ 观测变量，保持正式驱动为最小实现。

### 修复
- **[USBFS连通性]**: 修复 CH32H417 V5F 侧 USBFS CDC 枚举失败与 CDC 打开失败问题。
  - 根因1: `Startup/startup_ch32h417_v5f.S` 与 `Startup/startup_ch32h417_v3f.S` 在 `.data/.bss` 初始化后直接跳转 `main`，没有调用 `__libc_init_array`，导致 `usbfs_device` / `usbfs_echo` 等 C++ 全局对象未构造。
  - 根因2: `libxr/driver/ch/ch32_usb_otgfs.cpp` 的 `USBFS_IRQHandler` 使用了当前 GCC 不支持的 `interrupt("WCH-Interrupt-fast")`，实际被编译成普通函数返回 `ret`，中断 ABI 错误；改为 `__attribute__((interrupt))` 后恢复为正确的 `mret`。
  - 配套修正: 修复 OTG FS 单向端点配置时把 `is_in` 误传成 `is_isochronous`、修复共享缓冲区切半逻辑硬编码 `128/128` 的问题。
  - 验证结果: 2026-03-13 已通过 `D:/Repos/wlink/target/i686-pc-windows-msvc/debug/wlink.exe -d 1` 重刷、完整断电重上电与实板连通性检查确认修复生效；当前 CDC 回环入口在 Windows 侧枚举为 `USB Serial Device (COM34)`，主机写入 `usbfs-echo-20260313` 后已成功原样回读。
- **[USBFS生命周期]**: 完成 CH32H417 `USB_OTG_FS` device mode 的 suspend、wakeup、bus reset 生命周期适配。
  - `SUSPEND` 不再执行整套 `Deinit/Init`，而是仅同步挂起状态并确认中断。
  - 新增 H417 `USBFSWakeup_IRQHandler` 与 `EXTI_Line19` 恢复路径，只恢复 suspend 后所需的控制器硬件状态。
  - `libxr/src/driver/usb/README*.md` 已把 CH32H417 纳入 `CH32 USB_OTG_FS` 已验证设备列表。

## [0.2.0] - 2026-03-12

### 新增
- **[DVP驱动]**: 新增 `LibXR::DVP` 抽象父类和 `LibXR::CH32DVP` 的 CH32H417 实现；父类保持轻量的配置与启停接口，底层 flag/interrupt 能力下沉到平台实现。
  - 方案: [202603122053_add-dvp-base-and-ch32h7-driver](archive/2026-03/202603122053_add-dvp-base-and-ch32h7-driver/)
  - 决策: add-dvp-base-and-ch32h7-driver#D001(保持 DVP 抽象层为轻量控制接口)

## [0.1.0] - 2026-03-12

### 修复
- **[构建系统]**: 修复 CMake 工具链解析逻辑，避免覆盖已有的完整编译器路径，并统一解析相关二进制工具。
  - 方案: [202603121840_fix-build-cmake-compiler-detection](archive/2026-03/202603121840_fix-build-cmake-compiler-detection/)
