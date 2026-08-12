#ifndef COURSE_H
#define COURSE_H

#include <string>

class Course {
public:
    Course() = default;
    Course(const std::string& name,
           double credit,
           const std::string& semester,
           int capacity,
           const std::string& schedule,
           const std::string& teacherId);

    const std::string& getName() const;
    double getCredit() const;
    const std::string& getSemester() const;
    int getCapacity() const;
    const std::string& getSchedule() const;
    const std::string& getTeacherId() const;

private:
    std::string name_;
    double credit_;
    std::string semester_;
    int capacity_;
    std::string schedule_;
    std::string teacherId_;
};

#endif // COURSE_H
