#include "SessionManager.h"

std::string SessionManager::createSession(const std::string& u1, const std::string& u2) {
    std::lock_guard<std::mutex> lock(mtx);
    std::string id = "S" + std::to_string(counter++);
    sessions[id] = {id, {u1, u2}};
    return id;
}

std::vector<std::string> SessionManager::getUsers(const std::string& sessionId) {
    std::lock_guard<std::mutex> lock(mtx);
    return sessions[sessionId].users;
}