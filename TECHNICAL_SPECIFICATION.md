# 大学校园学院管理系统技术说明书

## 一、技术选型

- 语言：C++
- 数据库：SQLite3
- 数据库接口：sqlite3 C/C++ API
- 数据结构：`vector`、`map`、`set`、自定义类
- 文件操作：`fstream`
- 文档格式：Markdown

## 二、数据库设计

### 2.1 数据库文件

系统数据库文件建议命名：`college.db` 或 `campus_management.db`。

### 2.2 数据库表

- `users`
- `teachers`
- `students`
- `courses`
- `course_selections`

### 2.3 表结构说明

#### 2.3.1 users

- `id` INTEGER PRIMARY KEY AUTOINCREMENT
- `username` TEXT NOT NULL UNIQUE
- `password` TEXT NOT NULL
- `role` TEXT NOT NULL
- `created_at` TEXT

#### 2.3.2 teachers

- `teacher_id` TEXT PRIMARY KEY
- `user_id` INTEGER NOT NULL
- `name` TEXT NOT NULL

#### 2.3.3 students

- `student_id` TEXT PRIMARY KEY
- `user_id` INTEGER NOT NULL
- `name` TEXT NOT NULL

#### 2.3.4 courses

- `course_id` INTEGER PRIMARY KEY AUTOINCREMENT
- `name` TEXT NOT NULL UNIQUE
- `credit` REAL NOT NULL
- `semester` TEXT NOT NULL
- `capacity` INTEGER NOT NULL
- `schedule` TEXT NOT NULL
- `teacher_id` TEXT NOT NULL

#### 2.3.5 course_selections

- `id` INTEGER PRIMARY KEY AUTOINCREMENT
- `student_id` TEXT NOT NULL
- `course_id` INTEGER NOT NULL
- `select_time` TEXT
- UNIQUE(`student_id`, `course_id`)

## 三、功能清单

### 3.1 用户管理

- 注册：管理员/教师/学生
- 登录：用户名+密码
- 角色识别：管理员、教师、学生
- 权限校验

### 3.2 教师功能

- 发布课程
- 查看自己课程列表
- 查看指定课程的学生名单

### 3.3 学生功能

- 浏览课程
- 选课
- 退选
- 查看已选课程

### 3.4 管理员功能

- 管理用户信息
- 导出报表
- 数据检查与权限维护

### 3.5 报表导出

- 课程列表导出（CSV/TXT）
- 选课记录导出（CSV/TXT）

## 四、业务流程

### 4.1 注册与登录流程

1. 用户选择注册或登录
2. 注册时选择角色、填写账号密码、姓名等信息
3. 登录时校验用户名与密码
4. 登录成功后进入角色主界面

### 4.2 选课流程

1. 学生浏览可选课程列表
2. 选择课程时执行校验：
   - 容量是否已满
   - 是否已选该课程
   - 上课时间是否冲突
3. 校验通过则写入 `course_selections`
4. 退选时删除对应选择记录

### 4.3 教师课程管理流程

1. 教师登录后进入教师菜单
2. 发布课程时填写课程名称、学分、学期、容量、上课时间
3. 系统保存课程信息到 `courses`
4. 教师可查看课程列表与每门课的选课学生名单

## 五、关键校验规则

- 课程名称唯一
- 课程容量必须为正整数
- 选课时不能重复选同一门课程
- 选课时不能超过课程容量
- 选课时不能发生时间冲突
- 非授权角色不能执行指定操作

## 六、异常与容错

- 登录失败提示用户名或密码错误
- 注册失败提示账号已存在
- 选课失败提示课程已满、课程已选或时间冲突
- 数据库操作失败时提示错误信息并保持系统稳定

## 七、数据持久化与初始化

### 7.1 启动数据库方式

- 程序启动时执行 `schema.sql`
- 若表已存在，则可忽略建表操作
- 初次部署时可预生成默认管理员账号

### 7.2 `schema.sql` 作用

- 定义所有数据库表结构
- 允许离线维护数据库结构
- 支持表结构修改无需修改代码逻辑

## 八、接口与文件规范

### 8.1 SQL 文件

- 所有建表语句存放于 `schema.sql`
- 可补充初始化数据与索引

### 8.2 文档文件

- `ARCHITECTURE.md`：系统架构说明
- `TECHNICAL_SPECIFICATION.md`：详细技术说明
- `README.md`：快速启动与说明

## 九、部署与运行建议

- 在项目根目录执行程序
- 确保 SQLite 库文件可用
- 程序首次运行时创建数据库文件并执行 `schema.sql`
- 使用 `README.md` 记录构建与运行说明

## 十、扩展建议

- 增加课程时间描述为“星期+节次”格式
- 增加用户密码加密存储
- 增加管理员审批流程
- 增加日志记录与异常追踪
- 支持更复杂的课程查询筛选
