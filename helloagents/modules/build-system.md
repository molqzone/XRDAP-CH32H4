# build-system

## 职责

维护仓库级 `CMakeLists.txt`，负责解析 RISC-V 工具链、组织公共源码、生成双核固件目标，并在构建后输出 ELF/HEX/BIN 产物。

## 接口定义

### 公共API
| 函数/方法 | 参数 | 返回值 | 说明 |
|----------|------|--------|------|
| `add_ch32_core_firmware` | `target_name`, `core_define`, `startup_file`, `linker_file`, `entry_file`, `app_main_file`, `app_include_dir` | 无 | 定义单个核别固件目标及后处理命令 |

## 行为规范

### 工具链解析
**条件**: 运行 `cmake -S . -B build` 或等效配置命令  
**行为**: 优先复用已设置的编译器/工具路径，未提供时再按 `riscv32-unknown-elf-*` 名称查找  
**结果**: Docker 环境和已缓存完整路径的本地环境都能进入配置阶段

### 子模块准备
**条件**: 首次克隆仓库后准备构建  
**行为**: 先执行 `git submodule update --init --recursive` 拉取 `libxr`  
**结果**: `add_subdirectory(libxr)` 能正确加载依赖源码

### 双核固件生成
**条件**: 执行构建命令  
**行为**: 为 `CH32H417_V3F` 和 `CH32H417_V5F` 分别编译、链接并生成 `.elf/.hex/.bin`  
**结果**: 产物统一写入仓库 `build/` 目录

## 依赖关系

```yaml
依赖: Core, Peripheral, FreeRTOS, Startup, User/V3F, User/V5F, libxr
被依赖: 仓库所有固件构建流程
```
