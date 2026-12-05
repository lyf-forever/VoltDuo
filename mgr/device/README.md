<!-- =========== ai-ds add begin =========== -->
# device —— 设备层

收敛**器件差异**：把具体器件抽象成设备语义，屏蔽引脚、寄存器与总线细节。

## 放什么

- 一个器件 / 一块板一个子目录：`device/<器件名>/{include,src}`；
- 典型接口：`xxx_init()`、`xxx_read()`、`xxx_write()`、`xxx_set()`；
- 板载 LED、按键、传感器、EEPROM、外部 Flash、电机、通信模组。

## 不放什么

- GPIO 引脚号、AF 复用号、时钟使能（→ `bsp/`）；
- 业务流程与策略（→ `app/`）；
- 协议打包（→ `service/`）。

## 依赖规则

允许依赖 `bsp/`、`component/`；被 `app/`、`service/` 调用；**不得越过 bsp 直接碰 platform**。

## 当前内容

- `generic/`：通用器件驱动（参数化端口/引脚/极性，不绑定具体板）；当前有 `led`。
- `voltduo_board/`：本板绑定（D2 红=PB0、D3 蓝=PB1，低电平点亮）。
<!-- =========== ai-ds add end =========== -->
