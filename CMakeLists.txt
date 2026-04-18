cmake_minimum_required(VERSION 3.19)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Standard settings
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

# Toolchain
set(COMPILER_PREFIX "riscv32-unknown-elf-")

function(resolve_prefixed_tool out_var tool_suffix)
  if(DEFINED ${out_var} AND NOT "${${out_var}}" STREQUAL "")
    set(${out_var} "${${out_var}}" PARENT_SCOPE)
    return()
  endif()

  set(_tool_hints)
  if(DEFINED CMAKE_C_COMPILER AND IS_ABSOLUTE "${CMAKE_C_COMPILER}")
    get_filename_component(_compiler_dir "${CMAKE_C_COMPILER}" DIRECTORY)
    list(APPEND _tool_hints "${_compiler_dir}")
  endif()

  unset(_resolved_tool CACHE)
  unset(_resolved_tool)
  find_program(_resolved_tool NAMES "${COMPILER_PREFIX}${tool_suffix}" HINTS ${_tool_hints})
  if(_resolved_tool)
    set(${out_var} "${_resolved_tool}" PARENT_SCOPE)
  else()
    set(${out_var} "${COMPILER_PREFIX}${tool_suffix}" PARENT_SCOPE)
  endif()
  unset(_resolved_tool CACHE)
  unset(_resolved_tool)
endfunction()

resolve_prefixed_tool(CMAKE_C_COMPILER gcc)
resolve_prefixed_tool(CMAKE_CXX_COMPILER g++)
resolve_prefixed_tool(CMAKE_ASM_COMPILER gcc)
resolve_prefixed_tool(CMAKE_LINKER gcc)
resolve_prefixed_tool(CMAKE_AR ar)
resolve_prefixed_tool(CMAKE_OBJCOPY objcopy)
resolve_prefixed_tool(CMAKE_OBJDUMP objdump)
resolve_prefixed_tool(SIZE size)

# Output directory
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/build)
set(FIRMWARE_OUTPUT_DIR ${EXECUTABLE_OUTPUT_PATH})
file(MAKE_DIRECTORY "${FIRMWARE_OUTPUT_DIR}")

project(CH32H417_LibXR_Template)

# Enable languages
enable_language(C CXX ASM)

# Flags
set(CPU_FLAGS "-march=rv32imac_zicsr_zifencei -mabi=ilp32 -msmall-data-limit=8 -mno-save-restore")
set(COMMON_FLAGS "-Wall -Wextra -fno-builtin -ffunction-sections -fdata-sections -fsigned-char -fsingle-precision-constant -Wunused -Wuninitialized")
set(COMMON_LINK_OPTIONS
  -nostartfiles
  -Xlinker --gc-sections
  -Wl,--print-memory-usage
  --specs=nano.specs
  --specs=nosys.specs
)

set(CMAKE_C_FLAGS "${CPU_FLAGS} ${COMMON_FLAGS} -fmessage-length=0" CACHE INTERNAL "" FORCE)
set(CMAKE_CXX_FLAGS "${CPU_FLAGS} ${COMMON_FLAGS} -fno-use-cxa-atexit -fno-exceptions -fno-rtti -fno-threadsafe-statics" CACHE INTERNAL "" FORCE)
set(CMAKE_ASM_FLAGS "${CPU_FLAGS} -x assembler-with-cpp" CACHE INTERNAL "" FORCE)

# Common sources and includes
set(COMMON_INCLUDE_DIRS
  ${CMAKE_CURRENT_SOURCE_DIR}/Core
  ${CMAKE_CURRENT_SOURCE_DIR}/User
  ${CMAKE_CURRENT_SOURCE_DIR}/Peripheral/inc
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/include
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/GCC/RISC-V
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/GCC/RISC-V/chip_specific_extensions/RV32I_PFIC_no_extensions
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/Common
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/MemMang
)

file(GLOB CORE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/Core/*.c")
file(GLOB PERIPHERAL_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/Peripheral/src/*.c")
set(FREERTOS_SOURCES
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/croutine.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/event_groups.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/list.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/queue.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/stream_buffer.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/tasks.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/timers.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/GCC/RISC-V/port.c
  ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/MemMang/heap_4.c
)
set(PORT_ASM_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/FreeRTOS/portable/GCC/RISC-V/portASM.S)
set(COMMON_SUPPORT_SOURCES)

# LibXR
set(LIBXR_SYSTEM FreeRTOS)
set(LIBXR_DRIVER ch)
set(LIBXR_CH32_CONFIG_FILE ch32h417_conf.h)
set(LIBXR_DEFAULT_SCALAR double)
set(LIBXR_PRINTF_BUFFER_SIZE 128)
set(LIBXR_LOG_LEVEL 4)
set(LIBXR_LOG_OUTPUT_LEVEL 4)
set(XR_LOG_MESSAGE_MAX_LEN 64)
add_subdirectory(libxr)

target_include_directories(xr PUBLIC ${COMMON_INCLUDE_DIRS})
target_compile_options(xr PRIVATE -Og)

# Core firmware helper
function(add_ch32_core_firmware target_name core_define startup_file linker_file entry_file app_main_file app_include_dir)
  add_executable(${target_name}
    ${CORE_SOURCES}
    ${PERIPHERAL_SOURCES}
    ${FREERTOS_SOURCES}
    ${COMMON_SUPPORT_SOURCES}
    ${PORT_ASM_SOURCE}
    ${startup_file}
    ${entry_file}
    ${app_main_file}
  )

  set_target_properties(${target_name} PROPERTIES
    SUFFIX ".elf"
    RUNTIME_OUTPUT_DIRECTORY "${FIRMWARE_OUTPUT_DIR}"
  )

  target_include_directories(${target_name} PRIVATE
    ${COMMON_INCLUDE_DIRS}
    ${app_include_dir}
  )
  target_compile_definitions(${target_name} PRIVATE ${core_define})
  target_compile_options(${target_name} PRIVATE -Og -Wno-psabi)
  target_link_options(${target_name} PRIVATE
    ${COMMON_LINK_OPTIONS}
    -Wl,-Map=${FIRMWARE_OUTPUT_DIR}/${target_name}.map
    -T ${linker_file}
  )
  target_link_libraries(${target_name} PRIVATE xr m c)

  add_custom_command(TARGET ${target_name} POST_BUILD
    COMMAND ${SIZE} $<TARGET_FILE:${target_name}>
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${target_name}> ${FIRMWARE_OUTPUT_DIR}/${target_name}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${target_name}> ${FIRMWARE_OUTPUT_DIR}/${target_name}.bin
    COMMENT "Building ${target_name}.hex and ${target_name}.bin"
  )
endfunction()

# Dual-core firmware targets
add_ch32_core_firmware(
  CH32H417_V3F
  Core_V3F
  ${CMAKE_CURRENT_SOURCE_DIR}/Startup/startup_ch32h417_v3f.S
  ${CMAKE_CURRENT_SOURCE_DIR}/Link_v3f.ld
  ${CMAKE_CURRENT_SOURCE_DIR}/User/V3F/main.c
  ${CMAKE_CURRENT_SOURCE_DIR}/User/V3F/app_main.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/User/V3F
)

add_ch32_core_firmware(
  CH32H417_V5F
  Core_V5F
  ${CMAKE_CURRENT_SOURCE_DIR}/Startup/startup_ch32h417_v5f.S
  ${CMAKE_CURRENT_SOURCE_DIR}/Link_v5f.ld
  ${CMAKE_CURRENT_SOURCE_DIR}/User/V5F/main.c
  ${CMAKE_CURRENT_SOURCE_DIR}/User/V5F/app_main.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/User/V5F
)
