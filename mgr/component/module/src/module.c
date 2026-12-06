/* =========== ai-ds add begin =========== */
/**
 * @file    module.c
 * @brief   模块注册与初始化表实现
 *
 * 静态数组 + 插入排序，无动态内存；初始化失败按逆序回滚已完成的模块
 */

#include <stddef.h>
#include <string.h>

#include "module.h"

/**
 * @brief 注册表槽位
 *
 * 保存模块描述符指针及其当前状态，槽位本身由注册表静态持有
 */
typedef struct system_module_slot_s
{
    const system_module_t  *module;    /* 模块描述符，生命周期覆盖整个运行期 */
    system_module_state_t   state;     /* 当前注册/初始化状态 */
} system_module_slot_t;

static system_module_slot_t s_slots[SYSTEM_MODULE_MAX];   /* 已注册模块槽位，按 level/order 排序 */
static uint32_t             s_count;                      /* 已注册模块数量 */

/**
 * @brief  判断 a 是否应排在 b 之前
 * @param  a [in] 模块 A
 * @param  b [in] 模块 B
 * @return 1 = A 在前，0 = A 在后
 * @note   level 升序；同 level 时 order 小的在前，相等保持原顺序
 */
static uint8_t module_before(const system_module_t *a, const system_module_t *b)
{
    if (a->level != b->level)
    {
        return (a->level < b->level) ? 1U : 0U;
    }
    return (a->order <= b->order) ? 1U : 0U;
}

/**
 * @brief  回滚已初始化的模块（不含失败的那个）
 * @param  failed_index [in] 初始化失败的槽位下标
 * @return 无
 * @note   逆序调用 deinit，把状态恢复为 REGISTERED
 */
static void system_module_rollback(uint32_t failed_index)
{
    uint32_t i = failed_index;   /* 从失败槽位的前一个位置开始回滚 */

    while (i > 0U)
    {
        i--;
        if (SYSTEM_MODULE_STATE_INITIALIZED == s_slots[i].state)
        {
            if (NULL != s_slots[i].module->deinit)
            {
                s_slots[i].module->deinit();
            }
            s_slots[i].state = SYSTEM_MODULE_STATE_REGISTERED;
        }
    }
}

/**
 * @brief  注册模块
 * @param  module [in] 模块描述符，生命周期必须覆盖整个运行期
 * @return 0 = 成功，-1 = 参数为空/表满/名字重复
 * @note   按 level/order 插入排序；注册应在初始化之前完成
 */
int8_t system_module_register(const system_module_t *module)
{
    uint32_t i, pos;   /* i = 遍历下标，pos = 插入位置 */

    if ((NULL == module) || (NULL == module->name) || (s_count >= SYSTEM_MODULE_MAX))
    {
        return -1;
    }

    for (i = 0U; i < s_count; i++)
    {
        if (0 == strcmp(s_slots[i].module->name, module->name))
        {
            return -1;
        }
    }

    pos = s_count;
    while (pos > 0U)
    {
        if (module_before(s_slots[pos - 1U].module, module))
        {
            break;
        }
        s_slots[pos] = s_slots[pos - 1U];
        pos--;
    }

    s_slots[pos].module = module;
    s_slots[pos].state  = SYSTEM_MODULE_STATE_REGISTERED;
    s_count++;
    return 0;
}

/**
 * @brief  按注册顺序初始化所有模块
 * @return 0 = 全部成功，-1 = 某个模块失败（已回滚）
 * @note   init 为 NULL 的模块直接标记为已初始化；失败模块由自身负责清理
 */
int8_t system_module_all_init(void)
{
    uint32_t i;   /* 槽位遍历下标 */

    for (i = 0U; i < s_count; i++)
    {
        int8_t ret = 0;   /* 当前模块 init 的返回值 */

        if (SYSTEM_MODULE_STATE_REGISTERED != s_slots[i].state)
        {
            continue;
        }

        if (NULL != s_slots[i].module->init)
        {
            ret = s_slots[i].module->init();
        }

        if (0 != ret)
        {
            s_slots[i].state = SYSTEM_MODULE_STATE_FAILED;
            system_module_rollback(i);
            return -1;
        }

        s_slots[i].state = SYSTEM_MODULE_STATE_INITIALIZED;
    }

    return 0;
}

/**
 * @brief  逆序反初始化所有已初始化模块
 * @return 无
 * @note   deinit 为 NULL 的模块只改状态
 */
void system_module_all_deinit(void)
{
    uint32_t i = s_count;   /* 从最后一个槽位开始往前遍历 */

    while (i > 0U)
    {
        i--;
        if (SYSTEM_MODULE_STATE_INITIALIZED == s_slots[i].state)
        {
            if (NULL != s_slots[i].module->deinit)
            {
                s_slots[i].module->deinit();
            }
            s_slots[i].state = SYSTEM_MODULE_STATE_REGISTERED;
        }
    }
}

/**
 * @brief  按名字查询模块状态
 * @param  name [in] 模块名
 * @return 模块状态；未找到返回 UNREGISTERED
 */
system_module_state_t system_module_state_get(const char *name)
{
    uint32_t i;   /* 槽位遍历下标 */

    if (NULL == name)
    {
        return SYSTEM_MODULE_STATE_UNREGISTERED;
    }

    for (i = 0U; i < s_count; i++)
    {
        if (0 == strcmp(s_slots[i].module->name, name))
        {
            return s_slots[i].state;
        }
    }

    return SYSTEM_MODULE_STATE_UNREGISTERED;
}

/**
 * @brief  获取已注册模块数量
 * @return 已注册模块数量
 */
uint32_t system_module_count(void)
{
    return s_count;
}
/* =========== ai-ds add end =========== */
