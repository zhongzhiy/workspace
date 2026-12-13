---
title: Dataview 使用说明
date: 2026-11-22
tags:
  - obsidian
  - dataview
  - 工具
aliases:
  - Dataview 说明书
  - DQL 速查
---
# 📊 Dataview 使用说明

> 返回 [[Home]] · 参考 [[笔记管理]] · 原生数据库替代方案见 [[书影音与随笔库.base]]、[[日记索引.base]]

Dataview 是 Obsidian 最经典的查询插件，可以把整个笔记库当成数据库，用类似 SQL 的 **DQL（Dataview Query Language）** 或 **JavaScript（DataviewJS）** 动态生成列表、表格、任务清单和日历。

> [!info] 本库当前环境说明
> - **已安装版本**：Dataview `0.5.68`
> - **加载方式**：已在 `lazy-plugins` 中设为 `short`（打开 Obsidian 约 **5 秒**后加载完成，刚启动时查询块短暂显示为源码属于正常现象）
> - **默认开关**：DQL 与行内 DQL 默认可用；**DataviewJS 默认关闭**，如需使用请到 `设置 → 社区插件 → Dataview` 中打开 **Enable JavaScript Queries**

---

## 一、Dataview vs 原生 Bases 怎么选？

你本机的 Obsidian（1.15+）已开启原生核心插件 **Bases**，两者配合使用最省心：

| 场景 | 推荐工具 | 原因 |
| --- | --- | --- |
| 笔记清单、按目录/属性筛选、表头排序、看板拖卡 | **原生 Bases**（`.base` / ` ```base `） | 零插件延迟、支持直接在表格修改属性与拖卡移动文件 |
| 聚合全库 `- [ ]` 复选框任务 | **Dataview（`TASK`）** | 原生 Bases 不支持行级任务聚合 |
| `GROUP BY` 分组计数、统计汇总、`FLATTEN` 拆数组 | **Dataview（DQL）** | 聚合表达式更灵活 |
| 正文里嵌入动态数值（如字数、出链数） | **Dataview（行内查询）** | 支持 `` `= ...` `` 实时计算 |
| 自定义 HTML / 复杂跨笔记联动逻辑 | **DataviewJS** | 完整 JavaScript 能力 |

---

## 二、数据来源：如何在笔记里写字段？

Dataview 查询的是笔记的**元数据（Metadata）**，有 3 种来源：

### 1. YAML Frontmatter（推荐，且兼容原生 Bases）

写在笔记最顶部的 `---` 之间：

```yaml
---
title: 算法复盘
date: 2026-11-22
status: wip
rating: 5
tags:
  - 算法
  - review
---
```

### 2. 行内字段（Inline Fields）

直接写在正文任意位置，用双冒号 `::` 声明：

```markdown
独立一行：
难度:: Hard

嵌在句子里（阅读视图保留键名）：
这道题的 [考点:: 树状数组] 很巧妙。

嵌在句子里（阅读视图隐藏键名，只显示值）：
推荐指数：(rating:: 5)
```

### 3. 内置隐式字段（无需手写，每篇笔记自带）

| 字段 | 含义 | 示例值 / 类型 |
| --- | --- | --- |
| `file.name` | 文件名（不含 `.md`） | `"SG函数"` |
| `file.link` | 指向该笔记的双链 | `[[SG函数]]` |
| `file.folder` | 所在文件夹路径 | `"20 Areas/算法竞赛/知识点与题解"` |
| `file.path` | 相对库根的完整路径 | `"20 Areas/算法竞赛/知识点与题解/SG函数.md"` |
| `file.tags` | 标签列表（子标签会拆出父标签） | `["#随笔", "#算法"]` |
| `file.etags` | 精确标签列表（不拆子标签） | `["#知识点/DP"]` |
| `file.ctime` / `file.mtime` | 创建 / 修改时间（带时分秒） | DateTime |
| `file.cday` / `file.mday` | 创建 / 修改日期（仅年月日） | Date |
| `file.size` | 文件大小（字节） | Number |
| `file.tasks` | 笔记中所有 `- [ ]` / `- [x]` 任务 | List |
| `file.inlinks` / `file.outlinks` | 反向链接 / 出链列表 | List |

---

## 三、DQL 核心语法速查

DQL 查询写在语言标识为 `dataview` 的代码块中，语句顺序固定如下：

````markdown
```dataview
<视图类型> [字段1 AS "别名", 字段2]
FROM <数据源>
WHERE <过滤条件>
FLATTEN <拆解数组或定义临时变量>
GROUP BY <分组表达式>
SORT <排序字段> ASC|DESC
LIMIT <最大条数>
```
````

### 1. 四种视图类型

- **`LIST`**：极简列表。可写 `LIST`（只列链接）或 `LIST file.folder`（链接后附一个值）。
- **`TABLE`**：表格视图。默认第一列是 `File`（笔记链接）；加上 **`TABLE WITHOUT ID`** 可去掉默认第一列，完全自定义列。
- **`TASK`**：任务视图。自动抓取 `- [ ]` 与 `- [x]` 复选框，**在阅读视图中可以直接勾选完成并写回原笔记**！
- **`CALENDAR`**：按日期渲染成月历热力点，必须提供一个日期字段（如 `CALENDAR file.cday` 或 `CALENDAR date`）。

### 2. `FROM` 数据源写法

| 写法 | 含义 |
| --- | --- |
| `FROM "00 Inbox"` | 指定文件夹（含所有子文件夹） |
| `FROM #随笔` | 包含 `#随笔` 标签的笔记 |
| `FROM [[Home]]` | 所有**链接到** `[[Home]]` 的笔记（入链） |
| `FROM outgoing([[Home]])` | `[[Home]]` **链接出去**的所有笔记（出链） |
| `FROM "20 Areas" AND #Linux` | 同时满足目录与标签 |
| `FROM "20 Areas" OR "30 Resources"` | 两个目录合并 |
| `FROM "" AND -"40 Archive"` | 全库但**排除** `40 Archive` 目录 |

### 3. `WHERE` 常用条件与函数

| 表达式 | 作用 |
| --- | --- |
| `status = "wip"` / `status != "done"` | 等于 / 不等于（注意 DQL 判等用单个 `=`） |
| `rating >= 4 AND !completed` | 数值比较与逻辑非 `!` |
| `contains(file.folder, "Rust")` | 字符串或列表包含（区分大小写） |
| `icontains(file.name, "dp")` | 包含（忽略大小写） |
| `startswith(file.path, "20 Areas")` | 前缀匹配 |
| `regexmatch("^\\d{4}-\\d{2}-\\d{2}$", file.name)` | 正则匹配 |
| `file.mtime >= date(today) - dur(7 days)` | 最近 7 天内修改过 |
| `dateformat(file.mtime, "yyyy-MM-dd HH:mm")` | 格式化时间显示 |
| `default(status, "未设置")` | 空值兜底 |
| `choice(completed, "✅", "⏳")` | 三元条件表达式 |
| `length(file.outlinks)` | 计算列表长度 / 字符串长度 |

### 4. `GROUP BY` 与 `FLATTEN`

> [!warning] `GROUP BY` 新手最常踩的坑
> 使用 `GROUP BY` 后，每一行不再代表单篇笔记，而是代表一个**分组**：
> - `key`：当前分组的值（例如目录名、标签名）
> - `rows`：该分组下所有笔记的集合
> - 想取组内笔记的链接或字段，必须写 **`rows.file.link`**、**`rows.rating`**、**`length(rows)`**，不能再直接写 `file.link`！

`FLATTEN` 的两个高频用法：
1. **展开列表**：比如一篇笔记有多个标签，`FLATTEN file.etags AS tag` 会把每个标签拆成独立一行，方便后续按单个标签 `GROUP BY tag` 统计。
2. **定义临时变量**（避免重复写长表达式）：`FLATTEN split(file.folder, "/")[0] AS topFolder`。

---

## 四、针对本库的开箱即用示例

> [!tip] 使用方法
> 把下面任意示例的**内层** ` ```dataview ... ``` ` 代码块复制到你的笔记里，切换到**实时预览**或**阅读视图**即可生效。

### 示例 1：查看 `00 Inbox` 待整理列表

````markdown
```dataview
LIST
FROM "00 Inbox"
SORT file.mtime DESC
```
````

### 示例 2：检索所有随笔与番评（按修改时间倒序）

````markdown
```dataview
TABLE file.folder AS "分类", file.etags AS "标签", dateformat(file.mtime, "yyyy-MM-dd") AS "更新时间"
FROM #随笔 OR #番
SORT file.mtime DESC
```
````

### 示例 3：聚合全库未完成任务（排除历史归档）

````markdown
```dataview
TASK
FROM -"40 Archive/Archive_2026_1_22" AND -"40 Archive/legacy"
WHERE !completed
GROUP BY file.link
```
````

### 示例 4：统计各二级目录的笔记数量

````markdown
```dataview
TABLE WITHOUT ID
  key AS "目录",
  length(rows) AS "笔记数"
FROM "10 Projects" OR "20 Areas" OR "30 Resources"
GROUP BY file.folder
SORT length(rows) DESC
```
````

### 示例 5：查找「孤岛笔记」（既没被引用也没引用别人）

````markdown
```dataview
TABLE file.folder AS "目录", dateformat(file.mtime, "yyyy-MM-dd") AS "修改时间"
FROM "10 Projects" OR "20 Areas" OR "30 Resources"
WHERE length(file.inlinks) = 0 AND length(file.outlinks) = 0
SORT file.mtime DESC
```
````

### 示例 6：日历视图查看日记记录情况

````markdown
```dataview
CALENDAR date(file.name)
FROM "40 Archive/daily"
WHERE regexmatch("^\\d{4}-\\d{2}-\\d{2}$", file.name)
```
````

---

## 五、行内查询（Inline DQL）

在正文中用反引号加 `=`（默认前缀）即可动态插入单个计算结果：

- 当前文件名：`` `= this.file.name` ``
- 今天日期：`` `= date(today)` ``
- 当前笔记的出链数量：`` `= length(this.file.outlinks)` ``
- 引用另一篇笔记的属性：`` `= [[Home]].tags` ``

---

## 六、进阶：DataviewJS 简介

先在 `设置 → 社区插件 → Dataview` 开启 **Enable JavaScript Queries**，然后用 ` ```dataviewjs ` 代码块编写脚本。核心全局对象是 `dv`。

### 示例：统计本库核心目录的笔记总数

````markdown
```dataviewjs
const folders = ["00 Inbox", "10 Projects", "20 Areas", "30 Resources"];
const rows = folders.map(f => [f, dv.pages(`"${f}"`).length]);
dv.table(["PARA 目录", "笔记数量"], rows);
```
````

### 常用 `dv` API 速查

- `dv.pages(source)`：获取页面集合，支持 `.where()` / `.sort()` / `.groupBy()` / `.limit()`
- `dv.current()`：当前笔记对象（等价于 DQL 的 `this`）
- `dv.list(items)`：渲染无序列表
- `dv.table(headers, rows)`：渲染表格
- `dv.taskList(tasks, groupByFile)`：渲染可交互任务列表
- `dv.paragraph(text)` / `dv.header(level, text)`：输出段落和标题

---

## 七、常见问题排查

1. **打开笔记只看到代码、没有渲染结果**
   - 检查是否处于「源码模式」（需切换到实时预览或阅读视图）。
   - 因为开启了 `lazy-plugins`，刚打开 Obsidian 需等待约 **5 秒**插件加载完毕。
   - 检查代码块第一行是不是拼成了 ```` ```Dataview ````（必须小写 `dataview` 或 `dataviewjs`）。
2. **`WHERE` 判等报错或查不到结果**
   - DQL 里判断相等是**单等号 `=`**，不是 `==`；字符串必须加双引号 `"..."`。
   - 比较日期时请写成 `date(2026-11-22)` 或 `date(today)`，不要拿 Date 对象和普通字符串直接比。
3. **字段名带空格或中文导致解析异常**
   - YAML 属性名尽量用英文小写 + 下划线/短横线（如 `due_date`、`created_at`）。
   - 若字段名含空格，DQL 会自动把空格转成短横线（例如 `Due Date` 在 DQL 中写 `due-date`），或使用 `row["Due Date"]`。
4. **中文字符/标点导致 `FROM` 路径失效**
   - 文件夹路径必须用英文双引号包裹（`"20 Areas/算法竞赛"`），不要用中文引号 `“”`。

---

## 参考链接

- [Dataview 官方文档](https://blacksmithgu.github.io/obsidian-dataview/)
- [DQL 函数大全](https://blacksmithgu.github.io/obsidian-dataview/reference/functions/)
