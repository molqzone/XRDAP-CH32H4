# 模块索引

> 通过此文件快速定位模块文档

## 模块清单

| 模块 | 职责 | 状态 | 文档 |
|------|------|------|------|
| build-system | 管理 CMake 工具链解析、目标定义与产物输出 | 🚧 | [build-system.md](./build-system.md) |
| dvp-driver | 管理 LibXR DVP 抽象接口与 CH32H417 平台实现 | 🚧 | [dvp-driver.md](./dvp-driver.md) |
| usbfs-connectivity | 记录 USBFS 连通性问题根因、生命周期收口与标准验收入口 | ✅ | [usbfs-connectivity.md](./usbfs-connectivity.md) |

## 模块依赖关系

```text
build-system -> Core
build-system -> Peripheral
build-system -> FreeRTOS
build-system -> Startup
build-system -> User/V3F, User/V5F
build-system -> libxr

dvp-driver -> libxr/src/driver/dvp.hpp
dvp-driver -> libxr/driver/ch/ch32_dvp.hpp/.cpp
dvp-driver -> Peripheral/src/ch32h417_dvp.c

usbfs-connectivity -> User/V5F/app_main.cpp
usbfs-connectivity -> libxr/driver/ch/ch32_usb_otgfs.cpp
usbfs-connectivity -> EVT/PUB/SCHPCB/CH32H417QEU-R1/*
usbfs-connectivity -> D:/Repos/wlink
```

## 状态说明
- ✅ 稳定
- 🚧 开发中
- 📝 规划中
