/* =========== ai-ds add begin =========== */
/**
 * @file    system.h
 * @brief   系统模块注册与初始化入口
 *
 * 通过 CONFIG_MODULE_* 决定注入哪些模块，调用 system_init() 一次性完成
 * 注册与按序初始化；模块顺序由 component/module 的 level/order 决定
 */

#ifndef SYSTEM_H
#define SYSTEM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* 模块注入开关：1 = 注册并初始化，0 = 不注册 */
#ifndef CONFIG_MODULE_BSP_BOARD
#define CONFIG_MODULE_BSP_BOARD   1
#endif

#ifndef CONFIG_MODULE_BOARD
#define CONFIG_MODULE_BOARD   1
#endif

int8_t system_init(void);    /* 注册全部模块并按序初始化 */
void   system_deinit(void);  /* 逆序反初始化全部模块 */

#ifdef __cplusplus
}
#endif

#endif /* SYSTEM_H */
/* =========== ai-ds add end =========== */
