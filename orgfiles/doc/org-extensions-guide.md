# 📘 org.nvim 扩展使用说明（Review / Pomodoro / Heatmap）

本文档介绍目前在 `~/.config/nvim/lua/plugins/org.lua` 中已启用的 3 个核心扩展：**周回顾（`review`）**、**番茄钟（`pomodoro`）** 与 **热力图（`heatmap`）**。

> [!NOTE]
> LazyVim 默认 `<Leader>` 为 `Space`，`org.nvim` 默认前缀 `<prefix>` 为 `<Leader>o`（即 `<Space>o`）。

---

## ⚡ 全局入口速查表

| 扩展 | 快捷键 | 命令 |
| :--- | :--- | :--- |
| 周回顾 (`review`) | `<Space>oW` | `:Org review [step\|restart]` |
| 番茄钟 (`pomodoro`) | `<Space>ozs`（开始） | `:Org pomodoro [start\|pause\|resume\|stop\|skip\|status]` / `:Org Pomo <分钟>` |
| 热力图 (`heatmap`) | `<Space>oVh` | `:Org heatmap [clock\|closed\|habit] [tag\|file]` |

---

## 一、周回顾（`review` — GTD Weekly Review）

### 1. 启动与跳转命令

* `<Space>oW` 或 `:Org review`：开始新的周回顾，或恢复上次未完成的回顾进度。
* `:Org review <步骤名或序号>`：直接跳转到指定步骤（支持 `<Tab>` 补全，例如 `:Org review overdue`）。
* `:Org review restart`：放弃未完成的回顾进度并重新开始。

### 2. 8 个默认步骤（对应当前配置）

1. **`inbox`**：读取 `~/org/refile.org` 的顶层条目，逐条清理分拣。
2. **`stuck`**：检查卡住的项目（`agenda.stuck_projects`）。
3. **`waiting`**：列出处于 `WAITING` 状态的条目。
4. **`overdue`**：已过期（Scheduled / Deadline 在今天之前）的任务，按最旧优先排序。
5. **`upcoming`**：未来 `14` 天内有排期、截止时间或日期的事项。
6. **`someday`**：带有 `:someday:` / `:maybe:` 标签或处于 `SOMEDAY` / `MAYBE` 状态的条目。
7. **`clock`**：汇总最近 `7` 天的计时总时长，并列出耗时前 `10` 的条目。
8. **`reflect`**：回答反思问题（当前配置：`本周最大的收获?`、`下周最重要的三件事?`）。

### 3. 回顾浮窗内快捷键

| 按键 | 作用 |
| :--- | :--- |
| `n` / `]]` | 下一步 |
| `p` / `[[` | 上一步 |
| `<CR>` | 跳转到该条目（自动暂停回顾），或回答光标下的反思问题 |
| `r` | Refile 移动到目标文件 / 标题 |
| `s` / `S` | 设置 Scheduled（计划时间）/ Deadline（截止时间） |
| `t` | 切换 TODO 状态 |
| `d` | 删除当前条目（操作前会先询问确认） |
| `x` | 跳过该条目并把光标移到下一条 |
| `i` | 回答光标下的反思问题 |
| `R` | 重新收集并刷新当前步骤的条目 |
| `F` | 完成回顾，按周日期树写入 `~/org/review.org` |
| `q` / `<Esc>` | 暂停回顾（进度自动保存在 `stdpath("data")/org/review.json`，重启 Neovim 后仍可恢复） |

### 4. 实用提示

* 在回顾浮窗中对条目做的修改（移动、改期、改状态、删除）会**立即写回**原 `.org` 文件。
* 如果 `someday.org` 里的条目没有单独打 `:someday:` 标签，可以在该文件顶部加上 `#+FILETAGS: :someday:`，这样 `someday` 步骤就能自动把它们收集出来。

---

## 二、番茄钟（`pomodoro`）

### 1. 快捷键与命令

| 快捷键 | 命令 | 作用 |
| :--- | :--- | :--- |
| `<Space>ozs` | `:Org pomodoro` / `:Org pomodoro start` | 在当前标题上开始番茄钟（自动 clock in） |
| `<Space>ozp` | `:Org pomodoro pause` / `resume` | 暂停或继续（暂停时同步停止计时） |
| `<Space>ozx` | `:Org pomodoro stop` | 终止本次会话（当前未完成的番茄不计数） |
| `<Space>ozn` | `:Org pomodoro skip` | 跳过当前阶段（跳过工作不计数；跳过休息会立即开始下一个番茄） |
| `<Space>ozi` | `:Org pomodoro status` | 显示当前阶段的剩余时间 |

### 2. 当前节奏配置说明

* **专注与休息节奏**：工作 `25` 分钟 → 结束后自动 clock out，且该标题的 `:POMODOROS:` 属性加 1 → 自动进入休息（短休 `5` 分钟；每完成 `4` 个番茄切换为长休 `15` 分钟）。
* **手动开启下一轮**：已开启 `auto_start_work = false`。休息结束时会通过桌面通知（`notify-send`）提醒你，等你手动按 `<Space>ozs` 再开始下一个番茄，避免意外打断。
* **跨会话持久化**：运行中的番茄状态保存在 `stdpath("state")/org/pomodoro.json`，重启 Neovim 后会自动续上。

### 3. 临时调节番茄时长（自定义命令）

由 `~/.config/nvim/lua/config/org_pomo.lua` 提供（支持 `:Org Pomo`、`:Org pomo` 与 `:OrgPomo` 三种等价写法）：

| 命令 | 作用 |
| :--- | :--- |
| `:Org Pomo 45` | 将当前 Neovim 会话的工作时长临时设为 `45` 分钟（短休保持不变），随后按 `<Space>ozs` 生效 |
| `:Org Pomo 45 start` | 设为 `45` 分钟并在当前标题上**立即开始**番茄钟 |
| `:Org Pomo 50 10` | 同时将工作设为 `50` 分钟、短休设为 `10` 分钟（末尾也可附加 `start`） |
| `:Org Pomo` | 查看当前工作 / 短休 / 长休时长 |
| `:Org Pomo reset` | 恢复为默认时长（`25` 分钟工作 / `5` 分钟短休） |

* 临时调整仅作用于当前 Neovim 会话，**不会中途改变正在运行中的这一轮**，从下一轮开始（或带 `start` 立即开启）生效。
* 如需永久修改默认时长，请直接调整 `~/.config/nvim/lua/plugins/org.lua` 中 `extensions.pomodoro` 的 `work` / `short_break` / `long_break`。

### 4. 状态栏显示（可选）

* 当前 `lualine-transparent.lua` 还没有把番茄钟组件挂进 lualine。
* 如果希望在底部状态栏实时看到 `🍅 24:13 (1)`，可以在 lualine 配置的 `lualine_x` 中插入：
  ```lua
  function()
    return require("org.extensions.pomodoro").statusline()
  end
  ```
  同时建议在 `org.lua` 中设置 `pomodoro.statusline = false`，避免和 `require("org").statusline()` 重复显示。

---

## 三、热力图（`heatmap`）

### 1. 启动方式

* `<Space>oVh` 或 `:Org heatmap`：默认打开 `clock`（每日计时分钟数）的浮窗热力图。
* **带参数过滤**：
  * `:Org heatmap closed`：只看每日完成（关闭）的任务数
  * `:Org heatmap habit`：只看习惯打卡记录
  * `:Org heatmap clock work`：只统计带 `:work:` 标签的计时
  * `:Org heatmap clock ~/org/gtd.org`：只统计指定文件的数据

### 2. 三种统计维度

* **`clock`**：每日计时分钟数（读取 `CLOCK:` 行，跨午夜的计时会自动拆分到两天）。
* **`closed`**：每日关闭的任务数量（读取 `CLOSED` 时间戳与 `DONE` 状态日志）。
* **`habit`**：带有 `:STYLE: habit` 属性的习惯条目每日完成记录。

### 3. 热力图内快捷键

| 按键 | 作用 |
| :--- | :--- |
| `<Tab>` | 在 `clock` / `closed` / `habit` 三种维度间切换 |
| `h` / `l` | 向左 / 向右移动（上一周 / 下一周） |
| `k` / `j` | 向上 / 向下移动（上一天 / 下一天，底部实时显示当天汇总与主要条目） |
| `<CR>` | 打开选中日期的 Agenda 视图 |
| `r` | 刷新统计数据 |
| `q` / `<Esc>` | 关闭热力图 |

### 4. 当前配置说明

* `source = "agenda"` 覆盖 `~/org/**/*.org` 下的全部 org 文件；`weeks = 0` 会根据当前窗口宽度自动调整显示的周数（最多 53 周）。
* 当前颜色深浅分档设置了 `thresholds = { 30, 60, 120, 240 }`（单位：分钟），主要针对 `clock` 视图；如果平时主要看 `closed` 或 `habit`，可将该项改为 `nil`，让其自动按四分位数分档。

---

## 四、三者如何联动形成闭环

1. **随手捕获**：平时遇到想法或任务，按 `<Space>oc` 快速记入 `refile.org`。
2. **番茄执行**：推进任务时，把光标放在标题上按 `<Space>ozs` 开启番茄钟，自动记录 `CLOCK:` 工时并累加 `POMODOROS` 次数。
3. **每日反馈**：随时按 `<Space>oVh` 打开热力图，直观查看每日投入趋势与连续打卡天数。
4. **每周复盘**：每周日按 `<Space>oW` 走一遍周回顾流程，清空收件箱、处理过期/等待项、复盘本周工时，最终将总结写入 `~/org/review.org`。
