# 大学校园学院管理系统架构说明

## 一、项目概述

本项目为本地化大学校园学院管理系统，目标是提供教师、学生、管理员三类角色的注册、登录、课程管理与选课功能。系统采用 SQLite 进行数据持久化，适合课程设计、项目实践与面向对象设计训练。

## 二、系统目标

- 实现用户注册与登录，支持管理员、教师、学生三类角色
- 支持教师发布课程与查看授课学生名单
- 支持学生浏览课程、选课、退选、查看已选课程
- 支持管理员维护用户与数据权限
- 采用 SQLite 持久化数据，支持系统重启后数据保留
- 设计清晰模块与良好扩展性

## 三、系统角色与权限

- 管理员（Admin）
  - 维护用户、教师、学生信息
  - 管理课程结构与系统权限
  - 导出报表
- 教师（Teacher）
  - 注册、登录
  - 发布课程
  - 查看自己授课课程与选课学生名单
- 学生（Student）
  - 注册、登录
  - 浏览课程、选课、退选
  - 查看已选课程

## 四、系统架构

系统采用“表示层 + 业务层 + 数据层”分层设计。

### 4.1 架构层次

- 表示层（UI）：控制台菜单与交互
- 业务层：用户登录、课程管理、选课逻辑、权限校验
- 数据层：SQLite 数据库、表结构定义、统一数据访问

### 4.2 模块划分

- `Main`：程序入口、业务调度、菜单路由
- `DatabaseManager`：SQLite 连接、SQL 执行、事务管理
- `UserManager`：用户注册、登录、角色判断
- `CourseManager`：课程创建、查询、容量与时间校验
- `StudentManager`：学生选课、退选、我的课程
- `TeacherManager`：教师发布课程、查看课程与名单
- `ReportExporter`：报表导出为 CSV/TXT

## 五、核心实体及类设计

### 5.1 实体模型

- `User`
  - `id`
  - `username`
  - `password`
  - `role`
  - `created_at`
- `Teacher`
  - `teacher_id`
  - `user_id`
  - `name`
- `Student`
  - `student_id`
  - `user_id`
  - `name`
- `Course`
  - `course_id`
  - `name`
  - `credit`
  - `semester`
  - `capacity`
  - `schedule`
  - `teacher_id`
- `CourseSelection`
  - `id`
  - `student_id`
  - `course_id`
  - `select_time`

### 5.2 核心类职责

- `DatabaseManager`
  - 单例模式
  - 建立 SQLite 连接
  - 读取并执行 `schema.sql`
  - 提供统一 SQL 执行接口
- `UserManager`
  - 注册账号
  - 登录验证
  - 角色识别与当前会话管理
- `CourseManager`
  - 课程发布、查询与校验
  - 课程唯一性与容量检查
  - 时间冲突校验
- `StudentManager`
  - 选课、退选
  - 查询学生已选课程
  - 选课重复与冲突判断
- `TeacherManager`
  - 教师课程列表查询
  - 查看课程学生名单
- `ReportExporter`
  - 导出课程与选课报表
  - 支持 CSV 和 TXT 两种格式

## 六、设计模式

- 单例模式：`DatabaseManager`
- 工厂模式：`UserFactory`（根据角色创建不同用户对象）
- 代理模式：`AuthProxy`（统一权限校验）
- 策略模式：排序/选课规则可扩展为策略接口

## 七、文件结构建议

```
day11project/
  ARCHITECTURE.md
  TECHNICAL_SPECIFICATION.md
  README.md
  schema.sql
  include/
    DatabaseManager.h
    User.h
    UserFactory.h
    AuthProxy.h
    Course.h
    CourseManager.h
    StudentManager.h
    TeacherManager.h
    ReportExporter.h
  src/
    main.cpp
    DatabaseManager.cpp
    User.cpp
    UserFactory.cpp
    AuthProxy.cpp
    Course.cpp
    CourseManager.cpp
    StudentManager.cpp
    TeacherManager.cpp
    ReportExporter.cpp
```

## 八、系统交互流程

1. 启动程序，初始化数据库连接
2. 读取并执行 `schema.sql` 建表
3. 显示登录/注册界面
4. 登录成功后，根据角色进入对应菜单
5. 执行对应业务操作并持久化到 SQLite
6. 用户完成后退出系统

## 九、扩展方向

- 增加课程冲突的详细时间模型（按星期/节次）
- 增加管理员的子管理员权限分层
- 增加课程评价与成绩管理模块
- 增加图形界面或 Web 前端
