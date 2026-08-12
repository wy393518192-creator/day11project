#ifndef USER_H
#define USER_H

#include <string>

class User {
public:
    User() = default;
    User(const std::string& username, const std::string& password, const std::string& role);
    virtual ~User() = default;

    const std::string& getUsername() const;
    const std::string& getPassword() const;
    const std::string& getRole() const;

protected:
    std::string username_;
    std::string password_;
    std::string role_;
};

class Teacher : public User {
public:
    Teacher() = default;
    Teacher(const std::string& teacherId, const std::string& name);
    const std::string& getTeacherId() const;
    const std::string& getName() const;

private:
    std::string teacherId_;
    std::string name_;
};

class Student : public User {
public:
    Student() = default;
    Student(const std::string& studentId, const std::string& name);
    const std::string& getStudentId() const;
    const std::string& getName() const;

private:
    std::string studentId_;
    std::string name_;
};

#endif // USER_H
