#pragma once
#include <map>
#include <vector>
#include <string>
#include <mutex>

struct Session {
    std::string id;
    std::vector<std::string> users;
};

class SessionManager {
private:
    std::map<std::string, Session> sessions;
    int counter = 1;
    std::mutex mtx;

public:
    std::string createSession(const std::string& u1, const std::string& u2);
    std::vector<std::string> getUsers(const std::string& sessionId);
};