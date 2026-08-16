#ifndef AUTH_PROXY_H
#define AUTH_PROXY_H

#include <string>

/**
 * @brief 权限代理类
 * 作用：统一判断某个角色是否具备执行某项操作的权限，是访问控制的中间层。
 * 用在：管理员权限校验、教师操作校验、学生功能限制等功能模块中。
 * 中文含义：它相当于“门卫/权限代理”，负责在真正执行功能前确认是否允许进入。
 */
class AuthProxy {
public:
    // 判断角色是否可以访问指定动作：例如 admin 可以管理所有课程，teacher 可以发布课程，student 只能选课。
    bool canAccess(const std::string& role, const std::string& action);
};

#endif // AUTH_PROXY_H
