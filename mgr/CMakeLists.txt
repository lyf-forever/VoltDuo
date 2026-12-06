# =========== ai-ds add begin ===========
cmake_minimum_required(VERSION 3.20)

# 必须在 project() 之前指定工具链文件；也可以在命令行用 -DCMAKE_TOOLCHAIN_FILE 传入
if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake"
        CACHE FILEPATH "Toolchain file")
endif()

project(voltduo_mgr C ASM)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # 供 clangd / IDE 使用：生成 compile_commands.json

# ─────────────────────────────── 参数 ───────────────────────────────
set(APM32F4_SDK "D:/Embedded_learn/APM32/APM32F4/APM32F4xx_DAL_SDK_V1.3.2"
    CACHE PATH "APM32F4xx DAL SDK 根目录（platform 层）")

if(NOT EXISTS "${APM32F4_SDK}/Libraries/APM32F4xx_DAL_Driver")
    message(FATAL_ERROR "找不到 APM32F4 SDK：${APM32F4_SDK}\n请用 -DAPM32F4_SDK=<路径> 指定")
endif()

# ─────────────────────────────── 板型选择 ───────────────────────────────
# device/ 下每个板级目录都提供 include/board_modules.h；BOARD 选中哪块，
# 就只把该目录的 src 编进固件，其余板子完全不参与编译
set(BOARD "voltduo_board" CACHE STRING "选择 device/<BOARD>/ 作为目标板")
set(BOARD_DIR "${CMAKE_CURRENT_SOURCE_DIR}/device/${BOARD}")

if(NOT EXISTS "${BOARD_DIR}/include/board_modules.h")
    file(GLOB BOARD_ENTRIES LIST_DIRECTORIES true "${CMAKE_CURRENT_SOURCE_DIR}/device/*")
    set(BOARD_NAMES "")
    foreach(entry ${BOARD_ENTRIES})
        if(EXISTS "${entry}/include/board_modules.h")
            get_filename_component(entry_name "${entry}" NAME)
            list(APPEND BOARD_NAMES "${entry_name}")
        endif()
    endforeach()
    message(FATAL_ERROR "无效的 BOARD='${BOARD}'：找不到 ${BOARD_DIR}/include/board_modules.h\n可选板型：${BOARD_NAMES}")
endif()

string(TOUPPER "${BOARD}" BOARD_MACRO)
string(REPLACE "-" "_" BOARD_MACRO "${BOARD_MACRO}")

set(SDK_LIB   "${APM32F4_SDK}/Libraries")
set(DEVICE    "${SDK_LIB}/Device/Geehy/APM32F4xx")

# ─────────────────────────────── 源文件（按层收集）───────────────────────────────
# platform：芯片厂商库（DAL/CMSIS）+ 启动文件 + SystemInit，来自外部 SDK
file(GLOB DAL_SOURCES "${SDK_LIB}/APM32F4xx_DAL_Driver/Source/*.c")
list(FILTER DAL_SOURCES EXCLUDE REGEX ".*_template\\.c$")

# bsp：板级资源（时钟、GPIO、USART、CAN、NVIC、中断向量）
file(GLOB_RECURSE BSP_SOURCES     "${CMAKE_CURRENT_SOURCE_DIR}/bsp/src/*.c")
# device：通用器件驱动（device/generic）+ 当前选中的板级绑定（device/<BOARD>）
file(GLOB DEVICE_GENERIC_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/device/generic/src/*.c")
file(GLOB BOARD_SOURCES         "${BOARD_DIR}/src/*.c")
# service：通用服务（日志）
file(GLOB_RECURSE SERVICE_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/service/*/src/*.c")
# component：与硬件无关的通用组件（当前为空）
file(GLOB_RECURSE COMPONENT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/component/*/src/*.c")
# app：业务
file(GLOB_RECURSE APP_SOURCES     "${CMAKE_CURRENT_SOURCE_DIR}/app/src/*.c")

set(PROJECT_SOURCES
    ${DAL_SOURCES}
    ${DEVICE}/Source/system_apm32f4xx.c
    ${DEVICE}/Source/gcc/startup_apm32f407xx.S
    ${BSP_SOURCES}
    ${DEVICE_GENERIC_SOURCES}
    ${BOARD_SOURCES}
    ${SERVICE_SOURCES}
    ${COMPONENT_SOURCES}
    ${APP_SOURCES}
)

add_executable(${PROJECT_NAME}.elf ${PROJECT_SOURCES})

# ─────────────────────────────── 宏与头文件 ───────────────────────────────
target_compile_definitions(${PROJECT_NAME}.elf PUBLIC
    USE_DAL_DRIVER
    APM32F407xx
    HSE_VALUE=25000000U       # 本板 25MHz 晶振（官方 Mini 板为 8MHz）
    BOARD_${BOARD_MACRO}=1    # 当前板型，如 BOARD_VOLTDUO_BOARD
)

target_include_directories(${PROJECT_NAME}.elf PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/app/include
    ${CMAKE_CURRENT_SOURCE_DIR}/bsp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/component/blink/include
    ${CMAKE_CURRENT_SOURCE_DIR}/component/module/include
    ${CMAKE_CURRENT_SOURCE_DIR}/device/generic/include
    ${BOARD_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/service/log/include
    ${SDK_LIB}/APM32F4xx_DAL_Driver/Include
    ${DEVICE}/Include
    ${SDK_LIB}/CMSIS/Include
)

# ─────────────────────────────── 编译/链接选项 ───────────────────────────────
set(MCU_FLAGS -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard)

target_compile_options(${PROJECT_NAME}.elf PUBLIC
    ${MCU_FLAGS}
    -Wall -Wextra
    -ffunction-sections -fdata-sections
    -fno-common
    -O0 -g3
)

target_link_options(${PROJECT_NAME}.elf PUBLIC
    ${MCU_FLAGS}
    -T${CMAKE_CURRENT_SOURCE_DIR}/ld/apm32f407xg_flash.ld
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=${PROJECT_NAME}.map
    -Wl,--print-memory-usage
)

set_target_properties(${PROJECT_NAME}.elf PROPERTIES
    OUTPUT_NAME "${PROJECT_NAME}"
    SUFFIX ".elf"
)

# 生成 hex / bin，方便 pyocd 烧录
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND arm-none-eabi-objcopy -O ihex   $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
    COMMAND arm-none-eabi-objcopy -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
    COMMAND arm-none-eabi-size $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "生成 hex/bin 并打印尺寸"
)
# =========== ai-ds add end ===========
