#include "StudentManager.h"
#include "DatabaseManager.h"

#include <iostream>

/**
 * @brief 学生选课
 * 作用：实现学生选课逻辑，检查课程是否存在、是否重复选课、是否已满、是否时间冲突，然后写入选课记录。
 * 用在：学生端“选课”功能，是学生学习流程的核心业务。
 * 含义：这是“学生选课入口”，负责把学生和课程对应起来。
 */
bool StudentManager::selectCourse(const std::string& studentId, const std::string& courseName)
{
    // 1. 获取数据库连接
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    // 2. 先判断该学生是否已经选过同一门课程，避免重复选课
    sqlite3_stmt* alreadyStmt = nullptr;
    const char* alreadySql =
        "SELECT COUNT(*) FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "WHERE cs.student_id = ? AND c.name = ?;";
    if (sqlite3_prepare_v2(db, alreadySql, -1, &alreadyStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(alreadyStmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(alreadyStmt, 2, courseName.c_str(), -1, SQLITE_TRANSIENT);

    int alreadySelected = 0;
    if (sqlite3_step(alreadyStmt) == SQLITE_ROW) {
        alreadySelected = sqlite3_column_int(alreadyStmt, 0);
    }
    sqlite3_finalize(alreadyStmt);
    if (alreadySelected > 0) {
        return false;
    }

    // 3. 根据课程名称找到对应课程信息：课程编号、容量、上课时间
    sqlite3_stmt* courseStmt = nullptr;
    const char* courseSql = "SELECT course_id, capacity, schedule FROM courses WHERE name = ?;";
    if (sqlite3_prepare_v2(db, courseSql, -1, &courseStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(courseStmt, 1, courseName.c_str(), -1, SQLITE_TRANSIENT);

    int courseId = -1;
    int capacity = 0;
    std::string schedule;
    bool foundCourse = false;
    if (sqlite3_step(courseStmt) == SQLITE_ROW) {
        foundCourse = true;
        courseId = sqlite3_column_int(courseStmt, 0);
        capacity = sqlite3_column_int(courseStmt, 1);
        const unsigned char* scheduleText = sqlite3_column_text(courseStmt, 2);
        schedule = scheduleText ? (const char*)scheduleText : "";
    }
    sqlite3_finalize(courseStmt);
    if (!foundCourse) {
        return false;
    }

    // 4. 若课程容量小于等于 0，认为该课程不可选
    if (capacity <= 0) {
        return false;
    }

    // 5. 判断该课程是否已经达到容量上限
    sqlite3_stmt* countStmt = nullptr;
    const char* countSql = "SELECT COUNT(*) FROM course_selections WHERE course_id = ?;";
    if (sqlite3_prepare_v2(db, countSql, -1, &countStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_int(countStmt, 1, courseId);

    int selectedCount = 0;
    if (sqlite3_step(countStmt) == SQLITE_ROW) {
        selectedCount = sqlite3_column_int(countStmt, 0);
    }
    sqlite3_finalize(countStmt);
    if (selectedCount >= capacity) {
        return false;
    }

    // 6. 时间冲突检测：
    // 这里不只看“时间是否相同”，还要看“学期是否相同”。
    // 如果学期不同，即使周一第一节课也不算冲突，因为它们属于不同学期的课程安排。
    sqlite3_stmt* conflictStmt = nullptr;
    const char* conflictSql =
        "SELECT COUNT(*) FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "WHERE cs.student_id = ? AND c.semester = ? AND c.schedule = ?;";
    if (sqlite3_prepare_v2(db, conflictSql, -1, &conflictStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(conflictStmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);

    // 先把当前课程的学期取出来，然后再和已选课程做比较。
    // 这里需要知道当前课程的 semester，所以在前面查询课程时还要把 semester 也取出来。
    // 之前的查询只取了 course_id, capacity, schedule，所以需要补上 semester。
    sqlite3_stmt* courseSemesterStmt = nullptr;
    const char* courseSemesterSql = "SELECT course_id, capacity, semester, schedule FROM courses WHERE name = ?;";
    if (sqlite3_prepare_v2(db, courseSemesterSql, -1, &courseSemesterStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(courseSemesterStmt, 1, courseName.c_str(), -1, SQLITE_TRANSIENT);

    std::string semester = "";
    bool hasSemester = false;
    if (sqlite3_step(courseSemesterStmt) == SQLITE_ROW) {
        hasSemester = true;
        const unsigned char* semesterText = sqlite3_column_text(courseSemesterStmt, 2);
        semester = semesterText ? (const char*)semesterText : "";
    }
    sqlite3_finalize(courseSemesterStmt);

    if (!hasSemester) {
        return false;
    }

    sqlite3_bind_text(conflictStmt, 2, semester.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(conflictStmt, 3, schedule.c_str(), -1, SQLITE_TRANSIENT);

    int conflictCount = 0;
    if (sqlite3_step(conflictStmt) == SQLITE_ROW) {
        conflictCount = sqlite3_column_int(conflictStmt, 0);
    }
    sqlite3_finalize(conflictStmt);
    if (conflictCount > 0) {
        return false;
    }

    // 7. 通过校验后，插入选课记录
    sqlite3_stmt* insertStmt = nullptr;
    const char* insertSql = "INSERT INTO course_selections(student_id, course_id, select_time) VALUES (?, ?, datetime('now'));";
    if (sqlite3_prepare_v2(db, insertSql, -1, &insertStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(insertStmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(insertStmt, 2, courseId);

    bool ok = sqlite3_step(insertStmt) == SQLITE_DONE;
    sqlite3_finalize(insertStmt);
    return ok;
}

/**
 * @brief 学生退课
 * 作用：根据学生学号和课程名称删除其选课记录。
 * 用在：学生退选课程功能、取消报名和重新排课场景。
 * 中文含义：这是学生的“撤销选课入口”，用来取消已选课程。
 */
bool StudentManager::dropCourse(const std::string& studentId, const std::string& courseName)
{
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    // 先检查：这个学生是不是确实选过这门课。
    // 如果根本没有选，或者课程名不存在，就不能退课，否则就会出现“随便输入字符串也退课成功”的问题。
    sqlite3_stmt* checkStmt = nullptr;
    const char* checkSql =
        "SELECT COUNT(*) FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "WHERE cs.student_id = ? AND c.name = ?;";
    if (sqlite3_prepare_v2(db, checkSql, -1, &checkStmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(checkStmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(checkStmt, 2, courseName.c_str(), -1, SQLITE_TRANSIENT);

    int selectedCount = 0;
    if (sqlite3_step(checkStmt) == SQLITE_ROW) {
        selectedCount = sqlite3_column_int(checkStmt, 0);
    }
    sqlite3_finalize(checkStmt);

    if (selectedCount <= 0) {
        return false;
    }

    sqlite3_stmt* stmt = nullptr;
    const char* sql =
        "DELETE FROM course_selections WHERE student_id = ? AND course_id = ("
        "SELECT course_id FROM courses WHERE name = ?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, courseName.c_str(), -1, SQLITE_TRANSIENT);

    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return ok;
}

/**
 * @brief 查看已选课程
 * 作用：根据学生编号查询其所有选课记录，并返回课程对象列表。
 * 用在：学生查看自己的课程表、确认已选课程信息等功能。
 * 中文含义：这是学生的“课程清单查询”，用于展示个人已选课程。
 */
std::vector<Course> StudentManager::listSelectedCourses(const std::string& studentId) const
{
    std::vector<Course> result;
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return result;
    }

    const char* sql =
        "SELECT c.name, c.credit, c.semester, c.capacity, c.schedule, c.teacher_id "
        "FROM course_selections cs "
        "JOIN courses c ON c.course_id = cs.course_id "
        "WHERE cs.student_id = ? ORDER BY c.course_id;";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return result;
    }
    sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        // 先把查询到的每一列数据分别取出来，然后再用 Course 构造函数创建对象。
        std::string name = (const char*)sqlite3_column_text(stmt, 0);
        double credit = sqlite3_column_double(stmt, 1);
        std::string semester = (const char*)sqlite3_column_text(stmt, 2);
        int capacity = sqlite3_column_int(stmt, 3);
        std::string schedule = (const char*)sqlite3_column_text(stmt, 4);
        std::string teacherId = (const char*)sqlite3_column_text(stmt, 5);

        // 这里使用最基础的 push_back，把一个 Course 对象加入 vector。
        Course course(name, credit, semester, capacity, schedule, teacherId);
        result.push_back(course);
    }

    sqlite3_finalize(stmt);
    return result;
}
