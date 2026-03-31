#include "UserManager.h"

void UserManager::addUser(const std::string& username, int socket) {
    std::lock_guard<std::mutex> lock(mtx);
    users[username] = socket;
}

void UserManager::removeUser(const std::string& username) {
    std::lock_guard<std::mutex> lock(mtx);
    users.erase(username);
}

bool UserManager::exists(const std::string& username) {
    std::lock_guard<std::mutex> lock(mtx);
    return users.count(username);
}

int UserManager::getSocket(const std::string& username) {
    std::lock_guard<std::mutex> lock(mtx);
    return users[username];
}