#ifndef AUTH_PROXY_H
#define AUTH_PROXY_H

#include <string>

class AuthProxy {
public:
    bool canAccess(const std::string& role, const std::string& action);
};

#endif // AUTH_PROXY_H
