<div align="center">
  <h1>Express Station App</h1>
  <p><strong>校园快递驿站管理系统</strong></p>
  <p>C++17 · 控制台 UI · 文件持久化 · 课程项目</p>
  <p>
    <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++17" />
    <img src="https://img.shields.io/badge/UI-Console-111827?style=flat-square" alt="Console UI" />
    <img src="https://img.shields.io/badge/Storage-File%20Persistence-64748B?style=flat-square" alt="File Persistence" />
  </p>
</div>

> 这是一个以终端交互为入口的校园快递驿站课程项目，围绕“入库 → 查询 → 取件 → 状态流转 → 统计”完成基础业务闭环。

## 当前状态

当前实现已推进到 **阶段 6：日志、异常件与统计补强**。

已覆盖：

- 用户登录、角色菜单和默认管理员自动初始化
- 包裹入库、查询、取件和状态流转
- 自动生成包裹单号与取件码
- 文件持久化和基础数据文件
- 终端分页、清屏和结果页停留
- 最近日志、异常件入口和增强统计面板

## 项目结构

~~~text
.
├── src/
│   ├── model/       # 用户、包裹和枚举
│   ├── service/     # 认证和驿站业务规则
│   ├── storage/     # 文件读写与持久化
│   ├── ui/          # 登录页、角色菜单和结果展示
│   └── common/      # 工具函数和常量
├── data/            # 运行时数据文件
├── docs/            # 项目文档
└── tools/           # 辅助工具
~~~

职责边界保持简单：

| 模块 | 负责内容 |
| --- | --- |
| main.cpp | 程序入口与流程串联 |
| ui/ | 终端交互和菜单流程 |
| service/ | 业务规则 |
| storage/ | 文件读写 |
| model/ | 实体和枚举 |
| common/ | 工具函数和常量 |

## 编译与运行

当前固定使用 g++ 和 C++17：

~~~powershell
g++ -std=c++17 src/main.cpp src/model/Enums.cpp src/model/User.cpp src/model/Package.cpp src/storage/FileManager.cpp src/service/AuthService.cpp src/service/StationService.cpp src/ui/Menu.cpp -o ExpressStationApp
~~~

编译完成后运行：

~~~powershell
.\ExpressStationApp.exe
~~~

随着源文件继续增加，编译命令需要同步补充新增的 .cpp 文件。
