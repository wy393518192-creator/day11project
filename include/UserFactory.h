#ifndef USER_FACTORY_H
#define USER_FACTORY_H

#include <string>
#include "User.h"

/**
 * @brief 用户工厂类
 * 作用：根据角色类型动态创建对应的用户对象，降低代码耦合并统一对象生成逻辑。
 * 用在：注册新用户、登录成功后创建用户对象、角色分发模块。
 * 中文含义：它相当于“工厂车间”，负责按照不同角色生产不同用户实例。
 */
class UserFactory {
public:
    // 生产用户对象：根据 role 参数创建 Student、Teacher 或 Admin 之类的具体对象。
    // 注意：这个函数返回的是堆对象，也就是 new 出来的对象。
    // 调用方必须负责删除，否则就会发生内存泄漏。
    // 在这个项目中，我们会在用完对象后立刻调用 delete，确保工厂模式既能用上，
    // 又不会留下“堆内存泄漏”的问题。
    static User* createUser(const std::string& role,
                            const std::string& username,
                            const std::string& password,
                            const std::string& id = "",
                            const std::string& name = "");
};

#endif // USER_FACTORY_H
