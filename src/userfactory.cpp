#include "UserFactory.h"

/**
 * @brief 用户对象创建工厂
 * 作用：根据传入的角色创建对应的具体对象，统一用于注册、新用户对象构造和角色实例化。
 * 用在：注册流程、用户登录后对象构建、角色分发和多态场景中。
 * 中文含义：它相当于“生产线”，按角色不同生产不同类型的用户实例。
 */
User* UserFactory::createUser(const std::string& role,
                              const std::string& username,
                              const std::string& password,
                              const std::string& id,
                              const std::string& name)
{
    // 这里的工厂模式体现在：
    // 业务代码只管传入 role，而不需要自己去判断应该 new 哪个对象。
    // 工厂类统一负责对象创建，降低耦合，方便后期扩展其他角色。

    // 如果注册的是教师角色，就创建 Teacher 对象。
    // Teacher 对象不仅有 username / password / role，还额外保存 teacher_id 和 name。
    if (role == "teacher") {
        return new Teacher(username, password, role, id, name);
    }

    // 如果注册的是学生角色，就创建 Student 对象。
    // Student 对象里会保存 student_id 和 name，用于后续选课、显示本人信息等功能。
    if (role == "student") {
        return new Student(username, password, role, id, name);
    }

    // 管理员角色使用基础 User 对象即可，
    // 因为管理员没有单独的 teachers / students 扩展表记录，
    // 只需要保留 username、password、role 就足够了。
    if (role == "admin") {
        return new User(username, password, role);
    }

    // 如果传入的角色不是 admin / teacher / student，就返回 nullptr，
    // 避免创建一个没有意义的对象，导致后续程序出现空指针错误。
    return nullptr;
}
