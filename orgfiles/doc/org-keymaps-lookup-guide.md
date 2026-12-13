# 📘 Neovim / LazyVim / org.nvim 快捷键查询指南

本文档汇总在当前 Neovim（LazyVim + `org.nvim`）环境中，快速查找各层级快捷键的方法。

> [!NOTE]
> LazyVim 默认 `<Leader>` 为 `Space`，`org.nvim` 默认前缀 `<prefix>` 为 `<Leader>o`（即 `<Space>o`）。

---

## 一、查 Neovim 原生快捷键（Vim 内置）

| 方法 | 作用 |
| :--- | :--- |
| **`:h quickref`** | **最推荐**：一页纸速查表，涵盖日常移动、删除、搜索、窗口、寄存器、折叠等核心原生键 |
| **`:h index`** | **最全总表**：Neovim 所有模式（Normal / Insert / Visual / Command）的原生按键完整索引，打开后用 `/关键词` 搜索 |
| **`:h <按键>`** | 直接查看某个按键的官方说明，例如 `:h ctrl-w`、`:h g_`、`:h [`、`:h :s` |
| **`:h i_<C-r>` / `:h v_$` / `:h c_<C-f>`** | 按模式查键（前缀：`i_` 插入模式、`v_` 可视模式、`c_` 命令行模式） |

---

## 二、查 LazyVim 与所有已装插件的快捷键

| 方法 | 作用 |
| :--- | :--- |
| **`<Space>sk`** | **最快**：打开 Snacks 模糊搜索器，搜功能名或按键（如 `buffer`、`window`、`terminal`、`git`、`lsp`），回车可直接触发 |
| **按前缀停顿半秒（`which-key`）** | 弹出该前缀下的全部子菜单：<br>• `<Space>`（全部 LazyVim 与插件菜单）<br>• `g` / `z` / `[` / `]` / `"` / `'`（常用原生与编辑前缀） |
| **`<Space>?`** | 只查看**当前缓冲区**生效的局部快捷键 |
| **`:verbose nmap <按键>`** | 查某个键**具体被哪个文件、哪一行绑定**（排查键位冲突；`imap`/`vmap` 可查对应模式） |
| **`:nmap <Space>b`** | 列出所有以 `<Space>b` 开头的 Normal 模式映射（可换成任意前缀；不带参数 `:nmap` 列出全部） |
| **查看 LazyVim 核心源码** | 默认全局键定义在 `~/.local/share/nvim/lazy/LazyVim/lua/lazyvim/config/keymaps.lua` |
| **`<Space>sh` / `<Space>sC`** | 分别用于模糊搜索**全部帮助文档**与**全部可用命令** |

---

## 三、查 `org.nvim` 专属快捷键

| 方法 | 作用 |
| :--- | :--- |
| **`g?`** | 在 `.org` / Agenda / Capture 窗口内按 `g?`，弹出按功能分组的当前窗口快捷键速查浮窗 |
| **`<Space>o` 停顿** | 通过 `which-key` 查看所有 Org 前缀子菜单（如 `z` 番茄钟、`V` 视图、`x` 计时、`L` 日记） |
| **`:Org`（无参数回车）** | 打开动作选择器，直接搜功能名执行，不需要记按键 |
| **`:h org-keymaps`** | 打开 `org.nvim` 完整快捷键参考手册（可用 `/` 搜索） |
