#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <string>
#include <vector>

// 这是 SQLite 的头文件。
// 初学者可以把它理解为：告诉 C++ 语言，sqlite3 这个库里有哪些函数、类型可以用。
#include "sqlite3.h"

/**
 * @brief 数据库管理器（单例模式）
 * 作用：统一负责 SQLite 数据库的连接、初始化、SQL 执行与查询，是整个系统的数据访问核心。
 * 用在：用户登录验证、课程增删改查、选课记录、报表导出等所有数据库操作上。
 * 中文含义：这是系统的数据中枢，负责“打通程序与数据库”的桥梁。
 */
class DatabaseManager {
public:
    // 获取唯一实例：确保整个项目中只有一个数据库管理对象，避免重复连接。
    static DatabaseManager& getInstance();

    // 析构函数：退出程序前安全关闭 SQLite 连接。
    ~DatabaseManager();

    // 建立数据库连接：连接到指定的 SQLite 数据库文件，例如 school.db。
    bool connect(const std::string& dbPath);

    // 执行 SQL 语句：适用于 INSERT、UPDATE、DELETE 等写入操作。
    bool executeSql(const std::string& sql);

    // 执行查询语句：适用于 SELECT，返回二维字符串表，便于解析数据。
    std::vector<std::vector<std::string>> query(const std::string& sql);

    // 获取底层 sqlite3 连接对象：供各业务管理器直接执行绑定参数 SQL。
    sqlite3* getDb() const;

private:
    // 私有构造函数：限制外部直接创建对象，保证单例唯一性。
    DatabaseManager();

    // 禁止拷贝构造：避免多个实例共享同一数据库连接状态。
    DatabaseManager(const DatabaseManager&) = delete;

    // 禁止赋值：避免意外覆盖单例对象。
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    sqlite3* db_;
};

#endif // DATABASE_MANAGER_H
