#ifndef USER_H
#define USER_H

#include <string>

/**
 * @brief 用户基础类（抽象概念）
 * 作用：定义系统中所有用户共享的公共属性和基本接口，作为教师、学生、管理员等角色的基类。
 * 用在：登录、注册、角色鉴别、权限校验、展示用户信息等核心业务模块。
 * 中文含义：这是“用户”的通用模型，所有具体角色都继承它，保证数据结构统一。
 */
class User {
public:
    // 默认构造函数：创建一个空的用户对象，适合对象初始化或延后赋值。
    User() = default;

    // 带参数构造：从注册或数据库读取数据时直接初始化用户信息。
    User(const std::string& username, const std::string& password, const std::string& role);

    // 虚析构函数：保证派生类对象在多态场景下被正确销毁，防止内存泄漏。
    virtual ~User() = default;

    // 获取用户名：用于显示账号信息、登录匹配、会话识别。
    const std::string& getUsername() const;

    // 获取密码：通常用于登录校验，注意在真实项目中密码应做安全处理。
    const std::string& getPassword() const;

    // 获取用户角色：例如 admin、teacher、student，用于权限控制和菜单跳转。
    const std::string& getRole() const;

    // 设置用户名：用于注册时填写账号、修改账号信息等场景。
    void setUsername(const std::string& username);

    // 设置密码：用于注册、密码更新、用户信息修改等操作。
    void setPassword(const std::string& password);

    // 设置角色：用于初始化用户身份或在运行时切换角色。
    void setRole(const std::string& role);

protected:
    // 用户名：登录时使用的唯一账号标识。
    std::string username_;

    // 密码：保存登录凭证，后续可扩展为加密存储。
    std::string password_;

    // 角色：标识用户身份，决定系统中的可执行功能。
    std::string role_;
};




/**
 * @brief 教师类
 * 作用：专门表示教师用户，除了用户基础信息外，还携带教师编号和姓名。
 * 用在：教师登录、发布课程、查看学生名单、授课管理等功能。
 * 中文含义：教师是系统中“授课人员”的实体，负责课程和教学相关操作。
 */
class Teacher : public User {
public:
    // 默认构造：通常用于创建未初始化的教师对象。
    Teacher() = default;

    // 带参数构造：同时初始化基类用户信息和教师专属信息。
    Teacher(const std::string& username,
            const std::string& password,
            const std::string& role,
            const std::string& teacherId,
            const std::string& name);

    // 兼容旧写法：仅初始化教师编号和姓名，基类保持默认值。
    Teacher(const std::string& teacherId, const std::string& name);

    // 获取教师编号：用于区分不同教师，关联数据库中的 teacher 表。
    const std::string& getTeacherId() const;

    // 获取教师姓名：用于界面显示、课程列表、教师信息展示。
    const std::string& getName() const;

    // 设置教师编号：用于数据库同步或用户信息更新。
    void setTeacherId(const std::string& teacherId);

    // 设置教师姓名：用于修改教师个人信息。
    void setName(const std::string& name);

private:
    // 教师编号：唯一标识教师账号，通常与用户表关联。
    std::string teacherId_;

    // 教师姓名：显示在系统中的姓名字段。
    std::string name_;
};






/**
 * @brief 学生类
 * 作用：专门表示学生用户，在用户基础信息外增加学生编号和姓名字段。
 * 用在：学生注册、登录、选课、退选、查看已选课程、查看个人信息等功能。
 * 中文含义：学生是系统中“学习人员”的实体，负责课程相关的学习活动。
 */
class Student : public User {
public:
    // 默认构造：用于临时对象创建和后续赋值。
    Student() = default;

    // 带参数构造：同时初始化基类用户信息和学生专属信息。
    Student(const std::string& username,
            const std::string& password,
            const std::string& role,
            const std::string& studentId,
            const std::string& name);

    // 兼容旧写法：仅初始化学生编号和姓名，基类保持默认值。
    Student(const std::string& studentId, const std::string& name);

    // 获取学生编号：用于匹配学生账号和课程选课记录。
    const std::string& getStudentId() const;

    // 获取学生姓名：用于界面展示和课程名单查看。
    const std::string& getName() const;

    // 设置学生编号：用于导入数据库数据或修改学号等场景。
    void setStudentId(const std::string& studentId);

    // 设置学生姓名：用于修改学生个人信息。
    void setName(const std::string& name);

private:
    // 学生编号：作为学生唯一识别码，通常与数据库中的学生表对应。
    std::string studentId_;

    // 学生姓名：用于显示个人信息和课程名单中的学生名称。
    std::string name_;
};

#endif // USER_H
