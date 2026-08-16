#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "sqlite3.h"   // SQLite 头文件，C++ 里用它来调用 sqlite3 的函数和类型

#include "DatabaseManager.h"
#include "User.h"
#include "UserFactory.h"
#include "Course.h"
#include "CourseManager.h"
#include "StudentManager.h"
#include "TeacherManager.h"
#include "AuthProxy.h"

/**
 * @brief 判断用户名是否已存在
 * 作用：在用户注册前检查数据库中是否已经有相同用户名，避免重复账号。
 * 用在：注册流程、账号唯一性校验。
 * 中文含义：这是用户注册的“账号唯一性检查器”。
 */
static bool userExists(const std::string& username)
{
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT 1 FROM users WHERE username = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    bool exists = sqlite3_step(stmt) == SQLITE_ROW;
    sqlite3_finalize(stmt);
    return exists;
}

/**
 * @brief 判断学生学号是否已存在
 * 作用：避免同一学生学号重复注册导致主键冲突。
 */
static bool studentIdExists(const std::string& studentId)
{
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT 1 FROM students WHERE student_id = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, studentId.c_str(), -1, SQLITE_TRANSIENT);
    bool exists = sqlite3_step(stmt) == SQLITE_ROW;
    sqlite3_finalize(stmt);
    return exists;
}

/**
 * @brief 判断教师编号是否已存在
 * 作用：避免同一教师编号重复注册导致关系表冲突。
 */
static bool teacherIdExists(const std::string& teacherId)
{
    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT 1 FROM teachers WHERE teacher_id = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, teacherId.c_str(), -1, SQLITE_TRANSIENT);
    bool exists = sqlite3_step(stmt) == SQLITE_ROW;
    sqlite3_finalize(stmt);
    return exists;
}

/**
 * @brief 打印课程列表
 * 作用：从数据库中读取所有课程并按表格方式输出。
 * 用在：学生浏览课程、管理员查看课程、教师查看教学安排等功能。
 * 中文含义：这是课程展示的“统一输出函数”。
 */
static void printCourses()
{
    CourseManager manager;
    std::vector<Course> courses = manager.listCourses();
    if (courses.empty()) {
        std::cout << "当前没有任何课程记录。\n";
        return;
    }

    std::cout << "\n=== 课程列表 ===\n";
    std::cout << "课程名       学分   学期      容量   时间                教师姓名      教师编号\n";
    for (const Course& c : courses) {
        std::string teacherName = "";
        std::string teacherSql = "SELECT name FROM teachers WHERE teacher_id = '" + c.getTeacherId() + "';";
        std::vector<std::vector<std::string> > teacherRows = DatabaseManager::getInstance().query(teacherSql);
        if (!teacherRows.empty() && !teacherRows[0].empty()) {
            teacherName = teacherRows[0][0];
        }

        std::cout << c.getName() << "   "
                  << c.getCredit() << "   "
                  << c.getSemester() << "   "
                  << c.getCapacity() << "   "
                  << c.getSchedule() << "   "
                  << teacherName << "   "
                  << c.getTeacherId() << "\n";
    }
}

/**
 * @brief 用户注册
 * 作用：把新用户写入 users 表，并根据角色写入 teachers 或 students 表。
 * 用在：注册功能、用户初始信息录入。
 * 中文含义：这是系统的“账号注册入口”，用于创建新用户账号。
 */
static bool registerUser()
{
    // 这里定义了 5 个变量：角色、用户名、密码、姓名、编号。
    std::string role, username, password, name, id;

    std::cout << "请选择角色（admin / teacher / student）：";
    std::cin >> role;

    if (role != "admin" && role != "teacher" && role != "student") {
        std::cout << "角色错误，只能选择 admin / teacher / student。\n";
        return false;
    }

    if (role == "admin") {
        std::vector<std::vector<std::string> > adminRows = DatabaseManager::getInstance().query("SELECT 1 FROM users WHERE role = 'admin' LIMIT 1;");
        if (!adminRows.empty()) {
            std::cout << "管理员账号已存在，不能重复注册。\n";
            return false;
        }
    }

    std::cout << "请输入用户名：";
    std::cin >> username;
    std::cout << "请输入密码：";
    std::cin >> password;
    std::cout << "请输入姓名：";
    std::cin >> name;

    if (userExists(username)) {
        std::cout << "用户名已存在，注册失败。\n";
        return false;
    }

    // 这里先对角色编号做专门检查，避免因为学生学号或教师编号重复，
    // 导致 users 表已经插入成功，但 teachers/students 表插入失败，
    // 从而形成“用户主表中有一条记录、但角色表中没有对应记录”的脏数据。
    if (role == "teacher") {
        std::cout << "请输入教师编号：";
        std::cin >> id;
        if (teacherIdExists(id)) {
            std::cout << "教师编号已存在，注册失败。\n";
            return false;
        }
    }
    else if (role == "student") {
        std::cout << "请输入学生学号：";
        std::cin >> id;
        if (studentIdExists(id)) {
            std::cout << "学生学号已存在，注册失败。\n";
            return false;
        }
    }

    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    


    // 实际项目里，真正推荐的写法不是手动 DELETE，而是事务回滚：
    // 事务的核心作用：
    // 把“插入 users 表”和“插入 teachers/students 表”看成一个整体。
    // 这样做的意义就是：只要任何一步失败，整个注册过程都不算成功，
    // 数据库就会回到原来的样子，不留“半成品账号”。
    // BEGIN：开始事务
    // COMMIT：确认提交
    // ROLLBACK：回滚，撤销所有本次操作
    // 这三个 SQL 语句都是数据库事务的核心命令，属于最基础的数据库知识。
    // 如果中途失败，就执行 ROLLBACK，数据库自动回到事务开始前的状态。
    // 这就是下面真正运行的代码。
    if (sqlite3_exec(db, "BEGIN;", nullptr, nullptr, nullptr) != SQLITE_OK) {
        std::cout << "事务开启失败。\n";
        return false;
    }

    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT INTO users(username, password, role, created_at) VALUES(?, ?, ?, datetime('now'));";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        std::cout << "插入用户失败。\n";
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, role.c_str(), -1, SQLITE_TRANSIENT);

    bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    if (!ok) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        std::cout << "用户写入失败。\n";
        return false;
    }

    long long userId = sqlite3_last_insert_rowid(db);

    if (role == "teacher") {
        sqlite3_stmt* teacherStmt = nullptr;
        const char* teacherSql = "INSERT INTO teachers(teacher_id, user_id, name) VALUES(?, ?, ?);";
        if (sqlite3_prepare_v2(db, teacherSql, -1, &teacherStmt, nullptr) != SQLITE_OK) {
            // 这里是“事务回滚”写法。
            // 语法糖的意思：我们不自己手写 DELETE，而是直接让数据库把这次事务全部撤销。
            // 这样很好，因为它适合数据库原理：失败就回滚，不会留下脏数据。
            sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
            std::cout << "教师信息插入失败。\n";
            return false;
        }

        sqlite3_bind_text(teacherStmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(teacherStmt, 2, userId);
        sqlite3_bind_text(teacherStmt, 3, name.c_str(), -1, SQLITE_TRANSIENT);
        ok = sqlite3_step(teacherStmt) == SQLITE_DONE;
        sqlite3_finalize(teacherStmt);
        if (!ok) {
            sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
            std::cout << "教师信息写入失败，已回滚。\n";
            return false;
        }
    }
    else if (role == "student") {
        sqlite3_stmt* studentStmt = nullptr;
        const char* studentSql = "INSERT INTO students(student_id, user_id, name) VALUES(?, ?, ?);";
        if (sqlite3_prepare_v2(db, studentSql, -1, &studentStmt, nullptr) != SQLITE_OK) {
            sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
            std::cout << "学生信息插入失败。\n";
            return false;
        }

        sqlite3_bind_text(studentStmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(studentStmt, 2, userId);
        sqlite3_bind_text(studentStmt, 3, name.c_str(), -1, SQLITE_TRANSIENT);
        ok = sqlite3_step(studentStmt) == SQLITE_DONE;
        sqlite3_finalize(studentStmt);
        if (!ok) {
            sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
            std::cout << "学生信息写入失败，已回滚。\n";
            return false;
        }
    }




    // 这是我之前自己想的那种“失败后手动删上一条 users 记录”的逻辑，
    // 下面这段代码是我按照自己的逻辑写的“手动删除失败记录”的版本，
    // 也就是：如果用户表插入成功，但老师/学生表插入失败，
    // 就拿到刚才那条 users 的 id，再执行删除操作 DELETE FROM users WHERE id = ?;
    // 这样就能把刚插进去的脏数据删掉。
    // 用最基础的 sqlite3_prepare_v2 + sqlite3_bind_int64 + sqlite3_step。
    // 这也正是大家学习数据库时最常见、最容易理解的写法。
    //
    //    long long userId = sqlite3_last_insert_rowid(db); // 获取最后一次操作的主键的值
    //    sqlite3_stmt* deleteStmt = nullptr;
    //    const char* deleteSql = "DELETE FROM users WHERE id = ?;";
    //    if (sqlite3_prepare_v2(db, deleteSql, -1, &deleteStmt, nullptr) != SQLITE_OK) {
    //        std::cout << "删除失败记录时，准备 SQL 语句失败。\n";
    //    }
    //    else {
    //        sqlite3_bind_int64(deleteStmt, 1, userId);
    //        if (sqlite3_step(deleteStmt) != SQLITE_DONE) {
    //            std::cout << "删除失败记录时，执行 SQL 失败。\n";
    //        }
    //        sqlite3_finalize(deleteStmt);
    //    }
    //
    // 以上注释掉的代码，就是“我自己的逻辑实现”——
    // 它的意思是：失败后，先拿到刚插入的用户 id，再手动删除这一行用户数据。
    




    // 所有步骤都成功了，才真正提交事务。
    // 这里的 COMMIT 表示：当前事务中所有写入都正式生效。
    // 如果执行失败，就继续回滚，避免写入一半的数据留在数据库中。
    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr) != SQLITE_OK) {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
        std::cout << "提交事务失败。\n";
        return false;
    }

    return true;
}

/**
 * @brief 用户登录
 * 作用：根据用户名和密码查询数据库，验证账号是否正确，并返回登录者的信息。
 * 用在：登录功能、角色识别和权限跳转。
 * 中文含义：这是系统的“登录验证入口”，决定用户能否进入对应角色菜单。
 */
static bool loginUser(std::string& loginRole, std::string& loginUsername, std::string& loginName, std::string& loginId)
{
    // 登录时先让用户输入账号和密码。
    // username 是系统中的唯一账号标识，password 负责校验身份。
    std::string username, password;
    std::cout << "请输入用户名：";
    std::cin >> username;
    std::cout << "请输入密码：";
    std::cin >> password;

    sqlite3* db = DatabaseManager::getInstance().getDb();
    if (db == nullptr) {
        return false;
    }

    // 这条 SQL 的重点在于：
    // 1. 先从 users 表中匹配 username 和 password；
    // 2. 左连接 students 表和 teachers 表；
    // 3. 用 COALESCE(s.name, t.name) 取出登录者姓名；
    // 4. 用 COALESCE(s.student_id, t.teacher_id) 取出登录者编号。
    // 这样就可以让 admin、teacher、student 统一通过一条查询拿到自己的显示信息。
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "SELECT u.username, u.password, u.role, COALESCE(s.name, t.name) AS name, COALESCE(s.student_id, t.teacher_id) AS id FROM users u LEFT JOIN students s ON s.user_id = u.id LEFT JOIN teachers t ON t.user_id = u.id WHERE u.username = ? AND u.password = ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, password.c_str(), -1, SQLITE_TRANSIENT);

    bool success = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        // 读取查询结果的第 3 列 role，第 4 列 name，第 5 列 id。
        // 这三个值会被返回给 main()，用于判断登录后进入哪个菜单，
        // 以及在界面上打印“欢迎 xxx、当前身份：teacher/student/admin、编号：xxx”。
        const unsigned char* role = sqlite3_column_text(stmt, 2);
        const unsigned char* name = sqlite3_column_text(stmt, 3);
        const unsigned char* id = sqlite3_column_text(stmt, 4);
        loginRole = role ? (const char*)role : "";
        loginUsername = username;
        loginName = name ? (const char*)name : "";
        loginId = id ? (const char*)id : "";
        success = true;
    }

    sqlite3_finalize(stmt);
    return success;
}

/**
 * @brief 教师菜单
 * 作用：展示教师相关操作，如发布课程、查看课程列表和学生名单。
 * 用在：教师登录后的核心功能界面。
 * 中文含义：这是教师功能的“操作面板”。
 */
static void teacherMenu(const std::string& teacherId, const std::string& teacherName)
{
    TeacherManager teacherManager;
    CourseManager courseManager;
    AuthProxy proxy;
    int choice = 0;

    while (choice != 4) {
        std::cout << "\n=== 教师功能菜单 ===\n";
        std::cout << "1. 发布课程\n";
        std::cout << "2. 查看我的课程\n";
        std::cout << "3. 查看某门课学生名单\n";
        std::cout << "4. 退出\n";
        std::cout << "请选择：";
        std::cin >> choice;

        if (choice == 1) {
            if (!proxy.canAccess("teacher", "publish_course")) {
                std::cout << "无权限。\n";
                continue;
            }

            std::string name, semester, schedule;
            double credit = 0.0;
            int capacity = 0;
            std::cout << "课程名称：";
            std::cin >> name;
            std::cout << "学分：";
            std::cin >> credit;
            std::cout << "学期：";
            std::cin >> semester;
            std::cout << "容量：";
            std::cin >> capacity;
            std::cout << "上课时间：";
            std::cin >> schedule;

            Course c(name, credit, semester, capacity, schedule, teacherId);
            if (courseManager.addCourse(c)) {
                std::cout << "课程发布成功。\n";
            } else {
                std::cout << "课程发布失败，可能课程名重复或数据库错误。\n";
            }
        }
        else if (choice == 2) {
            std::vector<Course> courses = teacherManager.listTeacherCourses(teacherId);
            if (courses.empty()) {
                std::cout << "你还没有发布任何课程。\n";
            } else {
                std::cout << "\n=== 我的课程 ===\n";
                for (const Course& c : courses) {
                    std::cout << c.getName() << " | " << c.getSemester() << " | " << c.getSchedule() << " | " << c.getCapacity() << "人\n";
                }
            }
        }
        else if (choice == 3) {
            std::string courseName;
            std::cout << "请输入课程名称：";
            std::cin >> courseName;
            std::vector<std::string> students = teacherManager.listCourseStudents(courseName);
            if (students.empty()) {
                std::cout << "该课程暂无学生选课。\n";
            } else {
                std::cout << "\n=== 学生名单 ===\n";
                for (const std::string& s : students) {
                    std::cout << s << "\n";
                }
            }
        }
        else if (choice == 4) {
            std::cout << "退出教师功能。\n";
        }
        else {
            std::cout << "输入无效。\n";
        }
    }
}

/**
 * @brief 学生菜单
 * 作用：展示学生的功能入口，包括浏览课程、选课、退课和查看我的课表。
 * 用在：学生登录后的学习管理流程。
 * 中文含义：这是学生功能的“主操作界面”。
 */
static void studentMenu(const std::string& studentId, const std::string& studentName)
{
    StudentManager studentManager;
    CourseManager courseManager;
    AuthProxy proxy;
    int choice = 0;

    while (choice != 5) {
        std::cout << "\n=== 学生功能菜单 ===\n";
        std::cout << "1. 浏览课程\n";
        std::cout << "2. 选课\n";
        std::cout << "3. 退课\n";
        std::cout << "4. 查看已选课程\n";
        std::cout << "5. 退出\n";
        std::cout << "请选择：";
        std::cin >> choice;

        if (choice == 1) {
            if (!proxy.canAccess("student", "view_courses")) {
                std::cout << "无权限。\n";
                continue;
            }
            printCourses();
        }
        else if (choice == 2) {
            std::string courseName;
            std::cout << "请输入要选的课程名：";
            std::cin >> courseName;
            if (studentManager.selectCourse(studentId, courseName)) {
                std::cout << "选课成功。\n";
            } else {
                std::cout << "选课失败：课程已满、重复选课或时间冲突。\n";
            }
        }
        else if (choice == 3) {
            std::string courseName;
            std::cout << "请输入要退选的课程名：";
            std::cin >> courseName;
            if (studentManager.dropCourse(studentId, courseName)) {
                std::cout << "退课成功。\n";
            } else {
                std::cout << "退课失败。\n";
            }
        }
        else if (choice == 4) {
            std::vector<Course> selected = studentManager.listSelectedCourses(studentId);
            if (selected.empty()) {
                std::cout << "你还没有选课。\n";
            } else {
                std::cout << "\n=== 已选课程 ===\n";
                for (const Course& c : selected) {
                    std::cout << c.getName() << " | " << c.getSemester() << " | " << c.getSchedule() << "\n";
                }
            }
        }
        else if (choice == 5) {
            std::cout << "退出学生功能。\n";
        }
        else {
            std::cout << "输入无效。\n";
        }
    }
}

/**
 * @brief 导出管理员报表
 * 作用：把当前系统中的用户、课程和选课信息写入一个文本文件，方便管理员下载或备份。
 * 用在：管理员查看统计数据、导出报表、后期备份和审计等功能。
 * 中文含义：这是管理员的“表格导出功能”，负责把数据库中有用的信息整理成文件。
 */
static void exportAdminReport()
{
    // 1. 先定义导出文件名。
    // 这里使用的是最简单的文本文件格式，后缀名是 .txt。
    // 这样老师和学生也能直接打开看内容，不需要特别复杂的软件。
    std::string fileName = "admin_report.txt";

    // 2. 打开文件准备写入。
    // std::ofstream 是专门负责“输出到文件”的对象。
    // 如果打开失败，就说明当前目录无法写入文件，程序要提示用户。
    std::ofstream outFile;
    outFile.open(fileName);
    if (!outFile.is_open()) {
        std::cout << "导出失败，无法创建文件。\n";
        return;
    }

    // 3. 先写入文件头，让导出的内容看起来像一张报表。
    outFile << "=== 管理员报表 ===\n\n";

    // 4. 导出用户列表。
    outFile << "--- 用户列表 ---\n";
    outFile << "用户编号 | 用户名 | 角色\n";
    std::vector<std::vector<std::string> > userRows = DatabaseManager::getInstance().query("SELECT id, username, role FROM users ORDER BY id;");
    if (userRows.empty()) {
        outFile << "暂无用户数据\n";
    } else {
        for (const std::vector<std::string>& row : userRows) {
            if (row.size() >= 3) {
                outFile << row[0] << " | " << row[1] << " | " << row[2] << "\n";
            }
        }
    }

    // 5. 导出课程列表。
    outFile << "\n--- 课程列表 ---\n";
    outFile << "课程名 | 学分 | 学期 | 容量 | 时间 | 教师编号\n";
    CourseManager courseManager;
    std::vector<Course> courses = courseManager.listCourses();
    if (courses.empty()) {
        outFile << "暂无课程数据\n";
    } else {
        for (const Course& course : courses) {
            outFile << course.getName() << " | "
                    << course.getCredit() << " | "
                    << course.getSemester() << " | "
                    << course.getCapacity() << " | "
                    << course.getSchedule() << " | "
                    << course.getTeacherId() << "\n";
        }
    }

    // 6. 导出选课情况。
    outFile << "\n--- 选课情况 ---\n";
    outFile << "学生学号 | 学生姓名 | 课程名\n";
    std::vector<std::vector<std::string> > selectionRows = DatabaseManager::getInstance().query("SELECT s.student_id, s.name, c.name FROM course_selections cs JOIN students s ON s.student_id = cs.student_id JOIN courses c ON c.course_id = cs.course_id ORDER BY c.name;");
    if (selectionRows.empty()) {
        outFile << "暂无选课记录\n";
    } else {
        for (const std::vector<std::string>& row : selectionRows) {
            if (row.size() >= 3) {
                outFile << row[0] << " | " << row[1] << " | " << row[2] << "\n";
            }
        }
    }

    // 7. 写完以后必须关闭文件。
    // 关闭文件的意思是：把缓冲区中的内容真正写到硬盘里。
    outFile.close();

    // 8. 提示用户导出成功。
    std::cout << "导出成功，报表已保存到：" << fileName << "\n";
}

/**
 * @brief 管理员菜单
 * 作用：展示管理员管理权限，如查看课程、用户和选课信息，并增加导出报表功能。
 * 用在：管理员登录后的后台管理界面。
 * 中文含义：这是管理员功能的“后台控制台”，同时提供报表导出入口。
 */
static void adminMenu()
{
    CourseManager courseManager;
    int choice = 0;
    while (choice != 5) {
        std::cout << "\n=== 管理员功能菜单 ===\n";
        std::cout << "1. 查看课程\n";
        std::cout << "2. 查看用户\n";
        std::cout << "3. 查看选课情况\n";
        std::cout << "4. 导出报表\n";
        std::cout << "5. 退出\n";
        std::cout << "请选择：";
        std::cin >> choice;

        if (choice == 1) {
            // 直接显示课程列表。
            printCourses();
        }
        else if (choice == 2) {
            // 读取 users 表中的用户信息，按编号升序显示。
            std::vector<std::vector<std::string> > rows = DatabaseManager::getInstance().query("SELECT id, username, role FROM users ORDER BY id;");
            if (rows.empty()) {
                std::cout << "没有用户数据。\n";
            } else {
                std::cout << "\n=== 用户列表 ===\n";
                for (const std::vector<std::string>& row : rows) {
                    if (row.size() >= 3) {
                        std::cout << row[0] << " | " << row[1] << " | " << row[2] << "\n";
                    }
                }
            }
        }
        else if (choice == 3) {
            // 读取选课表和关联表，展示学生是谁、选了哪门课。
            std::vector<std::vector<std::string> > rows = DatabaseManager::getInstance().query("SELECT s.student_id, s.name, c.name FROM course_selections cs JOIN students s ON s.student_id = cs.student_id JOIN courses c ON c.course_id = cs.course_id ORDER BY c.name;");
            if (rows.empty()) {
                std::cout << "暂无学生选课记录。\n";
            } else {
                std::cout << "\n=== 选课情况 ===\n";
                for (const std::vector<std::string>& row : rows) {
                    if (row.size() >= 3) {
                        std::cout << row[0] << " | " << row[1] << " | " << row[2] << "\n";
                    }
                }
            }
        }
        else if (choice == 4) {
            // 这里调用导出函数，把当前系统数据写入 admin_report.txt 文件。
            exportAdminReport();
        }
        else if (choice == 5) {
            // 退出管理员功能。
            std::cout << "退出管理员功能。\n";
        }
        else {
            std::cout << "输入无效。\n";
        }
    }
}

int main()
{
    DatabaseManager& db = DatabaseManager::getInstance();
    if (!db.connect("campus.db")) {
        std::cout << "数据库连接失败。\n";
        return 1;
    }

    std::cout << "欢迎使用大学校园学院管理系统\n";

    int choice = 0;
    while (choice != 3) {
        std::cout << "\n=== 主菜单 ===\n";
        std::cout << "1. 注册\n";
        std::cout << "2. 登录\n";
        std::cout << "3. 退出\n";
        std::cout << "请选择：";
        std::cin >> choice;

        if (choice == 1) {
            if (registerUser()) {
                std::cout << "注册成功。\n";
            } else {
                std::cout << "注册失败。\n";
            }
        }
        else if (choice == 2) {
            std::string role, username, name, id;
            if (!loginUser(role, username, name, id)) {
                std::cout << "登录失败，用户名或密码错误。\n";
            } else {
                std::cout << "登录成功，欢迎 " << name << "。\n";
                std::cout << "当前身份：" << role << "\n";
                std::cout << "姓名：" << name << "\n";
                std::cout << "编号：" << id << "\n";

                // 这里使用工厂模式：
                // 登录成功后，根据角色创建对应对象，然后读取对象上的用户名/角色/姓名。
                User* currentUser = UserFactory::createUser(role, username, "", id, name);
                if (currentUser != nullptr) {
                    std::cout << "当前登录对象已经创建，角色：" << currentUser->getRole() << "，用户名：" << currentUser->getUsername() << "\n";

                    // currentUser 是用 new 创建的堆对象，必须在不再使用时手动 delete。
                    // 这一步是防止内存泄漏，避免程序长时间运行后堆内存越来越大。
                    delete currentUser;
                    currentUser = nullptr;
                }

                if (role == "teacher") {
                    teacherMenu(id, name);
                }
                else if (role == "student") {
                    studentMenu(id, name);
                }
                else if (role == "admin") {
                    adminMenu();
                }
                else {
                    std::cout << "未知角色。\n";
                }
            }
        }
        else if (choice == 3) {
            std::cout << "系统已退出。\n";
            break;
        }
        else {
            std::cout << "输入无效。\n";
        }
    }

    return 0;
}
