#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include <string>
#include <vector>
#include "Course.h"

class StudentManager {
public:
    bool selectCourse(const std::string& studentId, const std::string& courseName);
    bool dropCourse(const std::string& studentId, const std::string& courseName);
    std::vector<Course> listSelectedCourses(const std::string& studentId) const;
};

#endif // STUDENT_MANAGER_H
