#include "TeacherManager.h"
#include "DatabaseManager.h"

/**
 * @brief 查询教师课程
 * 作用：根据教师编号查询这个教师所发布的全部课程信息。
 * 用在：教师查看自己课程列表、课程统计、教学管理等功能。
 * 中文含义：这是教师的“教学清单查询”，用于查看自己的授课安排。
 */
std::vector<Course> TeacherManager::listTeacherCourses(const std::string& teacherId) const
{
    std::vector<Course> result;
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return result;
    }

    const char* sql = "SELECT name, credit, semester, capacity, schedule, teacher_id FROM courses WHERE teacher_id = ? ORDER BY course_id;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return result;
    }

    sqlite3_bind_text(stmt, 1, teacherId.c_str(), -1, SQLITE_TRANSIENT);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // 取出数据库中的每个字段，再组装成一个 Course 对象。
        std::string name = (const char*)sqlite3_column_text(stmt, 0);
        double credit = sqlite3_column_double(stmt, 1);
        std::string semester = (const char*)sqlite3_column_text(stmt, 2);
        int capacity = sqlite3_column_int(stmt, 3);
        std::string schedule = (const char*)sqlite3_column_text(stmt, 4);
        std::string teacher = (const char*)sqlite3_column_text(stmt, 5);

        // 直接用 push_back，把对象加入 vector，方便后面循环显示。
        Course course(name, credit, semester, capacity, schedule, teacher);
        result.push_back(course);
    }

    sqlite3_finalize(stmt);
    return result;
}

/**
 * @brief 查询某门课学生名单
 * 作用：根据课程名称查询选修该课程的所有学生姓名。
 * 用在：教师查看班级名单、点名、查看学生选课情况等功能。
 * 中文含义：这是教师的“课程学生名单查询”，用于查看谁选了这门课。
 */
std::vector<std::string> TeacherManager::listCourseStudents(const std::string& courseName) const
{
    std::vector<std::string> result;
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return result;
    }

    const char* sql =
        "SELECT s.name FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "JOIN students s ON s.student_id = cs.student_id "
        "WHERE c.name = ? ORDER BY s.name;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return result;
    }
    sqlite3_bind_text(stmt, 1, courseName.c_str(), -1, SQLITE_TRANSIENT);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // 查询到学生姓名后，直接放进字符串数组中。
        const unsigned char* name = sqlite3_column_text(stmt, 0);
        std::string studentName = name ? (const char*)name : "";
        result.push_back(studentName);
    }

    sqlite3_finalize(stmt);
    return result;
}
