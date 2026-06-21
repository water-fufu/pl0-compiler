# PL/0 编译原理实验

基于 Qt 的 PL/0 语言词法分析器和语法分析器，包含 GUI 界面和命令行测试。

## 项目结构

```
├── test_compile.cpp        # 编译测试
├── test_lexer.py           # 词法分析器测试
├── test_pl0/               # PL/0 测试程序 (.PL0)
├── E01~E03.COD             # 示例目标代码
├── 课内实验/               # Qt 项目 (词法分析器 GUI)
│   ├── main.cpp
│   ├── mainwindow.h
│   └── pl0.pro
├── 课设/                   # Qt 项目 (语法分析器 GUI)
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── mainwindow.h
│   └── pl0.pro
└── screenshots/            # 运行截图
```

## 环境

- Qt 6 + MSVC/MinGW
- Python 3.x (词法分析器测试)

## 构建

```bash
cd 课内实验  # 或 课设
qmake pl0.pro
make
```

## 运行

- 课内实验：词法分析器，输入 PL/0 源码，输出 Token 序列
- 课设：完整编译器前端，支持语法分析
