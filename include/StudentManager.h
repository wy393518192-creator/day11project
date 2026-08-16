#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include <string>
#include <vector>
#include "Course.h"

/**
 * @brief 学生管理器
 * 作用：实现学生的选课、退课和查询已选课程等操作，是学生业务模块的核心控制器。
 * 用在：学生登录后选择课程、退选课程、查看个人课程表等功能。
 * 中文含义：它是学生的“学习事务管理助手”，专门处理与课程学习相关的业务操作。
 */
class StudentManager {
public:
    // 选课：学生选择一门课程，并在系统中写入选课记录。
    bool selectCourse(const std::string& studentId, const std::string& courseName);

    // 退课：学生取消已选课程，移除选课记录。
    bool dropCourse(const std::string& studentId, const std::string& courseName);

    // 查询已选课程：返回某个学生当前所选的课程列表。
    std::vector<Course> listSelectedCourses(const std::string& studentId) const;
};

#endif // STUDENT_MANAGER_H
