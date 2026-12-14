# 🕸️ org.nvim 双链笔记（`org-roam`）使用指南

本文档介绍在当前 `org.nvim` 中启用的 **`roam`（org-roam v2 兼容双链卡片盒）** 扩展的目录设计、日常用法、快捷键与注意事项。

> [!NOTE]
> LazyVim 默认 `<Leader>` 为 `Space`，`org.nvim` 默认前缀 `<prefix>` 为 `<Leader>o`（即 `<Space>o`）。

---

## 一、核心定位与 3 个基础概念

`roam` 是一套基于纯文本 `.org` + JSON 索引（无需 SQLite）的双链知识库，文件格式与 Emacs `org-roam v2` 完全兼容：

1. **什么是节点（Node）**
   * 在 `roam.directory`（当前为 `~/org/roam`）目录下，**只要带有 `:ID:` 属性的 `.org` 文件或标题**就是一个节点。
   * 标题取自 `#+title`（文件节点）或标题文本；没有 `:ID:` 的普通子标题不作为独立节点。
2. **双链如何建立**
   * 节点间通过 **`[[id:...][标题]]`** 互连，日后重命名文件或修改标题都不会断链。
   * 也可以手写 **`[[roam:某标题]]`**，保存或跳转时会自动替换为标准的 `[[id:...]]` 链接。
3. **3 个专用属性**（写在 `:PROPERTIES:` 抽屉内）
   * `ROAM_ALIASES`：别名（含空格需加引号，例如 `TCP "传输控制协议"`），搜别名也能命中该节点。
   * `ROAM_REFS`：关联网页 URL 或文献引用键（如 `https://...`、`@key`、`[cite:@key]`）。
   * `ROAM_EXCLUDE`：设为任意值（如 `t`）即可将该文件或标题排除出索引。

---

## 二、目录与 Agenda 分离设计（为什么这样配）

* **统一放在 `~/org/roam/`**：由于 `~/org` 软链接到 `~/Documents/workspace/orgfiles`，卡片笔记既能直接在 `org/` 目录下统一浏览管理，也能随着 `~/Documents/workspace` 一起用 Git 备份。
* **手机端互不干扰**：若启用了 `org-filters.txt` 的 Dropbox 同步（仅同步根目录 `*.org` 与 `journal/*.org`），`roam/` 下的海量小卡片不会刷屏手机 Orgzly。
* **`agenda_files` 已精准收紧**：`org.lua` 中将 `agenda_files` 设为 `{ "~/org/*.org", "~/org/journal/*.org" }`，避免把 `roam/` 卡片和 `doc/` 文档误扫进 GTD Agenda、周回顾（`review`）和热力图（`heatmap`）。
  * 如果偶尔想把某一张 Roam 卡片上的 TODO 临时纳入 Agenda，打开该卡片按 **`<C-c>[`**（`agenda_file_to_front`）即可。

---

## 三、日常快捷键速查（前缀 `<Space>om`）

> 因为 `<Space>or` 已被 `refile` 占用，`roam` 快捷键统一放在 **`<Space>om`** 下。

### 1. 最常用的 4 个操作

| 快捷键 | 命令 | 作用 |
| :--- | :--- | :--- |
| **`<Space>omf`** | `:Org roam_node_find [标题]` | **查找或新建节点**：按标题/别名模糊搜索；无匹配直接回车新建（有匹配时按 `<M-CR>` 强制以输入名新建） |
| **`<Space>omi`** | `:Org roam_node_insert` | **插入双链**：在光标处插入 `[[id:...][标题]]`（不存在则创建）；**Visual 选中文字后按它，直接把选中词转为双链** |
| **`<Space>oml`** | `:Org roam_buffer_toggle` | **开关反链侧边栏**：显示当前节点的 `backlinks`、`reflinks` 与 `unlinked` 未链接提及（`<CR>` 跳转、`r` 刷新、`<Esc>` 关闭） |
| **`<Space>omc`** | `:Org roam_capture` | 选择已有节点（或新建节点），用捕获模板往其中追加内容 |

### 2. 整理、拆卡与图谱（`.org` 缓冲区内）

| 快捷键 | 作用 |
| :--- | :--- |
| **`<Space>omx`** | **拆分卡片**：把光标下的整棵子树提取成独立的新节点文件（自动带标题、标签、属性） |
| **`<Space>omw`** | 把当前子树（或 Visual 选区）Refile 移动到另一个节点下 |
| **`<Space>oma`** | 为当前节点添加别名（`roam_alias_add`，移除用 `:Org roam_alias_remove`） |
| **`<Space>omt`** | 为当前节点添加标签（`roam_tag_add`：文件节点改 `#+filetags`，标题节点改标题标签） |
| **`<Space>omR`** | 为当前节点添加引用 URL / 文献键（`roam_ref_add`） |
| **`<Space>omr`** | 随机打开一张旧卡片（回顾灵感） |
| **`<Space>omg`** | 导出关系图谱 SVG（依赖 Graphviz `dot`；未装 `dot` 时只输出 `.dot` 文件到缓存目录） |

### 3. 索引维护与 Daily Notes 说明

* **索引同步**：保存 `.org` 文件时默认自动增量更新 JSON 索引（`update_on_save = true`）。若外部脚本或 `git pull` 批量改过卡片，可手动执行 **`:Org roam_db_sync force`** 强制重建索引。
* **内置 Daily Notes**：`roam` 自带 `<Space>omdt`（今天）/ `mdy` / `mdT` / `mdd` / `<Space>omj`，但**你已经启用了更完整的 `journal` 扩展（`<Space>oLj`）**，建议继续用 `<Space>oLj` 记日记，避免日记分散两处。

---

## 四、当前 `org.lua` 配置与差异提醒

当前 `~/.config/nvim/lua/plugins/org.lua` 中已启用配置：

```lua
roam = {
  directory = "~/org/roam",
  picker = "auto",
  sort = "mtime",
  display_olp = true,
  buffer = {
    position = "right",
    sections = { "backlinks", "reflinks", "unlinked" },
  },
},
```

### 与 Obsidian / Emacs `org-roam` 的 3 点差异
1. **没有输入 `[[` 时自动弹出的双链补全**：插入双链请统一按 **`<Space>omi`**。
2. **没有交互式网页图谱（`org-roam-ui`）**：关系图谱需依赖 Graphviz 生成静态 SVG。
3. **默认卡片命名**：新建节点文件名默认为 `%<%Y%m%d%H%M%S>-${slug}.org`（带时间戳前缀避免重名冲突）。
