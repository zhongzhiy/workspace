# Termux 效率工作流与 Org 联动指南

本指南记录已为你部署好的手机 Termux 自动化工具链（全部由 `chezmoi` 管理，且已通过 `.chezmoiignore` 与两台 Omarchy 电脑隔离，互不干扰）。

---

## 一、目录与工具总览

| 用途 | 手机端生效路径 | Chezmoi 源码路径 | 说明 |
|---|---|---|---|
| 一键分享剪藏 | `~/bin/termux-url-opener` & `~/bin/termux-file-editor` | `bin/executable_termux-*` | 分享链接或文本/文件到 Termux 自动写入 `~/org/refile.org`（`.org` 直接用 `nvim` 打开） |
| 原生弹窗快记 | `~/.local/bin/termux-capture` | `dot_local/bin/executable_termux-capture` | 调用 `termux-dialog` 弹窗输入并写入 `~/org/refile.org` |
| Workspace Git 同步 | `~/.local/bin/termux-orgsync` | `dot_local/bin/executable_termux-orgsync` | 带锁、自动 commit + rebase + push |
| 桌面通知兼容层 | `~/.local/bin/notify-send` | `dot_local/bin/executable_notify-send` | 对接 `termux-notification`，让 `org.nvim` 番茄钟发安卓通知 |
| 桌面小组件脚本 | `~/.shortcuts/` 与 `~/.shortcuts/tasks/` | `dot_shortcuts/` | 供 **Termux:Widget** 一键调用 |
| 开机自启脚本 | `~/.termux/boot/start-services.sh` | `dot_termux/boot/executable_start-services.sh` | 供 **Termux:Boot** 开机拉起 `sshd`、`crond` |
| 蓝牙按键栏守护 | `~/.local/bin/termux-ek` | `dot_local/bin/executable_termux-ek` | 连蓝牙/USB 键盘 2 秒内自动隐藏触屏按键栏 |
| Termux 专属 Bash | `~/.config/bash/termux.bash` | `dot_config/bash/termux.bash` | `ble.sh` + `starship` + `zoxide` + `fzf` + `ox` 等函数 |

---

## 二、全系统「一键分享 → 写入 `~/org/refile.org`」

### 1. 怎么用
1. 在浏览器、微信、Telegram、知乎等任意 App 中点 **分享** → 选择 **Termux**。
2. Termux 会按分享内容类型自动分发给两个入口（均无需终端交互）：
   - **纯链接（`http://` / `https://`）** → `~/bin/termux-url-opener`：自动尝试抓取网页 `<title>`（3 秒超时兜底），格式化为：
     ```org
     * TODO [[https://example.com][网页标题]] :CLIP:
     [2026-12-23 Wed 01:45]
     ```
   - **纯文本摘录或文件** → `~/bin/termux-file-editor`：
     - 普通文本/多行摘录自动转发给剪藏脚本，首行作为标题，正文放进引用块：
       ```org
       * TODO 摘录首行... :CLIP:
       [2026-12-23 Wed 01:45]

       #+begin_quote
       完整摘录内容
       #+end_quote
       ```
     - 若分享的是 `.org` 文件，直接用 `nvim` 打开；若分享图片/PDF 等二进制文件，则自动在 `refile.org` 记录一条 `[[file:...]]` 链接。
3. 写入完成后自动弹出安卓系统通知 **「Org 已剪藏」**。

### 2. 如何自定义格式
直接编辑 `~/bin/termux-url-opener`（改完如需同步回仓库记得执行 `chezmoi re-add ~/bin/termux-url-opener`）。

---

## 三、桌面小组件（Termux:Widget）

### 1. 安装前置要求
- 请从 **F-Droid** 安装 **Termux:Widget**（⚠️ 必须与 Termux 本体来自同一签名源，即都用 F-Droid 版，否则小组件会报签名权限错误）。
- `~/.termux/termux.properties` 中必须开启 `allow-external-apps = true`（已通过 `termux.properties.base` 自动配置好）。

### 2. 已预置的 4 个小组件
在手机桌面添加 **Termux:Widget** 小组件（列表或单按钮快捷方式），即可直接使用：

| 小组件名称 | 位置 | 运行方式 | 作用 |
|---|---|---|---|
| `Quick-Capture` | `~/.shortcuts/tasks/Quick-Capture` | 后台静默（不弹窗终端） | 弹原生安卓输入框，填完直接写入 `~/org/refile.org` |
| `Org-Sync` | `~/.shortcuts/tasks/Org-Sync` | 后台静默 | 提交并拉取/推送 `workspace` Git 仓库，弹通知提示结果 |
| `Toggle-SSHD` | `~/.shortcuts/tasks/Toggle-SSHD` | 后台静默 | 一键开启或关闭 `sshd`（8022 端口）并弹 Toast 提示 |
| `Open-Org` | `~/.shortcuts/Open-Org` | 前台打开终端 | 直接切到 `~/org` 并用 `nvim` 打开 `gtd.org` |

> **目录规律**：
> - 放在 `~/.shortcuts/` 根目录的脚本 → 点击会弹出 Termux 终端窗口运行；
> - 放在 `~/.shortcuts/tasks/` 子目录的脚本 → 点击在后台静默运行，适合配合 `termux-dialog` / `termux-toast` / `termux-notification`。

---

## 四、`termux-api` 硬件联动与 Neovim 番茄钟通知

### 1. `org.nvim` 番茄钟通知已打通
已配置好 `~/.local/bin/notify-send` 兼容层，并在 `~/.config/nvim/lua/plugins/org.lua` 中启用 `system_notification`。
当你在手机 Neovim 里使用 `org.nvim` 的番茄钟结束工作/休息阶段时，会自动通过 `termux-notification` 发送原生安卓系统通知。

### 2. 常用 `termux-api` 命令速查
```bash
# 1) 弹窗输入并保存内容（Quick Capture 底层就是它）
termux-dialog text -t "标题" -i "提示占位符"

# 2) 发送原生安卓通知
termux-notification --id my-id -t "番茄结束" -c "休息 5 分钟"

# 3) 屏幕底部轻提示
termux-toast "同步完成"

# 4) 用安卓默认 App 打开文件或链接（例如打开 PDF/图片）
termux-open ~/org/example.pdf
termux-open https://orgmode.org

# 5) 呼出安卓系统分享面板分享文件
termux-share -a send ~/org/gtd.org

# 6) 读写系统剪贴板（已自动接入手机 Neovim 的 +/* 寄存器）
termux-clipboard-set "hello"
termux-clipboard-get

# 7) 查看电池状态 / 语音播报
termux-battery-status
termux-tts-speak "Pomodoro finished"
```

---

## 五、后台常驻服务与定时同步（`termux-services` + `cronie` + `Termux:Boot`）

### 1. 已启用的服务与定时任务
- **已启用自启服务**：`sshd`（8022 端口）和 `crond`（定时任务守护进程）。
  - 每次正常打开 Termux App 时，`/data/data/com.termux/files/usr/etc/profile.d/start-services.sh` 会自动拉起 `service-daemon` 并启动所有已启用的服务。
- **已配置的每小时定时同步**：
  ```cron
  0 * * * * /data/data/com.termux/files/home/.local/bin/termux-orgsync >/data/data/com.termux/files/usr/tmp/termux-orgsync.log 2>&1
  ```
  *(只在出错或冲突时弹通知，平时静默同步。)*

### 2. 配合 Termux:Boot 实现开机自启
1. 从 **F-Droid** 安装 **Termux:Boot**。
2. 安装后**手动点开一次 Termux:Boot App**（否则系统不会给它注册开机广播）。
3. 在手机系统设置里将 **Termux**、**Termux:API**、**Termux:Boot**、**Termux:Widget** 的电池优化全部设为 **「无限制」**，并允许自启动。
4. 开机后 `~/.termux/boot/start-services.sh` 会自动运行，拉起 `sshd` 和 `crond`。

### 3. 服务与 Cron 管理速查
```bash
# 查看所有服务状态
sv status $PREFIX/var/service/*

# 临时启停 / 开关开机自启
sv up sshd
sv down sshd
sv-enable sshd
sv-disable sshd

# 查看或编辑定时任务
crontab -l
crontab -e

# 查看定时同步日志
cat $PREFIX/tmp/termux-orgsync.log
```

---

## 六、日常常用命令 & 避坑清单

### 1. 常用命令
- `org`：跳转到 `~/org`
- `orgsync`：立即同步 `workspace` 仓库并弹通知
- `cap`（或 `cap -m`）：弹窗快速记录一条 TODO（`-m` 多行模式）
- `ek`：手动切换触屏按键栏（平时接蓝牙键盘 2 秒自动隐藏）
- `ox`：启动 `termux-x11` + `XFCE4` 桌面，退出桌面自动清理进程和锁文件
- `brc`：编辑手机专属 Bash 配置（`~/.config/bash/termux.bash`）
- `chezmoi update`：从 GitHub 拉取最新三端配置
- `mus+ + Q/K` 隐藏显示按键栏
- `mus+ + E` `ESC`

### 2. 避坑提醒
1. **手机专属 Shell 配置写在 `~/.config/bash/termux.bash`**，不要写在 `~/.bashrc` 末尾（`~/.bashrc` 在手机上读完头部就会跳进 `termux.bash` 并 `return`）。
2. **绝不要用 `sudo` / `tsu` 跑 `pkg`、`chezmoi` 或手动启动 `sshd`**：
   - 会破坏文件的用户属主和 Android SELinux 标签（`u:object_r:app_data_file:s0:c179,c257,c512,c768`），导致 `dpkg` 权限报错或 `nvim --embed` 异常。
3. **如遇冲突或同步失败**：`termux-orgsync` 会在检测到 Git 冲突时自动 `git rebase --abort` 回滚保护数据并弹通知，之后进 `~/storage/shared/Documents/workspace` 手动处理即可。
