#pragma once
#include "UserManager.h"
#include "SessionManager.h"

class Server {
public:
    void start(int port);
    void handleClient(int client_sock);
};