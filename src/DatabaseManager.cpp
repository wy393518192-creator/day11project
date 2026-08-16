#include "DatabaseManager.h"

#include <iostream>
#include <vector>

/**
 * @brief 数据库管理器构造函数
 * 作用：初始化数据库连接指针，保证对象创建后处于“未连接状态”。
 * 用在：DatabaseManager 单例对象创建时，确保后续可以由 connect() 统一连接数据库。
 * 中文含义：它相当于数据库管理器的“开机初始化”，先把连接对象清空，等待正式连接。
 */
DatabaseManager::DatabaseManager() : db_(nullptr) {}

/**
 * @brief 析构函数
 * 作用：程序退出前关闭 SQLite 连接，避免连接句柄泄漏和数据库文件被占用。
 * 用在：主程序结束、对象销毁时清理资源。
 * 中文含义：这是数据库管理器的“收尾工作”，类似关闭数据库连接，保证程序退出干净。
 */
DatabaseManager::~DatabaseManager()
{
    if (db_ != nullptr) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

/**
 * @brief 获取单例实例
 * 作用：返回整个程序唯一的 DatabaseManager 实例，所有模块都共享同一个数据库连接。
 * 用在：所有业务管理器、用户登录、课程查询、选课操作等地方。
 * 中文含义：这是系统中的“唯一数据库入口”，确保不同模块不会重复占用数据库。
 */
DatabaseManager& DatabaseManager::getInstance()
{
    static DatabaseManager instance;
    return instance;
}

/**
 * @brief 连接数据库并初始化表结构
 * 作用：打开指定的 SQLite 数据库文件，并执行一组 CREATE TABLE IF NOT EXISTS 语句创建所需数据表。
 * 用在：系统启动时第一次连接数据库，确保 users、teachers、students、courses、course_selections 表存在。
 * 中文含义：这是数据库的“启动初始化”，相当于打开数据库并创建所有业务表。
 */
bool DatabaseManager::connect(const std::string& dbPath)
{
    // 如果之前已经连接过，就先关闭旧连接，避免重复打开造成资源冲突。
    if (db_ != nullptr) {
        sqlite3_close(db_);
        db_ = nullptr;
    }

    // 通过 sqlite3_open 打开数据库文件；如果文件不存在，SQLite 会自动创建它。
    int rc = sqlite3_open(dbPath.c_str(), &db_);
    if (rc != SQLITE_OK) {
        std::cout << "数据库打开失败: " << sqlite3_errmsg(db_) << std::endl;
        if (db_ != nullptr)
        {
            sqlite3_close(db_);
            db_ = nullptr;
        }
        return false;
    }

    // 统一定义所有表结构，保证数据库具备系统运行所需的基本数据模型。
    std::vector<std::string> createSqls = {
        "CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY AUTOINCREMENT, username TEXT NOT NULL UNIQUE, password TEXT NOT NULL, role TEXT NOT NULL, created_at TEXT)",
        "CREATE TABLE IF NOT EXISTS teachers (teacher_id TEXT PRIMARY KEY, user_id INTEGER NOT NULL, name TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS students (student_id TEXT PRIMARY KEY, user_id INTEGER NOT NULL, name TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS courses (course_id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT NOT NULL UNIQUE, credit REAL NOT NULL, semester TEXT NOT NULL, capacity INTEGER NOT NULL, schedule TEXT NOT NULL, teacher_id TEXT NOT NULL)",
        "CREATE TABLE IF NOT EXISTS course_selections (id INTEGER PRIMARY KEY AUTOINCREMENT, student_id TEXT NOT NULL, course_id INTEGER NOT NULL, select_time TEXT, UNIQUE(student_id, course_id))"
    };

    // 逐条执行建表 SQL，如果其中任何一条失败，说明表结构初始化有问题，需要立刻中止启动。
    for (const std::string& sql : createSqls) {
        if (!executeSql(sql)) {
            std::cerr << "数据库初始化失败，SQL：" << sql << std::endl;
            sqlite3_close(db_);
            db_ = nullptr;
            return false;
        }
    }

    return true;
}

/**
 * @brief 执行非查询 SQL
 * 作用：执行 INSERT、UPDATE、DELETE、CREATE TABLE 等不返回结果集的 SQL 语句。
 * 用在：注册用户、添加课程、删除选课记录、初始化表结构等所有写入操作。
 * 中文含义：这是数据库的“写操作执行器”，负责把业务数据保存到数据库中。
 */
bool DatabaseManager::executeSql(const std::string& sql)
{
    if (db_ == nullptr) {
        return false;
    }

    // errMsg 用于接收 SQLite 执行错误信息，方便定位 SQL 问题。
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL 执行失败: " << (errMsg ? errMsg : "unknown error") << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

/**
 * @brief 执行查询 SQL，并返回二维表结构
 * 作用：将 SELECT 语句的结果转成 std::vector<std::vector<std::string>>，方便业务层遍历和展示。
 * 用在：管理员查看用户列表、查看课程和选课情况、后台报表展示等查询场景。
 * 中文含义：这是数据库的“查询读取器”，负责把 SQL 查询结果转成程序可处理的数据结构。
 */
std::vector<std::vector<std::string>> DatabaseManager::query(const std::string& sql)
{
    std::vector<std::vector<std::string>> result;
    if (db_ == nullptr) {
        return result;
    }

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "查询准备失败: " << sqlite3_errmsg(db_) << std::endl;
        return result;
    }

    // 循环逐行读取数据库返回的记录，每一行可以看成一个 vector<string>。
    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        // 每一行查询结果都是一条记录，先准备一个空的字符串数组。
        std::vector<std::string> row;
        //下面这句是得出我有多少列
        int columnCount = sqlite3_column_count(stmt);

        // 把这一行中的每一列都读取出来，保存到 row 里。
        for (int i = 0; i < columnCount; ++i) {
            const unsigned char* value = sqlite3_column_text(stmt, i);
            std::string cell = value ? (const char*)value : "";
            row.push_back(cell);
        }

        // 把这一行记录放进最终结果中。
        result.push_back(row);
    }

    sqlite3_finalize(stmt);
    return result;
}

/**
 * @brief 获取底层 SQLite 连接对象
 * 作用：返回底层 sqlite3* 指针，供业务层直接执行更细粒度的 prepared statement SQL。
 * 用在：StudentManager、TeacherManager、CourseManager 等需要绑定参数的 SQL 操作中。
 * 中文含义：这是数据库的“底层句柄接口”，像给业务代码开一扇通往数据库的门。
 */
sqlite3* DatabaseManager::getDb() const
{
    return db_;
}
