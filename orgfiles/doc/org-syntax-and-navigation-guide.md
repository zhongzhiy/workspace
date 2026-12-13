# 📘 org.nvim `#+` 注解、快速移动与稀疏树指南

本文档汇总 `org.nvim` 中 **`#+` 文件指令与附属注解**、**标题与子树快速移动**以及**稀疏树（Sparse Tree）**的常用写法与操作。

> [!NOTE]
> LazyVim 默认 `<Leader>` 为 `Space`，`org.nvim` 默认前缀 `<prefix>` 为 `<Leader>o`（即 `<Space>o`）。

---

## 一、`#+` 指令与注解速查

在 Org-mode 中，`#+` 开头不是普通注释（普通注释为 `# ` 空格开头），而是**文件级指令、元素附属标记或块语法**，且**大小写不敏感**（`#+TITLE:` 与 `#+title:` 等效）。

### 1. 日常最常用的文件级设置（放在文件顶部）

| 指令 | 作用 | 常用示例 |
| :--- | :--- | :--- |
| `#+TITLE:` / `#+AUTHOR:` / `#+DATE:` | 文档元数据（导出 HTML/PDF/Markdown 时生效） | `#+TITLE: 系统设计笔记` |
| `#+FILETAGS:` | **整文件继承标签**，文件内所有标题自动带上这些标签 | `#+FILETAGS: :someday:`（让 `someday.org` 被 `review` 自动扫到） |
| `#+CATEGORY:` | 覆盖本文件在 Agenda 左侧显示的分类名（默认是文件名） | `#+CATEGORY: 学习` |
| `#+STARTUP:` | 控制**打开文件时的默认外观与行为**（可空格拼接多个词） | `#+STARTUP: content indent inlineimages` |
| `#+PROPERTY:` | 给**整文件**设默认属性（`名称+` 表示追加） | `#+PROPERTY: Effort_ALL 0:15 0:30 1:00 2:00`<br>`#+PROPERTY: header-args:python :results output` |
| `#+COLUMNS:` | 定义本文件的 Column View（`<Space>oC`）列格式 | `#+COLUMNS: %30ITEM %TODO %Effort{:} %CLOCKSUM` |
| `#+ARCHIVE:` | 单独指定本文件的归档目标 | `#+ARCHIVE: %s_archive::` |
| `#+TODO:` / `#+SEQ_TODO:` | 仅对本文件覆盖 TODO 状态序列（会替换 `org.lua` 全局设置） | `#+TODO: TODO NEXT \| DONE` |
| `#+TAGS:` | 为本文件定义标签与快捷键 | `#+TAGS: work(w) home(h)` |
| `#+PRIORITIES:` | 覆盖本文件的优先级范围（最高 / 最低 / 默认） | `#+PRIORITIES: A E C` |

#### `#+STARTUP:` 常用关键词速览

* **展开层级**：`overview`（仅一级标题）、`content`（所有标题）、`showall`（全部展开）、`show2levels`..`show5levels`、`nofold`
* **显示效果**：`indent`（视觉缩进）、`hidestars`（隐藏多余星号）、`inlineimages`（自动内联预览图片）、`latexpreview`（自动预览 LaTeX）、`num`（标题自动编号）
* **日志行为**：`logdone` / `lognotedone` / `nologdone`、`logdrawer`

### 2. 附属关键字（紧贴在某个元素正上方生效）

这类 `#+` 只管**紧挨着它下面的那一个元素**（表格、代码块、图片或列表），光标放它上面按 `<C-c><C-c>` 会直接作用于下方元素：

| 指令 | 作用 | 示例 |
| :--- | :--- | :--- |
| `#+NAME:` | 给表格、代码块、图片起名，供链接跳转 `[[名字]]`、表格 `remote()`、Babel `:var` 或 `#+CALL:` 引用 | `#+NAME: budget_tbl` |
| `#+CAPTION:` | 给图片、表格、代码块加图注 / 标题 | `#+CAPTION: 系统架构图` |
| `#+ATTR_ORG:` / `#+ATTR_HTML:` / `#+ATTR_LATEX:` | 附加显示或导出属性（如图片宽度） | `#+ATTR_ORG: :width 400`<br>`#+ATTR_HTML: :width 600px` |
| `#+RESULTS:` | 代码块运行后自动生成的结果区域（无需手写） | `#+RESULTS:` |
| `#+TBLFM:` | 写在表格**正下方**的公式，按 `<C-c><C-c>` 重算 | `#+TBLFM: $3=$1*$2` |

### 3. 块结构与动态块（`#+begin_...` / `#+end_...`）

* **代码块**：`#+begin_src mermaid` ... `#+end_src`（按 `<C-c><C-c>` 执行）
* **引用 / 原样文本 / 多行注释 / 居中**：`#+begin_quote`、`#+begin_example`、`#+begin_comment`、`#+begin_center`
* **动态块**（如自动汇总工时表）：
  ```org
  #+BEGIN: clocktable :scope file :maxlevel 2
  #+END:
  ```
  光标放在 `#+BEGIN:` 行按 `<C-c><C-c>`，会自动生成 / 刷新表格内容。

### 4. 进阶指令（复用、链接缩写与导出）

| 指令 | 作用 | 示例 |
| :--- | :--- | :--- |
| `#+SETUPFILE:` | 复用外部共享文件里的所有 `#+` 设置（不引入正文） | `#+SETUPFILE: "~/org/common.org"` |
| `#+LINK:` | 定义链接缩写，之后写 `[[gh:user/repo]]` 即可跳转 | `#+LINK: gh https://github.com/%s` |
| `#+CALL:` | 调用已命名的 Babel 代码块（按 `<C-c><C-c>` 运行） | `#+CALL: calc(x=10)` |
| `#+OPTIONS:` | 控制导出选项（目录深度、章节编号、上下标规则等） | `#+OPTIONS: toc:2 num:nil ^:{}` |
| `#+INCLUDE:` | 导出时把另一个文件或代码段嵌入当前文档 | `#+INCLUDE: "./sub.org"` |
| `#+MACRO:` | 定义导出宏，正文中写 `{{{ver}}}` 自动替换 | `#+MACRO: ver 2.0` |
| `#+CONSTANTS:` | 给表格公式定义常量 | `#+CONSTANTS: tax=0.16` |

### 5. 操作要点

1. **典型文件头模板**（放在 `.org` 文件最顶部）：
   ```org
   #+TITLE: 我的项目笔记
   #+CATEGORY: 项目
   #+FILETAGS: :project:
   #+STARTUP: content indent inlineimages
   #+PROPERTY: Effort_ALL 0:15 0:30 1:00 2:00
   ```
2. **改完立即生效**：编辑完任何文件级 `#+` 行后，把光标留在那一行按 **`<C-c><C-c>`** 就会刷新当前缓冲区配置（不需要重启 Neovim；新加的 `#+STARTUP:` 折叠级别需按 `16<Tab>` 或重开文件生效）。
3. **语法体检**：不确定写法是否正确时执行 `:Org lint`，孤立的 `#+NAME:`、写错的 `#+SETUPFILE:` 路径等都会被直接标出。

---

## 二、标题与子树快速移动（默认前缀 `<Space>o`）

### 1. 光标快速跳转

#### 相对跳转（本文件内）

| Vim 风格键 | Emacs 风格键 | 作用 |
| :--- | :--- | :--- |
| `]]` / `[[` | `<C-c><C-n>` / `<C-c><C-p>` | 跳到**下一个 / 上一个**标题（任意层级） |
| `][` / `[]` | `<C-c><C-f>` / `<C-c><C-b>` | 跳到**下一个 / 上一个同级**兄弟标题（直接跨过子标题） |
| `g{` | `<C-c><C-u>` | 向上跳到**父级标题** |

#### 搜索直达（一步到位）

| 快捷键 | 作用 |
| :--- | :--- |
| `<Space>o.`（或 `<C-c><C-j>`） | **本文件**大纲交互跳转（`org-goto`） |
| `<Space>og` | **全局**跨所有 `agenda_files` 模糊搜索并直达任意标题 |
| `gO` | 在底部列出本文件全部标题目录（Location List） |
| `<Space>o/` | 稀疏树（Sparse Tree），按正则/标签只展开命中的分支 |
| `<Space>oxj` | 直接跳到当前正在计时（Clock in）的标题 |

> 跳过去之后想回原位，使用 Vim 自带的 `<C-o>`（回退）/ `<C-i>`（前进）。

### 2. 移动与调整子树本身

| 快捷键 | 作用 |
| :--- | :--- |
| `<M-k>` / `<M-j>`（或 `<Space>oK` / `<Space>oJ`） | 将**整棵子树**在同级中**上移 / 下移**（`Alt+k/j` 或 `Alt+↑/↓`） |
| `<<` / `>>`（或 `<M-h>` / `<M-l>`） | **单个标题**升级 / 降级（减/加 `*`） |
| `<s` / `>s`（或 `<M-H>` / `<M-L>`） | **整棵子树**（含全部子标题）整体升级 / 降级 |
| `<Space>ohd` / `<Space>ohy` / `<Space>ohp` | 剪切 / 复制 / 粘贴整棵子树（粘贴会自动适配目标层级） |
| `<Space>or` / `<Space>oR` | **Refile** 跨位置或跨文件移动（大写 `R` 为复制）整棵子树 |

> 小技巧：先按 `<S-Tab>` 全局折叠到只剩标题，再用 `][` / `[]` 浏览或 `<M-j>` / `<M-k>` 拖拽整块子树最顺手。

---

## 三、稀疏树（Sparse Tree）使用指南

**稀疏树（Sparse Tree）** 用于在**当前 `.org` 文件内**原地聚焦过滤：把无关分支全部折叠隐藏，只展开并高亮命中的条目及其上级标题路径，方便在长文档中就地筛选与编辑（区别于跨所有 `agenda_files` 汇总成新窗口的 Agenda）。

### 1. 打开菜单：`<Space>o/`（或 `<C-c>/`）

在弹出的菜单中按对应单键选择过滤条件：

| 按键 | 过滤方式 | 常见输入示例 |
| :--- | :--- | :--- |
| `/` 或 `r` | 正则搜索（标题与正文） | `nginx`、`TODO.*项目` |
| `t` | 所有未完成 TODO | 无需输入，直接展开 `TODO`/`NEXT`/`WAITING`/`HOLD` |
| `T` | 指定 TODO 关键字 | `NEXT` 或 `WAITING\|HOLD`（可用 `\|` 选多个） |
| `m` | 标签 / 属性表达式匹配 | `+work-someday`、`CATEGORY="学习"+PRIORITY="A"` |
| `M` | 同 `m`，但只保留未完成 TODO | 只看符合条件的待办 |
| `p` | 按单个属性值匹配 | `STYLE=habit`、`CATEGORY=工作` |
| `d` | 已过期或即将到期的 Deadline | 先按数字再触发（如 `7<Space>o/` → `d`）可指定提前天数 |
| `b` / `a` / `D` | 按日期过滤（早于 / 晚于 / 区间） | 配合 `c` 切换统计的日期类型（Scheduled/Deadline/Closed/所有时间戳等） |
| `C` | 清除当前高亮 | — |

### 2. 命中结果跳转与清除恢复

* **结果跳转**：生成稀疏树时，命中位置会自动写入 Neovim 的 Location List：
  * **`]l` / `[l`**（或 `:lnext` / `:lprev`）：跳到下一条 / 上一条命中项
  * **`:lopen`**：在底部弹出所有命中结果列表
* **清除高亮**：按 **`<C-c><C-c>`**（或在 `<Space>o/` 菜单里按 `C`）；正则搜索的高亮在开始编辑文本时也会自动清掉。
* **恢复折叠**：按 **`<S-Tab>`** 切回全局大纲或全部展开。

### 3. 实时预览直达命令

不走菜单时，以下两条命令在**输入过程中就会实时高亮预览**，按回车后自动折叠：

* `:Org occur <regexp>` — 正则稀疏树（同菜单中的 `/`）
* `:Org tags_sparse_tree <match>`（或按 `<C-c>\`）— 标签 / 属性稀疏树（同菜单中的 `m`）
