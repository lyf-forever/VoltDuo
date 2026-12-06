<!-- =========== ai-ds add begin =========== -->
# component/module —— 模块注册与初始化表

类 Linux `initcall` 的模块注册表，**不是设备树**：设备树描述硬件，这里决定"谁在什么层级、按什么顺序初始化"。

## 初始化顺序

```
BOARD（时钟/引脚/控制台） → DEVICE（板载器件） → SERVICE（日志/协议） → APP（业务）
```

同层内按 `order` 升序；`order` 相同则保持注册顺序。

## API

| 函数 | 作用 |
|---|---|
| `system_module_register(mod)` | 注册模块，按 `level/order` 插入排序；重名/表满返回 -1 |
| `system_module_all_init()` | 按序初始化；某个失败则逆序回滚已初始化的模块 |
| `system_module_all_deinit()` | 逆序反初始化 |
| `system_module_state_get(name)` | 查询模块状态 |
| `system_module_count()` | 已注册模块数量 |

## 模块描述符

```c
const system_module_t g_xxx_module =
{
    "xxx",                          /* 唯一名字 */
    SYSTEM_MODULE_LEVEL_DEVICE,     /* 模块类型 */
    0U,                             /* 同类型内顺序 */
    xxx_module_init,                /* int8_t (*)(void)，返回 0 成功 */
    NULL                            /* void (*)(void)，可为 NULL */
};
```

## 用法

1. 模块在自己的 `.c` 里导出描述符，并在头文件里 `extern`；
2. `app/src/system.c` 作为**组合根**，用 `#if CONFIG_MODULE_*` 决定注册哪些模块；
3. `main()` 只调用 `system_init()`，不再逐个初始化外设。

## 规则

- 全静态数组，无动态内存；注册必须在初始化之前完成；
- 模块之间不互相调用初始化函数，顺序只由 `level/order` 决定；
- `init` 返回非 0 视为失败，已初始化的模块会被逆序 `deinit`；
- 失败模块自身负责清理，注册表不会对它调用 `deinit`。
<!-- =========== ai-ds add end =========== -->
