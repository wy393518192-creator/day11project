#ifndef COURSE_MANAGER_H
#define COURSE_MANAGER_H

#include <string>
#include <vector>
#include "Course.h"

/**
 * @brief 课程管理器
 * 作用：管理课程的新增、查询、容量检查和时间冲突判断，负责课程业务的核心逻辑。
 * 用在：教师发布课程、管理员维护教学计划、学生选课前判断是否可选等功能。
 * 中文含义：它相当于课程管理中心，控制课程的录入、展示和校验规则。
 */
class CourseManager {
public:
    // 添加课程：将新课程写入系统，通常由教师或管理员执行。
    bool addCourse(const Course& course);

    // 列出所有课程：用于学生浏览课程列表，以及教师查看开设课程情况。
    std::vector<Course> listCourses() const;

    // 判断课程是否已满：用于选课时检查容量是否达到上限。
    bool isCourseFull(const std::string& courseName) const;

    // 判断是否存在时间冲突：
    // 规则是：同一个学生在同一学期、同一时间段不能选两门课。
    // 也就是说，学期不同即使时间相同，也不算冲突。
    bool hasScheduleConflict(const std::string& studentId, const std::string& semester, const std::string& schedule) const;
};

#endif // COURSE_MANAGER_H
