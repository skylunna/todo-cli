# Todo CLI

命令行任务管理工具，使用 C++17 开发。

## 功能
- 添加任务
- 列出任务
- 完成任务
- 删除任务

## 编译
```bash
mkdir build && cd build
cmake ..
cmake --build . --config Debug
```

## 使用
```bash
./todo_cli add "复习C++指针"
./todo_cli list
./todo_cli done 1
./todo_cli del 1
```

## 环境
- C++17
- CMake 3.15+
- Windows/Linux/macOS