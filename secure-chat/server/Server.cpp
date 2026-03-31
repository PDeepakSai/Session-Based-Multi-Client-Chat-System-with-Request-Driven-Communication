#include "Server.h"
#include <iostream>
#include <thread>
#include <sstream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

UserManager userManager;
SessionManager sessionManager;

void sendMsg(int sock, const string& msg) {
    send(sock, msg.c_str(), msg.size(), 0);
}

void Server::handleClient(int client_sock) {
    char buffer[1024];
    string username;

    // REGISTER LOOP
    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(client_sock, buffer, sizeof(buffer), 0);
        if (bytes <= 0) return;

        string msg(buffer);

        if (msg.find("REGISTER:") == 0) {
            string uname = msg.substr(9);

            if (userManager.exists(uname)) {
                sendMsg(client_sock, "REGISTER_FAIL");
            } else {
                userManager.addUser(uname, client_sock);
                username = uname;
                sendMsg(client_sock, "REGISTER_OK");
                break;
            }
        }
    }

    cout << username << " connected\n";

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(client_sock, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;

        string msg(buffer);
        stringstream ss(msg);
        string type;
        getline(ss, type, ':');

        if (type == "REQUEST") {
            string to;
            getline(ss, to);

            if (userManager.exists(to)) {
                sendMsg(userManager.getSocket(to), "REQUEST:" + username);
            }
        }

        else if (type == "RESPONSE") {
            string from, status;
            getline(ss, from, ':');
            getline(ss, status);

            if (status == "ACCEPT") {
                string sid = sessionManager.createSession(username, from);

                sendMsg(userManager.getSocket(username), "SESSION:" + sid + ":" + from);
                sendMsg(userManager.getSocket(from), "SESSION:" + sid + ":" + username);
            } else {
                sendMsg(userManager.getSocket(from), "REJECTED:" + username);
            }
        }

        else if (type == "MSG") {
            string sid, message;
            getline(ss, sid, ':');
            getline(ss, message);

            auto users = sessionManager.getUsers(sid);

            for (auto& u : users) {
                if (u != username && userManager.exists(u)) {
                    sendMsg(userManager.getSocket(u),
                        "MSG:" + sid + ":" + username + ":" + message);
                }
            }
        }
    }

    close(client_sock);
    userManager.removeUser(username);
    cout << username << " disconnected\n";
}

void Server::start(int port) {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);

    cout << "Server running on port " << port << endl;

    while (true) {
        int client_sock = accept(server_fd, nullptr, nullptr);
        thread(&Server::handleClient, this, client_sock).detach();
    }
}