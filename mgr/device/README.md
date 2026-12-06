<!-- =========== ai-ds add begin =========== -->
# device —— 设备层

收敛**器件差异**：把具体器件抽象成设备语义，屏蔽引脚、寄存器与总线细节。

## 放什么

- `generic/`：与板无关的通用器件驱动，参数化端口/引脚/极性；
- `<board>/`：具体板子的绑定，一块板一个目录，含引脚映射、板载器件 GPIO 初始化、`board_modules_register()`；
- 典型接口：`xxx_init()`、`xxx_read()`、`xxx_write()`、`xxx_set()`。

## 板型选择

构建系统用 `BOARD` 变量在 `device/` 下**选且只选一个**板级目录参与编译：

```bash
cmake --preset apm32-debug -DBOARD=voltduo_board
```

板级目录必须提供 `include/board_modules.h`，并实现：

```c
int board_modules_register(void);   /* 注册本板全部设备模块 */
```

`app/src/system.c` 只调用这个统一入口，不出现具体板型名字。新增板子时复制一份板级目录、改引脚与器件，再用 `-DBOARD=<目录名>` 切换；`BOARD` 是 cache 变量，切换后需重新 configure。

## 不放什么

- 通用器件逻辑（→ `generic/`）；
- 芯片外设配置（USART/CAN 等公共总线 → `bsp/`）；
- 业务流程与策略（→ `app/`）；
- 协议打包（→ `service/`）。

## 依赖规则

允许依赖 `bsp/`、`component/`，被 `app/`、`service/` 调用；板级绑定目录可以直接使用厂商外设类型（引脚映射就在这一层），通用器件驱动不绑定任何具体板。

## 当前内容

- `generic/`：通用器件驱动，当前有 `led`（`gen_led_t`）；
- `voltduo_board/`：本板绑定（D2 红=PB0、D3 蓝=PB1，低电平点亮），`BOARD` 默认值。
<!-- =========== ai-ds add end =========== -->
