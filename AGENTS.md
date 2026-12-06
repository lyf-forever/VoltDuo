<!-- =========== ai-ds add begin =========== -->
# VoltDuo · 协作约定

## 一、AI 改动标记（硬性要求）

标记统一为**带装饰的块注释**，注释符号按语言各自语法：

| 场景 | 写法 |
|---|---|
| C / C++ / 汇编（新增） | `/* =========== ai-ds add begin =========== */` … `/* =========== ai-ds add end =========== */` |
| C / C++ / 汇编（修改） | `/* =========== ai-ds modify begin =========== */` … `/* =========== ai-ds modify end =========== */` |
| CMake / Shell / Python | `# =========== ai-ds add begin ===========` … `# =========== ai-ds add end ===========` |
| Markdown / HTML | `<!-- =========== ai-ds add begin =========== -->` … `<!-- =========== ai-ds add end =========== -->` |
| JSON / JSONC | `// =========== ai-ds add begin ===========` … `// =========== ai-ds add end ===========` |

规则：

1. 新增内容用 `add`，改动已有内容用 `modify`；
2. 只包裹 AI 引入或改动的那几行，不要把整个函数/文件包进去；
3. 整文件由 AI 新建时，文件首尾各放一个标记；
4. 删除官方原有内容时，在标记内保留原行（注释掉）或注明原值，不静默删除；
5. `CMakePresets.json` 不支持注释，豁免标记，但需在 README 或提交信息中说明。

## 二、AI 写的普通注释

1. **单行代码 / 单行改动** → 行尾注释：
   ```c
   RCM_OscInitStruct.PLL.PLLB = 25U;   // 官方 8U；本板 HSE=25MHz，故取 25U
   ```
   CMake / Shell 用 `#`，JSONC 用 `//`。
2. **多行代码 / 整块说明** → 块前块注释：
   ```c
   /* 本块负责 X，约束是 Y，来源是 Z */
   ```
   Markdown 用 `<!-- 说明 -->`，CMake 用连续 `#` 行。
3. 只写"为什么 / 约束 / 来源"，不写"是什么"（`GPIO_MODE_OUTPUT_PP` 不需要再解释成"推挽输出"）；
4. 注释语言与项目一致：中文说明，标识符保持英文。

## 三、厂商文件保持原样

- `bsp/`、`device/`、`service/`、`app/` 下的官方源文件**逐字复制**，不重写、不加私有注释；
- 移植必需的改动只允许出现在标记内，并保持最小（当前仅 `PLLB` 一行）；
- 文件名沿用厂商命名，便于与 SDK 例程 `diff`。

## 四、构建配置归属

`CMakeLists.txt`、`cmake/`、`.vscode/`、`README.md`、本文件属工程自建文件（AI 生成），不属于厂商原件。

## 五、提交信息

- 标题写**实际做成的事**：功能、架构、移植、修复；注释格式、文件重排、排版这类修饰性改动**不能**当主标题；
- 修饰性改动放进正文的一条，或单独用 `style:` 提交；
- 正文列关键决策与验证数据（编译占用、串口现象、测试结论），不写"优化了代码"这种空话。

## 六、lyf-git整理习惯-撤销重来

用户说"按老习惯整理 git"时，执行以下流程：

1. **撤销上一版提交，保留工作区**：`git reset --mixed HEAD~N`（N = 需要合并的提交数，通常是 1），确保不留中间态提交；
2. **把当前全部改动合成一个提交**：`git add -A` + 新提交，标题写这一批**主线工作**（按第五节规则），正文列关键决策与验证数据；
3. **强制推送**：`git push --force-with-lease origin main`，推送前确认远端仍指向被撤销的旧提交；
4. **结果**：历史里每一批工作只对应一个提交，不出现"改注释""补文档""返工"这类中间记录。

注意：执行前必须确认工作区内容完整（构建/验证已通过），`reset --mixed` 只回退提交、不丢文件；不要用 `--hard`。

**关键：** `reset` 到更早的基线后，新提交相对父提交包含的是**整份工程快照**（而不只是最后那批增量改动）。因此标题必须描述快照的**主体工作**（如"六层工程 + 应用"），不能写成"文档统一/注释整理"——即使最后一步只改了文档。

## 七、lyf-git整理习惯-叠加

在**干净里程碑**上开始新阶段时使用：

1. 不 reset、不改写历史，直接在 HEAD 上 `git add -A` + 新提交；
2. 普通推送 `git push origin main`，**不使用** `--force`；
3. 一个阶段 / 一个交付对应一个提交，标题按第五节写主线工作。

**两种习惯的选择规则**：

| 情况 | 用哪个 |
|---|---|
| 本批是对上一提交**未完成范围的返工、修补**，或历史里有中间态噪声 | 撤销重来 |
| 本批是在干净里程碑上的**新阶段 / 新功能 / 独立文档交付** | **叠加** |

默认优先"叠加"：只有明确需要合并/返工时，才动历史。

## 八、代码命名规范（用户约定）

- **结构体** tag 以 `_s` 结尾，typedef 别名以 `_t` 结尾；
- **枚举** tag 与 typedef 别名都用 `_e` 结尾；
- **函数指针等其它 typedef** 别名以 `_t` 结尾。

```c
typedef struct log_frame_s {
    uint8_t mod;
    uint8_t level;
} log_frame_t;

typedef enum log_level_e {
    LOG_LVL_FATAL = 0,
    LOG_LVL_DEBUG
} log_level_e;
```

规则：

1. 只约束我们自己的代码；厂商 SDK 的 `GPIO_InitTypeDef`、`UART_HandleTypeDef` 等保持原样，不改；
2. 匿名 struct/enum 也要补标签，不要只写 `typedef struct { ... } foo_t;`；
3. 指针、函数指针的 typedef 同样以 `_t` 结尾，不额外加 `_p`；
4. 板级绑定 API 用 `<器件>_<动作>`（`init` / `on` / `off` / `toggle` 等），例如 `led_on()`；
5. 通用器件驱动 API 统一为 `gen_<器件>_<动作>`，例如 `gen_led_on()`；两层前缀不得混用；
6. **函数名中的动作词永远放最后**：`system_module_all_init()`、`system_module_state_get()`、`led_alternate_set()`；不写 `system_module_init_all()`、`system_module_get_state()`、`led_set_alternate()`；
7. 上述规则只约束函数名，结构体/枚举/宏的命名不受动作位置影响；
8. 枚举 typedef 与 tag 同名，都以 `_e` 结尾，例如 `typedef enum foo_e { ... } foo_e;`。

## 九、函数注释规范（用户约定）

### 9.1 函数声明（头文件）

函数原型末尾**同一行**加简短说明：

```c
void gen_led_bind(gen_led_t *led, GPIO_TypeDef *port, uint16_t pin, uint8_t active_low);  /* LED 绑定 */
void gen_led_on(gen_led_t *led);   /* LED 亮 */
```

### 9.2 函数定义（源文件）

函数名上一行起写块注释，包含作用、参数、返回值、注意点：

```c
/**
 * @brief  点亮 LED
 * @param  led [in,out] LED 对象，须已绑定
 * @return 无
 * @note   等价于 gen_led_write(led, 1)
 */
void gen_led_on(gen_led_t *led)
{
    ...
}
```

规则：

1. 声明必须有行尾短注释；定义必须有块注释，两者都要写；
2. 参数写清方向 `[in]` / `[out]` / `[in,out]`，以及类型/取值含义；
3. `void` 返回值写 `@return 无`；
4. 前置条件、边界行为、副作用写在 `@note`；
5. **注释每行末尾不加中文句号 `。`**：`@brief` / `@param` / `@return` / `@note` 各行、声明行尾短注释都适用；英文注释按英文习惯；
6. 厂商文件保持原样，不改注释风格。

### 9.3 声明对齐

结构体成员、连续函数声明必须对齐：类型列、声明符列、行尾注释列分别对齐，**只用空格，不用 Tab**：

```c
typedef struct system_module_s
{
    const char                    *name;        /* 唯一名字，用于查重与查询 */
    system_module_level_e          level;       /* 初始化阶段 */
    uint16_t                       order;       /* 同阶段内顺序，越小越先 */
    system_module_init_fn_t        init;        /* 初始化回调，可为 NULL */
    system_module_deinit_fn_t      deinit;      /* 反初始化回调，可为 NULL */
} system_module_t;

int8_t system_module_register(const system_module_t *module);        /* 注册模块，按 level/order 排序 */
int8_t system_module_all_init(void);                                 /* 按序初始化，失败回滚 */
void   system_module_all_deinit(void);                               /* 逆序反初始化 */
system_module_state_e system_module_state_get(const char *name);     /* 查询模块状态 */
uint32_t system_module_count(void);                                  /* 已注册模块数量 */
```

规则：

1. 同一 `struct` / `union` 内成员的类型列、声明符列、注释列各自对齐；
2. 连续函数声明的返回类型列、函数名列、行尾注释列对齐；返回类型长度差异过大时，至少保证行尾注释对齐；
3. 新增/删除成员后重新对齐整块，不留下半对齐的列。

## 十、比较写法（Yoda 条件）

`==` / `!=` 比较时，**常量或字面量放左边，被比较的对象放右边**：

```c
if (NULL == led) { ... }
if (0U == led->pin) { ... }
if (NULL != blink->write) { ... }
```

规则：

1. 目的：防止把 `==` 误写成 `=`；
2. 指针判空用 `NULL`，整数用 `0U` / `0`；
3. 只约束自研代码；厂商 SDK 文件保持原样；
4. 关系运算（`<` / `>` / `<=` / `>=`）按可读性书写，不强制。

## 十一、整数类型（用户约定）

1. 函数状态返回值用 `int8_t`：`0` = 成功，`-1` = 失败；**不要用 `uint8_t` 表示负错误码**（`-1` 会变成 255）；
2. 协议字段、存储数组等按实际范围用 `uint8_t` / `int16_t` / `uint32_t` 等固定宽度类型；
3. `main`、`_write`、`fputc` 等 libc 固定签名保持 `int`，厂商文件保持原样；
4. `int8_t` 只用于明确取值范围，不会节省栈/寄存器（Cortex-M4 ABI 仍按 32 位传递），表达式中还会整型提升。

## 十二、变量与类型注释（用户约定）

所有变量定义都必须在声明行尾写简短注释，说明**这个变量用来干什么**；连续声明按 9.3 对齐类型、变量名和注释列：

```c
static system_module_slot_t s_slots[SYSTEM_MODULE_MAX];   /* 已注册模块槽位，按 level/order 排序 */
static uint32_t             s_count;                      /* 已注册模块数量 */
```

规则：

1. 文件级 / 静态 / 全局变量必须写；
2. 局部变量同样要写，循环下标可合并说明，例如 `/* i = 遍历下标，pos = 插入位置 */`；
3. 注释写用途，不要只翻译类型名；
4. 结构体成员、枚举成员、函数指针 typedef 同样适用；厂商文件保持原样；
5. 每个 `enum` / `struct` / `union` 定义前必须有块注释，说明**这个类型代表什么**，不能只注释成员。

```c
/**
 * @brief 模块在注册表中的生命周期状态
 *
 * 注册成功后为 REGISTERED，init 成功后为 INITIALIZED，失败为 FAILED
 */
typedef enum system_module_state_e
{
    ...
} system_module_state_e;
```
<!-- =========== ai-ds add end =========== -->
