# 💻 org.nvim 代码块（Org Babel）使用与配置指南

本文档汇总在 `org.nvim` 中编写、编辑、命名、运行代码块（Org Babel），以及使用 C++ / Rust / Go 等编译型语言和自定义 `babel` 配置的方法。

> [!NOTE]
> LazyVim 默认 `<Leader>` 为 `Space`，`org.nvim` 默认前缀 `<prefix>` 为 `<Leader>o`（即 `<Space>o`）。

---

## 一、插入、命名与独立窗口编辑

### 1. 插入代码块
* 按 **`<Space>oib`**，选择 **`s`**（`src`），再输入语言名即可生成代码块框架（在 Visual 模式下先选中几行代码再按 `<Space>oib` → `s`，会直接把选区包裹成代码块）。
* 内置默认支持 `sh`/`bash`、`python`、`lua`、`js`/`ts`、`go`、`rust`、`C`/`cpp`/`C++`、`sql`、`sqlite`、`mermaid`（扩展）等。

### 2. 用专门窗口写代码（强烈推荐）
在 `.org` 里直接写代码没有对应语言的 LSP 补全，切到独立编辑缓冲体验更好：
* 光标放在代码块内按 **`<Space>o'`**（或 **`<C-c>'`**）：弹出该语言独立缓冲区（支持完整 LSP、缩进、Copilot）。
* 写完再按 **`<Space>o'`**（或 **`<C-c>'`**）保存并自动回填到 `.org`；按 **`<Space>ok`**（或 **`<C-c><C-k>`**）放弃修改。

### 3. 给代码块命名（`#+NAME:`）
在 `#+begin_src` **正上方紧贴的一行**写 `#+NAME: 名称`（不能隔空行）：

```org
#+NAME: calc_sum
#+begin_src python
return 1 + 2
#+end_src
```

命名后常见 3 种用法：
* **传参给其他块**：`#+begin_src python :var n=calc_sum`
* **别处直接调用**：写 `#+CALL: calc_sum()`，光标放该行按 `<C-c><C-c>` 运行
* **文档内跳转**：写 `[[calc_sum]]`，光标放上面按 `<CR>` 直达该代码块

> 区分：画图代码块（如 `mermaid`）要指定**输出图片的文件名**时，是在 `#+begin_src` 行上写 **`:file diagrams/xxx.png`**，而不是用 `#+NAME:`。

---

## 二、运行与常用快捷键（前缀 `<Space>o`）

| 快捷键 | 作用 |
| :--- | :--- |
| **`<C-c><C-c>`**（或 `<Space>obe`） | **运行当前代码块**，将输出写入下方 `#+RESULTS:` |
| **`<Space>obk`** | 删除当前代码块的 `#+RESULTS:` |
| **`<Space>obb`** / **`<Space>obs`** | 运行**整个文件** / **当前子树**内的全部代码块 |
| **`<Space>obn`** / **`<Space>obp`** | 跳到下一个 / 上一个代码块 |
| **`<Space>obt`** | **Tangle**：把带 `:tangle 文件名` 的代码块导出为真实源码文件 |
| **`<Tab>`**（停在 `#+begin_src` 行） | 折叠 / 展开该代码块 |

---

## 三、常用头参数与整文件默认配置

写在 `#+begin_src 语言` 后面：

| 参数 | 作用 | 示例 |
| :--- | :--- | :--- |
| **`:results output`** | 捕获标准输出 `print` / `cout`（默认 `value` 只取 `return` 返回值） | `:results output` |
| **`:exports ...`** | 导出控制：`code`（仅代码）/ `results`（仅结果）/ `both`（都要）/ `none`（全隐藏） | `:exports both` |
| **`:var k=v`** | 传变量，或引用 `#+NAME:` 命名的表格 / 代码块结果 | `:var x=10 data=my_tbl` |
| **`:session 名称`** | 多个同语言块**共享变量与状态**（类似 Jupyter Notebook） | `:session py1` |
| **`:file 路径`** | 将结果写入指定文件（画图块常用） | `:file diagrams/flow.png` |
| **`:tangle 路径`** | 指定 `<Space>obt` 提取出的源码文件路径 | `:tangle main.go` |
| **`:eval no`** | 禁止执行（或 `:eval no-export` 仅在导出时跳过） | `:eval no` |

若整篇笔记都需要统一参数，可在文件顶部写 `#+PROPERTY:`，光标放该行按 **`<C-c><C-c>`** 刷新生效：

```org
#+PROPERTY: header-args:python :results output :exports both
```

---

## 四、编译型语言（C++ / Rust / Go）运行片段指南

### 1. C++（注意语言名大小写）
* `org.nvim` 内置支持 **`cpp`** 和 **`C++`**（调用 `g++`），**不认小写的 `c++`**；C 语言同理需用大写的 **`C`**。
* **简短片段**（自动套 `int main() { ... return 0; }`，适合几行验证；**不能**在里面定义普通函数、模板或类）：
  ```org
  #+begin_src cpp :includes <iostream> :namespaces std :flags -std=c++20
  cout << "hello cpp" << endl;
  #+end_src
  ```
* **完整程序**（自己写 `int main()`、函数、结构体/类时，必须加 **`:main no`**）：
  ```org
  #+begin_src cpp :main no :flags -std=c++20 -O2
  #include <iostream>
  int add(int a, int b) { return a + b; }
  int main() {
      std::cout << add(20, 22) << "\n";
  }
  #+end_src
  ```
* 常用 C/C++ 头参数：`:includes`、`:namespaces`、`:flags`、`:libs`（如 `-lm`）、`:defines`、`:main no`。

### 2. Rust
* `org.nvim` 默认调用 **`rust-script`**（需安装：`cargo install rust-script`）。
* 既支持不写 `fn main()` 的裸片段，也支持完整带 `struct` / `impl` / `fn main()` 的程序，并可在代码块顶部注释声明第三方 crate 依赖。

### 3. Go
* `org.nvim` 默认直接调用 `go run`，不会自动补全 `package main` 和 `func main()`，可执行块需写完整结构。

### 4. 复杂代码分块讲解并运行：`:noweb yes` 与 `:tangle`
* **`:noweb yes`（把多小块拼成一个完整程序再编译，最推荐）**：
  ```org
  定义结构与函数（仅展示，不单独运行）：
  #+NAME: node_def
  #+begin_src cpp :eval no
  struct Node { int val; };
  int double_val(Node n) { return n.val * 2; }
  #+end_src

  拼装并执行：
  #+begin_src cpp :noweb yes :main no :flags -std=c++20
  #include <iostream>
  <<node_def>>
  int main() {
      std::cout << double_val(Node{21}) << "\n";
  }
  #+end_src
  ```
* **`:tangle` + `sh` 块（多文件 / 工程级 Demo）**：各代码块配 `:tangle demo/main.rs` 等，按 `<Space>obt` 生成真实项目文件，再配合 `#+begin_src sh` 块运行 `cargo run` / `go test`。

---

## 五、在 `org.lua` 中自定义 `babel` 配置示例

在 `~/.config/nvim/lua/plugins/org.lua` 的 `require("org").setup({ ... })` 中加入 `babel`：

```lua
babel = {
  -- false 全部免确认；或用函数只对常用语言免确认
  confirm_evaluate = function(lang)
    return not vim.tbl_contains({ "cpp", "C++", "C", "python", "lua", "mermaid" }, lang)
  end,
  timeout = 30000, -- 执行超时（毫秒）
  languages = {
    cpp = {
      cmd = "g++", -- 想换 clang 可改为 "clang++"
      ext = "cpp",
      default_header_args = {
        flags = "-std=c++20 -O2",
        results = "output",
      },
    },
    ["C++"] = {
      cmd = "g++",
      ext = "cpp",
      default_header_args = {
        flags = "-std=c++20 -O2",
        results = "output",
      },
    },
    -- 新增其他解释型语言通用写法：
    -- mylang = { cmd = "解释器命令", ext = "后缀", default_header_args = { ... } },
  },
},
```
