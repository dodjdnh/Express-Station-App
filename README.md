# Express Station App

校园快递驿站管理系统课程项目，第一阶段采用 `g++ + C++17 + 控制台终端 UI + 文件持久化` 的实现方式。

## 当前阶段

当前完成：阶段 1（核心模型设计）

目标：
- 建立基础目录结构
- 固定模块分层
- 准备数据文件
- 约定基础编译方式
- 定义核心枚举、用户模型和包裹模型

## 目录结构

```text
src/
  model/
  service/
  storage/
  ui/
  common/
data/
docs/
tools/
```

## 约定

- `main.cpp` 只负责程序入口和流程串联
- `service/` 负责业务规则
- `storage/` 负责文件读写
- `ui/` 负责终端交互
- `model/` 负责实体和枚举
- `common/` 负责工具函数和常量

## 当前编译方式

当前固定使用 `g++`：

```powershell
g++ -std=c++17 src/main.cpp src/model/Enums.cpp src/model/User.cpp src/model/Package.cpp -o ExpressStationApp
```

后续随着源文件增加，再补全完整编译命令。
