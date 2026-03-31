#pragma once
#include <map>
#include <string>
#include <mutex>

class UserManager {
private:
    std::map<std::string, int> users;
    std::mutex mtx;

public:
    void addUser(const std::string& username, int socket);
    void removeUser(const std::string& username);
    bool exists(const std::string& username);
    int getSocket(const std::string& username);
};