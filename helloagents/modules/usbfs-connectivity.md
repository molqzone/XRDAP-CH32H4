# USBFS 连通性

## 模块职责

记录 CH32H417 USBFS device mode 的硬件链路结论、根因修复点、生命周期收口实现和标准验收入口，避免后续重复排查。

## 当前入口状态

- `User/V5F/main.c` 仍保持最小任务启动实现。
- `User/V5F/app_main.cpp` 当前承载最小 USBFS CDC 回环入口，作为正式 V5F 应用内的标准 USBFS 验收入口。
- 代码库中仍不保留专用测试构建目标、额外宏开关或运行态调试日志逻辑。

## 板级接口结论

基于 EVT 原理图文本检索，当前确认：

- `USB_LINK` 是板载 `CH32V305F` 调试/下载器自己的 USB 网络。
- 目标 MCU 的 USBFS 走独立的 `OTG` 网络，即 `OTG_FS_DP/OTG_FS_DM`。
- `POWER.SchDoc` 中目标 USBFS 对应连接器为 `P10`，注释为 `USBFS`，封装为 `TYPE-C-Receptacle-2.0`。
- `POWER.SchDoc` 中另一个 Type-C 连接器为 `P11`，注释为 `TYPE-C`，其信号落在 `USB_P/USB_N`，与 `USB_LINK` 网络一致。

## 当前修复状态

- 已使用本地 `D:/Repos/wlink` 重新构建 `wlink.exe`，并修复 `wlink -d 1` 在多探针场景下自动回退到唯一兼容 `WCH-LinkE` 的问题。
- 已确认 `wlink dump/flash/reset` 可以稳定连接 `CH32H417QEU` 并访问 V5F 运行时符号。
- 已修复 startup 未调用 `__libc_init_array` 的问题，验证 `usbfs_device` / `usbfs_echo` 全局对象已成功构造，EP0/CDC 绑定路径会实际执行。
- 已修复 OTG FS 端点配置中的两个实现错误：
  - 单向端点布尔参数被误当成 `is_isochronous`
  - `select_buffer()` 对共享缓冲区切半时硬编码 `128/128`
- 已修复 `USBFS_IRQHandler` 的中断 ABI 问题，反汇编从普通 `ret` 变为正确的 `mret`。
- 2026-03-13 已将 `User/V5F/app_main.cpp` 切到最小 CDC 回环入口，实板枚举为 `USB Serial Device (COM34)`，主机发送 `usbfs-echo-20260313` 后已成功原样回读。
- 2026-03-13 已将 `libxr/driver/ch/ch32_usb_otgfs.cpp` 进一步收口到 H417 专项适配：
  - `Start()` 负责完整 bring-up：48 MHz 时钟、SIE reset、控制器基线状态、pull-up、USBFS IRQ 与 wakeup IRQ。
  - `Stop()` 负责完整 shutdown：关闭 device 对外可见状态、清中断、SIE reset、关闭 USBFS IRQ 与 wakeup IRQ。
  - `BUS_RST` 继续执行完整 `Deinit(true) + Init(true)`，并恢复 EP0 软件状态。
  - `SUSPEND` 改为仅基于 `USBFS_UMS_SUSPEND` 维护挂起状态，不再把 suspend 当成一次完整 reset。
  - 新增 `USBFSWakeup_IRQHandler`，通过 H417 `USBFSWakeUp_IRQn + EXTI_Line19` 构成独立恢复路径，只恢复 suspend 后需要重新确认的控制器状态，不重建设备描述符或 CDC 类实例。
- 已从通用 USB 栈中移除 V5F 专属调试符号：
  - `libxr/driver/ch/ch32_usb_endpoint_otgfs.cpp`
  - `libxr/src/driver/usb/device/cdc/cdc_base.hpp`
  - `libxr/src/driver/usb/device/dev_core.cpp`

## 结论

当前 USBFS 连通性问题已解决，最终可归纳为两类根因叠加：

- C++ 运行时初始化缺失，导致 USB 设备对象虽已链接进镜像但运行时是“未构造”的全零对象。
- USBFS 中断处理函数使用了错误的 ISR 属性，导致中断返回 ABI 错误，IRQ 消费行为异常。

在上述根因修复基础上，当前 H417 USBFS 已进一步完成 device-mode 生命周期收口：

- CDC 回环已固定为当前标准验收入口。
- `USBFS_IRQHandler + USBFSWakeup_IRQHandler` 形成 suspend、wakeup、bus reset 的闭环处理。
- 通用驱动层不再依赖任何 V5F 项目专属 trace/弱符号。

当前范围仅覆盖 CH32H417 的 USBFS device mode；USBFS host、OTG 双角色切换和多类复合设备完善不在本轮结论内。
