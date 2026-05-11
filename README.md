# Express Station App

校园快递驿站管理系统课程项目，第一阶段采用 `g++ + C++17 + 控制台终端 UI + 文件持久化` 的实现方式。

## 当前阶段

当前完成：阶段 6（日志、异常件与统计补强）

目标：
- 建立基础目录结构
- 固定模块分层
- 准备数据文件
- 约定基础编译方式
- 定义核心枚举、用户模型和包裹模型
- 实现文件持久化入口 `FileManager`
- 实现最小登录服务 `AuthService`
- 实现包裹业务服务 `StationService`
- 打通入库、查询、取件、状态流转和基础统计
- 入库时自动生成包裹单号和取件码
- 实现 `ui/Menu`，统一登录页、角色菜单和结果展示
- 补齐终端分页清屏与结果页停留
- 增加最近日志查看、异常件入口和增强统计面板
- 增加空用户文件下的默认管理员自动初始化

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
- `ui/Menu` 负责终端交互和菜单流程
- `service/` 负责业务规则
- `storage/` 负责文件读写
- `model/` 负责实体和枚举
- `common/` 负责工具函数和常量

## 当前编译方式

当前固定使用 `g++`：

```powershell
g++ -std=c++17 src/main.cpp src/model/Enums.cpp src/model/User.cpp src/model/Package.cpp src/storage/FileManager.cpp src/service/AuthService.cpp src/service/StationService.cpp src/ui/Menu.cpp -o ExpressStationApp
```

后续随着源文件增加，再补全完整编译命令。
