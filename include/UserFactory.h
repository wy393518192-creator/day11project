#ifndef USER_FACTORY_H
#define USER_FACTORY_H

#include <string>
#include "User.h"

class UserFactory {
public:
    static User* createUser(const std::string& role,
                            const std::string& username,
                            const std::string& password,
                            const std::string& id = "",
                            const std::string& name = "");
};

#endif // USER_FACTORY_H
