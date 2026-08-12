#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <string>
#include <vector>

class DatabaseManager {
public:
    static DatabaseManager& getInstance();
    bool connect(const std::string& dbPath);
    bool executeSql(const std::string& sql);
    std::vector<std::vector<std::string>> query(const std::string& sql);

private:
    DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
};

#endif // DATABASE_MANAGER_H
