#include "User.h"

// 用户基类带参构造函数实现
User::User(const std::string& username, const std::string& password, const std::string& role)
    : username_(username), password_(password), role_(role)
{
}

// 获取用户名：用于显示账号信息、登录匹配、会话识别。
const std::string& User::getUsername() const
{
    return username_;
}

// 获取密码：通常用于登录校验。
const std::string& User::getPassword() const
{
    return password_;
}

// 获取用户角色：例如 admin、teacher、student，用于权限控制和菜单跳转。
const std::string& User::getRole() const
{
    return role_;
}

// 设置用户名：允许在对象创建后修改用户账号。
void User::setUsername(const std::string& username)
{
    username_ = username;
}

// 设置密码：允许在对象创建后更新密码。
void User::setPassword(const std::string& password)
{
    password_ = password;
}

// 设置角色：允许在对象创建后更改用户角色。
void User::setRole(const std::string& role)
{
    role_ = role;
}

// 派生类老师：采用显式调用基类构造方式，保证 username/password/role 可以一起初始化。
Teacher::Teacher(const std::string& username,
                 const std::string& password,
                 const std::string& role,
                 const std::string& teacherId,
                 const std::string& name)
    : User(username, password, role), teacherId_(teacherId), name_(name)
{
}

// 兼容旧版构造：仅给教师编号和姓名赋值，基类使用默认构造。
Teacher::Teacher(const std::string& teacherId, const std::string& name)
    : User(), teacherId_(teacherId), name_(name)
{
}

const std::string& Teacher::getTeacherId() const
{
    return teacherId_;
}

const std::string& Teacher::getName() const
{
    return name_;
}

void Teacher::setTeacherId(const std::string& teacherId)
{
    teacherId_ = teacherId;
}

void Teacher::setName(const std::string& name)
{
    name_ = name;
}

// 派生类学生：显式初始化基类字段和学生专属字段。
Student::Student(const std::string& username,
                 const std::string& password,
                 const std::string& role,
                 const std::string& studentId,
                 const std::string& name)
    : User(username, password, role), studentId_(studentId), name_(name)
{
}

// 兼容旧版构造：仅给学生编号和姓名赋值，基类使用默认构造。
Student::Student(const std::string& studentId, const std::string& name)
    : User(), studentId_(studentId), name_(name)
{
}

const std::string& Student::getStudentId() const
{
    return studentId_;
}

const std::string& Student::getName() const
{
    return name_;
}

void Student::setStudentId(const std::string& studentId)
{
    studentId_ = studentId;
}

void Student::setName(const std::string& name)
{
    name_ = name;
}


