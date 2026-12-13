# 📘 org.nvim 特殊属性与内置属性速查

本文档记录 `org.nvim` 中的两类重要属性：**系统动态计算出的特殊属性（Special Properties）** 与 **写在 `:PROPERTIES:` 抽屉里触发内置功能的保留属性**。

> [!NOTE]
> LazyVim 默认 `<Leader>` 为 `Space`，`org.nvim` 默认前缀 `<prefix>` 为 `<Leader>o`（即 `<Space>o`）。

---

## 一、真正的特殊属性（16 个，动态提取，不存抽屉）

这 16 个属性的值来自标题本身、时间戳或计时记录，通常用于查询匹配与列视图展示，不直接写入 `:PROPERTIES:` 抽屉：

| 分类 | 属性名 | 含义 |
| :--- | :--- | :--- |
| **标题结构** | `ITEM` | 标题纯文本（不含 TODO 关键字、优先级、标签） |
| | `TODO` | 当前 TODO 状态（如 `TODO`、`NEXT`、`DONE`） |
| | `PRIORITY` | 优先级（如 `A`、`B`、`C`） |
| | `LEVEL` | 标题层级（`*` 为 `1`，`**` 为 `2`；仅用于搜索匹配，列视图为空） |
| | `TAGS` | 仅当前标题自身标注的标签（如 `:work:`） |
| | `ALLTAGS` | 全部标签（包含从父标题和 `#+FILETAGS:` 继承的） |
| **文件/分类** | `CATEGORY` | 分类名（优先级：`:CATEGORY:` 属性 > `#+CATEGORY:` > 文件名） |
| | `FILE` | 所在文件路径 |
| **时间相关** | `SCHEDULED` | 计划时间（`SCHEDULED: <...>`） |
| | `DEADLINE` | 截止时间（`DEADLINE: <...>`） |
| | `CLOSED` | 完成/关闭时间（`CLOSED: [...]`） |
| | `TIMESTAMP` | 条目内第一个活跃时间戳（`<...>`） |
| | `TIMESTAMP_IA` | 条目内第一个非活跃时间戳（`[...]`） |
| **计时/阻塞** | `CLOCKSUM` | 当前条目及子树累计总工时 |
| | `CLOCKSUM_T` | 今日累计工时 |
| | `BLOCKED` | 任务是否被依赖阻塞而不能标为 DONE（被阻塞为 `"t"`，否则为空） |

### 常见用法

1. **Agenda 条件筛选**（`<Space>oa` 后按 `m` 进行标签/属性匹配）：
   * `LEVEL=2+TODO="NEXT"` — 查找所有二级的 `NEXT` 任务
   * `CATEGORY="work"+DEADLINE<="<+7d>"` — 查找 `work` 分类下 7 天内截止的任务
   * `PRIORITY="A"-BLOCKED="t"` — 查找优先级为 `A` 且未被阻塞的任务
   * `TIMESTAMP_IA>="[-7d]"` — 查找近 7 天创建的条目

2. **Column View 列视图展示**（`<Space>oC`）：
   在文件顶部添加 `#+COLUMNS:`，将这些属性像表格一样汇总展示：
   ```org
   #+COLUMNS: %30ITEM %TODO %3PRIORITY %CATEGORY %Effort{:} %CLOCKSUM
   ```

3. **通过 `<Space>op` 设置时的限制与 `CATEGORY` 绕过方式**：
   * 只有 **`TODO`、`PRIORITY`、`SCHEDULED`、`DEADLINE`** 这 4 个特殊属性允许用 `<Space>op` 设置，修改后会直接更新标题行或计划行（留空即删除），不会写进属性抽屉。
   * 其余特殊属性会提示只读报错（`cannot be set with org-entry-put`）。
   * **`CATEGORY` 的两种绕过方法**（因 `org.nvim` 将 `CATEGORY` 也列入了只读表）：
     1. 用 `<Space>op` 时手动输入小写的 **`category`**（不要选补全的大写 `CATEGORY`），写入 `:category: 分类名` 后解析器会自动按大写识别，Agenda 和属性匹配均等价生效。
     2. 直接在标题下或文件顶部手写：
        ```org
        #+CATEGORY: 文件级默认分类

        * 你的标题
        :PROPERTIES:
        :CATEGORY: 子树覆盖分类
        :END:
        ```

---

## 二、`:PROPERTIES:` 抽屉常用内置功能属性

这些是用 `<Space>op` 或手写放进属性抽屉、用来控制插件行为的属性：

| 属性名 | 作用 | 示例 |
| :--- | :--- | :--- |
| `ID` | 全局唯一 ID，用于跨文件稳定链接 `[[id:...]]`（移动标题不失效） | 按 `<Space>olI` 自动生成 |
| `CUSTOM_ID` | 手动命名的锚点，用于 `[[#my-sec]]` 链接和导出 HTML 锚点 | `:CUSTOM_ID: gtd-rules` |
| `Effort` | 预估耗时，可在列视图里求和（`%Effort{:}`）并与实际计时对比 | 按 `<Space>oxe` 设为 `1:00` |
| `STYLE` | 设为 `habit` 时启用习惯追踪（`heatmap` 习惯视图依赖它） | `:STYLE: habit` |
| `REPEAT_TO_STATE` | 重复任务标为完成后重置成的状态（如 Habit 模板） | `:REPEAT_TO_STATE: NEXT` |
| `ORDERED` | 设为 `t` 时强制子任务按顺序完成（需开启 `enforce_todo_dependencies`） | `:ORDERED: t` |
| `NOBLOCKING` | 设为 `t` 时豁免依赖阻塞检查 | `:NOBLOCKING: t` |
| `LOGGING` | 单独覆盖该子树的日志策略（`nil` 关日志、`lognotedone` 完工写笔记） | `:LOGGING: nil` |
| `COLUMNS` | 仅对当前子树生效的 Column View 格式 | `:COLUMNS: %25ITEM %Effort{:}` |
| `CATEGORY` | 覆盖当前子树或文件的分类名，显示在 Agenda 最左列 | `:CATEGORY: 学习` |
| `POMODOROS` | `pomodoro` 扩展自动累计的完成番茄数 | `:POMODOROS: 4` |
| **`<属性>_ALL`** | 定义某属性的候选值列表，设置时自动弹出选项 | `#+PROPERTY: Effort_ALL 0:15 0:30 1:00 2:00` |
| **`<属性>+`** | 向已有值（含父级继承值）追加内容，而不是覆盖 | `:Owners+: Bob` |

### 文件级属性写法示例

放在文件最顶部（第一个标题之上）：

```org
#+CATEGORY: 工作
#+PROPERTY: Effort_ALL 0:15 0:30 1:00 2:00
```

或使用文件级属性抽屉（光标在第一个标题上方按 `<Space>op` 也会自动创建/更新此处）：

```org
:PROPERTIES:
:CATEGORY: 工作
:Effort_ALL: 0:15 0:30 1:00 2:00
:END:
```

---

## 三、常用操作快捷键速查（前缀 `<Space>o`）

| 快捷键 | 作用 |
| :--- | :--- |
| `<Space>op` | 设置属性（光标在第一个标题上方时，写入文件级属性抽屉） |
| `<C-c><C-x>P` | 一次输入 `属性: 值` 直接写入 |
| `<Space>oP` | 删除属性（及其对应的 `属性+` 追加行） |
| `<Space>oxe` | 快捷设置 `Effort` 预估耗时 |
| `<Space>olI` | 为当前条目生成或查看 `ID` |
| `<S-Left>` / `<S-Right>` | （光标在属性行上）在 `_ALL` 定义的候选值之间循环切换 |
| `<C-c><C-c>` | （光标在属性行上）打开属性动作菜单（改值、删除、全文件删除、重算汇总） |
| `<Space>oC` | 打开 / 退出 Column View（列视图） |
