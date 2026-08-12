#ifndef COURSE_MANAGER_H
#define COURSE_MANAGER_H

#include <string>
#include <vector>
#include "Course.h"

class CourseManager {
public:
    bool addCourse(const Course& course);
    std::vector<Course> listCourses() const;
    bool isCourseFull(const std::string& courseName) const;
    bool hasScheduleConflict(const std::string& studentId, const std::string& schedule) const;
};

#endif // COURSE_MANAGER_H
