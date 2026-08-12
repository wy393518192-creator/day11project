#ifndef TEACHER_MANAGER_H
#define TEACHER_MANAGER_H

#include <string>
#include <vector>
#include "Course.h"

class TeacherManager {
public:
    std::vector<Course> listTeacherCourses(const std::string& teacherId) const;
    std::vector<std::string> listCourseStudents(const std::string& courseName) const;
};

#endif // TEACHER_MANAGER_H
