---
tags:
  - moc
  - home
---
# 🏠 知识库主页

> 遵循 [[笔记管理]] 的 **P.A.R.A** 架构：新笔记默认进入 `00 Inbox`，定期整理归位。

## 📥 00 Inbox（待整理收件箱）

```base
filters:
  and:
    - file.inFolder("00 Inbox")
    - 'file.ext == "md"'
formulas:
  updated: 'file.mtime.format("YYYY-MM-DD HH:mm")'
properties:
  file.name:
    displayName: "笔记"
  formula.updated:
    displayName: "修改时间"
  file.tags:
    displayName: "标签"
views:
  - type: table
    name: "待整理收件箱"
    sort:
      - property: file.mtime
        direction: DESC
    order:
      - file.name
      - formula.updated
      - file.tags
```

## 🚀 10 Projects（进行中的项目）

- 总览：[[doing]]
- **Rust Hecto 编辑器**：[[chapter3]] · [[chapter4-view]] · [[set_panic]] · [[设计panic处理]] · [[抽象中间层]]
- **Rust 车票系统**：[[rust 车票系统]]
- **Java / 苍穹外卖**：[[sky_take_out]] · [[苍穹外卖-day02-全局异常与MyBatis]] · [[Ioc原理]] · [[maven]] · [[springboot约定优于配置]] · [[注释与注解亦有区别]]

## 🧭 20 Areas（长期领域 MOC）

- [[算法竞赛 MOC]] — 比赛题解、知识点、方法论与刷题待办
- [[Linux与工具 MOC]] — Arch/Hyprland 系统排错、Shell、Neovim、Docker 与环境配置
- [[计算机与开发 MOC]] — Rust、后端网络、数据库、计组与 CPU 课程实践
- [[个人与日常 MOC]] — 备忘录、常用账号信息与个人复盘

## 📚 30 Resources（资源与沉淀）

- [[阅读与随笔 MOC]]（数据库视图：[[书影音与随笔库.base]]）— 书影音评、摘录与个人随笔
- [[Prompts MOC]] — AI 提示词与工作流方法
- 系统规范与文档：[[笔记管理]] · [[Dataview使用说明]] · [[fd使用说明]] · [[anki-connect]]

## 🗄️ 40 Archive（归档与日常）

- 日记索引：[[日记索引.base]]（位于 `40 Archive/daily/`，由 Daily Notes / Calendar 插件维护）
- 模板目录：`40 Archive/template/`（[[Daily]] · [[Problem]]）
- 历史归档：`40 Archive/Archive_2026_1_22/`、`40 Archive/legacy/`

---

## 🕒 最近修改的笔记

```base
filters:
  and:
    - 'file.ext == "md"'
    - 'file.path != this.file.path'
    - not:
        - file.inFolder("40 Archive/Archive_2026_1_22")
    - not:
        - file.inFolder("40 Archive/legacy")
formulas:
  updated: 'file.mtime.format("YYYY-MM-DD HH:mm")'
properties:
  file.name:
    displayName: "笔记"
  file.folder:
    displayName: "目录"
  formula.updated:
    displayName: "修改时间"
views:
  - type: table
    name: "最近修改"
    limit: 15
    sort:
      - property: file.mtime
        direction: DESC
    order:
      - file.name
      - file.folder
      - formula.updated
```
