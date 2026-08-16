#include "CourseManager.h"
#include "DatabaseManager.h"

#include <iostream>

/**
 * @brief 添加课程
 * 作用：负责把一门新课程写入数据库，供教师发布课程和管理员维护课程信息使用。
 * 用在：教师发布课程功能、课程初始化、教学计划录入等模块。
 * 中文含义：这是课程管理的“录入入口”，把课程信息存进数据库。
 */
bool CourseManager::addCourse(const Course& course)
{
    // 1. 获取全局数据库连接
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    // 2. 绑定参数方式写入课程信息，避免 SQL 注入
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO courses(name, credit, semester, capacity, schedule, teacher_id) VALUES (?, ?, ?, ?, ?, ?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, course.getName().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 2, course.getCredit());
    sqlite3_bind_text(stmt, 3, course.getSemester().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, course.getCapacity());
    sqlite3_bind_text(stmt, 5, course.getSchedule().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 6, course.getTeacherId().c_str(), -1, SQLITE_TRANSIENT);

    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

/**
 * @brief 查询所有课程
 * 作用：读取数据库中全部课程，并返回 Course 对象列表。
 * 用在：学生浏览课程、教师查看自己课程、管理员查看课程总览等功能。
 * 中文含义：这是课程管理的“查询接口”，用于展示课程表。
 */
std::vector<Course> CourseManager::listCourses() const
{
    std::vector<Course> result;
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return result;
    }

    const char* sql = "SELECT name, credit, semester, capacity, schedule, teacher_id FROM courses ORDER BY course_id;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return result;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // 先把每一列数据读出来。
        std::string name = (const char*)sqlite3_column_text(stmt, 0);
        double credit = sqlite3_column_double(stmt, 1);
        std::string semester = (const char*)sqlite3_column_text(stmt, 2);
        int capacity = sqlite3_column_int(stmt, 3);
        std::string schedule = (const char*)sqlite3_column_text(stmt, 4);
        std::string teacherId = (const char*)sqlite3_column_text(stmt, 5);

        // 创建一个 Course 对象，再把它放进 vector。
        Course course(name, credit, semester, capacity, schedule, teacherId);
        result.push_back(course);
    }

    sqlite3_finalize(stmt);
    return result;
}

/**
 * @brief 判断课程是否已满
 * 作用：根据课程名称查询该课程当前选课人数，判断容量是否达到上限。
 * 用在：学生选课时的容量校验，防止超额选课。
 * 中文含义：它相当于“容量检测器”，负责判断课程是否已经满员。
 */
bool CourseManager::isCourseFull(const std::string& courseName) const
{
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    const char* capacitySql = "SELECT capacity FROM courses WHERE name = ?;";
    sqlite3_stmt* capacityStmt = nullptr;
    if (sqlite3_prepare_v2(db, capacitySql, -1, &capacityStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(capacityStmt, 1, courseName.c_str(), -1, SQLITE_TRANSIENT);

    int capacity = 0;
    bool hasCourse = false;
    if (sqlite3_step(capacityStmt) == SQLITE_ROW) {
        hasCourse = true;
        capacity = sqlite3_column_int(capacityStmt, 0);
    }
    sqlite3_finalize(capacityStmt);

    if (!hasCourse) {
        return false;
    }

    const char* countSql =
        "SELECT COUNT(*) FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "WHERE c.name = ?;";
    sqlite3_stmt* countStmt = nullptr;
    if (sqlite3_prepare_v2(db, countSql, -1, &countStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(countStmt, 1, courseName.c_str(), -1, SQLITE_TRANSIENT);

    int selectedCount = 0;
    if (sqlite3_step(countStmt) == SQLITE_ROW) {
        selectedCount = sqlite3_column_int(countStmt, 0);
    }
    sqlite3_finalize(countStmt);

    return selectedCount >= capacity;
}

/**
 * @brief 判断时间是否冲突
 * 作用：根据学生编号、学期和课程时间，检查是否与学生已选课程发生冲突。
 * 用在：学生选课时的校验，要求只有同一学期、同一时间段才算冲突。
 * 中文含义：如果学期不同，即使时间相同，也不能视为冲突。
 */
bool CourseManager::hasScheduleConflict(const std::string& studentId, const std::string& semester, const std::string& schedule) const
{
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    // 关键点：
    // 1. 先看学生是谁
    // 2. 再看这个学生已选课程的学期是不是和当前课程一样
    // 3. 最后再看时间是否一样
    // 只有这两个条件都满足，才算冲突。
    const char* sql =
        "SELECT COUNT(*) FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "WHERE cs.student_id = ? AND c.semester = ? AND c.schedule = ?;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, semester.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, schedule.c_str(), -1, SQLITE_TRANSIENT);

    int count = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        count = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);

    return count > 0;
}
