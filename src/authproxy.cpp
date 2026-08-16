#include "AuthProxy.h"

/**
 * @brief 权限判断核心实现
 * 作用：根据用户角色和目标动作名，决定该用户是否具备执行权限。
 * 用在：教师菜单中的发布课程、学生菜单中的选课和退课、管理员后台管理等入口校验。
 * 中文含义：这是系统中的“权限门禁”，相当于在真正执行功能前，先检查你有没有资格进入。
 */
bool AuthProxy::canAccess(const std::string& role, const std::string& action)
{
    // 权限代理的核心作用：
    // 先判断“用户是谁”，再判断“他想做什么动作”，
    // 最后才决定是否允许执行这个功能。

    // 管理员拥有最高权限，允许访问所有功能，
    // 这是因为管理员负责维护系统整体状态，例如查看课程、查看用户、查看选课情况。
    if (role == "admin") {
        return true;
    }

    // 教师只能访问与教学固有相关的动作，
    // 比如发布课程、查看自己课程、查看课程学生名单。
    // 这样可以避免老师越权查看其他非教学信息。
    if (role == "teacher") {
        return action == "publish_course" ||
               action == "view_my_courses" ||
               action == "view_course_students";
    }

    // 学生只能访问与学习相关的动作，
    // 例如浏览课程、选课、退课、查看已选课程。
    // 学生不能直接访问管理端功能，也不能发布课程。
    if (role == "student") {
        return action == "view_courses" ||
               action == "select_course" ||
               action == "drop_course" ||
               action == "view_selected_courses";
    }

    // 如果角色是空字符串或者未知角色，直接返回 false，
    // 防止非法用户绕过系统菜单直接进入功能。
    return false;
}

