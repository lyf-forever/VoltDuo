/* =========== ai-ds add begin =========== */
/**
 * @file    module.h
 * @brief   模块注册与初始化表（类 Linux initcall，不是设备树）
 *
 * 只负责"注册、排序、初始化、回滚、反初始化"，不依赖任何芯片头文件
 * 使用前先 system_module_register() 注册，再 system_module_all_init()
 * 约定了四级顺序：BOARD → DEVICE → SERVICE → APP，同级按 order 升序
 */

#ifndef COMPONENT_MODULE_H
#define COMPONENT_MODULE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define SYSTEM_MODULE_MAX   16U   /* 注册表容量，按需调整 */

/**
 * @brief 模块类型（层级）
 *
 * BOARD → DEVICE → SERVICE → APP 表示模块所属层；注册表先按类型排序，再按 order 排序
 */
typedef enum system_module_level_e
{
    SYSTEM_MODULE_LEVEL_BOARD = 0,   /* 时钟、引脚、控制台 */
    SYSTEM_MODULE_LEVEL_DEVICE,      /* 板载器件 */
    SYSTEM_MODULE_LEVEL_SERVICE,     /* 日志、协议、存储 */
    SYSTEM_MODULE_LEVEL_APP,         /* 业务 */
    SYSTEM_MODULE_LEVEL_COUNT        /* 类型数量，仅用于边界检查 */
} system_module_level_e;

/**
 * @brief 模块在注册表中的生命周期状态
 *
 * 注册成功后为 REGISTERED，init 成功后为 INITIALIZED，失败为 FAILED
 */
typedef enum system_module_state_e
{
    SYSTEM_MODULE_STATE_UNREGISTERED = 0,   /* 未注册 */
    SYSTEM_MODULE_STATE_REGISTERED,         /* 已注册，等待初始化 */
    SYSTEM_MODULE_STATE_INITIALIZED,        /* 初始化完成 */
    SYSTEM_MODULE_STATE_FAILED              /* 初始化失败 */
} system_module_state_e;

typedef int8_t (*system_module_init_fn_t)(void);     /* 模块初始化回调：0 成功，-1 失败 */
typedef void   (*system_module_deinit_fn_t)(void);   /* 模块反初始化回调 */

/**
 * @brief 模块描述符
 *
 * 每个模块导出一个 const 实例，包含名字、类型、同类型顺序和 init/deinit 回调
 */
typedef struct system_module_s
{
    const char                    *name;        /* 唯一名字，用于查重与查询 */
    system_module_level_e          level;       /* 模块类型，决定初始化先后 */
    uint16_t                       order;       /* 同类型内顺序，越小越先 */
    system_module_init_fn_t        init;        /* 初始化回调，可为 NULL */
    system_module_deinit_fn_t      deinit;      /* 反初始化回调，可为 NULL */
} system_module_t;

int8_t system_module_register(const system_module_t *module);        /* 注册模块，按 level/order 排序 */
int8_t system_module_all_init(void);                                 /* 按序初始化，失败回滚 */
void   system_module_all_deinit(void);                               /* 逆序反初始化 */
system_module_state_e system_module_state_get(const char *name);      /* 查询模块状态 */
uint32_t system_module_count(void);                                  /* 已注册模块数量 */

#ifdef __cplusplus
}
#endif

#endif /* COMPONENT_MODULE_H */
/* =========== ai-ds add end =========== */
