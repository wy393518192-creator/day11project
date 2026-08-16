#ifndef COURSE_H
#define COURSE_H

#include <string>

/**
 * @brief 课程实体类
 * 作用：表示一门课程的基本信息，包含课程名称、学分、学期、容量、上课时间和授课教师等字段。
 * 用在：课程发布、课程列表展示、选课冲突检测、课程信息查询等功能模块。
 * 中文含义：这是一门“课程”的数据模型，所有课程信息都通过它来表示和传递。
 */
class Course {
public:
    // 默认构造：创建空课程对象，便于后续赋值。
    Course() = default;

    // 带参数构造：用来描述一门具体课程的完整信息。
    Course(const std::string& name,
           double credit,
           const std::string& semester,
           int capacity,
           const std::string& schedule,
           const std::string& teacherId);

    // 获取课程名：展示课程名称，作为课程唯一标识的一部分。
    const std::string& getName() const;

    // 获取学分：用于课程信息展示和计算培养计划成绩。
    double getCredit() const;

    // 获取学期：标识课程开设的学期，如 2026-2027 第一学期。
    const std::string& getSemester() const;

    // 获取容量：课程允许最大选课人数，用于判断是否已满。
    int getCapacity() const;

    // 获取上课时间：例如周一 1-2 节，主要用于时间冲突检测。
    const std::string& getSchedule() const;

    // 获取授课教师编号：确认这门课是谁负责教学。
    const std::string& getTeacherId() const;

private:
    // 课程名称
    std::string name_;

    // 学分数
    double credit_;

    // 开课学期
    std::string semester_;

    // 课程选课上限
    int capacity_;

    // 上课时间安排
    std::string schedule_;

    // 授课教师编号
    std::string teacherId_;
};

#endif // COURSE_H
