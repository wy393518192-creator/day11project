#ifndef TEACHER_MANAGER_H
#define TEACHER_MANAGER_H

#include <string>
#include <vector>
#include "Course.h"

/**
 * @brief 教师管理器
 * 作用：用于管理教师相关的教学信息，比如查看自己开的课程以及某门课程下的学生名单。
 * 用在：教师登录后的课程管理界面、教学统计、学生名单查询等功能。
 * 中文含义：它是教师的“授课信息管理器”，集中处理教学相关的数据展示与查询。
 */
class TeacherManager {
public:
    // 查询教师所开课程：返回某个教师负责的所有课程清单。
    std::vector<Course> listTeacherCourses(const std::string& teacherId) const;

    // 查询某门课程的学生名单：用于教学检查和选课名单统计。
    std::vector<std::string> listCourseStudents(const std::string& courseName) const;
};

#endif // TEACHER_MANAGER_H
