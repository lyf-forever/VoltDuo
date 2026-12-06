/* =========== ai-ds add begin =========== */
/**
 * @file    board_modules.h
 * @brief   VoltDuo 本板模块注册入口
 *
 * 每块板子提供同名头文件与 board_modules_register()，由构建系统的 BOARD
 * 变量选出唯一一份参与编译；app 只依赖这个接口，不感知具体板型
 */

#ifndef BOARD_MODULES_H
#define BOARD_MODULES_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

int8_t board_modules_register(void);   /* 注册本板全部设备模块 */

#ifdef __cplusplus
}
#endif

#endif /* BOARD_MODULES_H */
/* =========== ai-ds add end =========== */
