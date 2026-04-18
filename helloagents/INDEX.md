# CH32H417QE_LibXR_Template 知识库

> 本文件是知识库入口，优先提供项目上下文、模块索引和方案追踪。

## 快速导航

| 需要了解 | 读取文件 |
|---------|---------|
| 项目概况、技术栈、构建约束 | [context.md](context.md) |
| 模块索引 | [modules/_index.md](modules/_index.md) |
| 构建模块说明 | [modules/build-system.md](modules/build-system.md) |
| DVP 驱动说明 | [modules/dvp-driver.md](modules/dvp-driver.md) |
| USBFS 生命周期与回环验收说明 | [modules/usbfs-connectivity.md](modules/usbfs-connectivity.md) |
| 变更历史 | [CHANGELOG.md](CHANGELOG.md) |
| 历史方案归档 | [archive/_index.md](archive/_index.md) |
| 当前待执行方案 | [plan/](plan/) |

## 知识库状态

```yaml
最后更新: 2026-03-13 15:20
模块数量: 3
待执行方案: 0
```

## 读取指引

```yaml
启动任务:
  1. 读取本文件获取导航
  2. 读取 context.md 获取项目上下文和当前约束
  3. 检查 plan/ 目录是否存在进行中的方案包

任务相关:
  - 涉及构建或工具链: 读取 modules/build-system.md
  - 涉及 DVP 抽象或 CH32 实现: 读取 modules/dvp-driver.md
  - 涉及 USBFS 连通性、底层修复或板级接口判断: 读取 modules/usbfs-connectivity.md
  - 需要查看修复历史: 读取 CHANGELOG.md 和 archive/_index.md
  - 查看本次 DVP 实现记录: 读取 archive/2026-03/202603122053_add-dvp-base-and-ch32h7-driver/*
```
