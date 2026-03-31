#include "Client.h"
#include <iostream>
#include <thread>
#include <sstream>
#include <map>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>

using namespace std;

int sock;
map<string, string> sessions;

void receiveThread() {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytes = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;

        string msg(buffer);
        stringstream ss(msg);
        string type;
        getline(ss, type, ':');

        if (type == "REQUEST") {
            string from;
            getline(ss, from);

            cout << "\nRequest from " << from << " (y/n): ";
            string ans;
            cin >> ans;

            string res = "RESPONSE:" + from + ":" + (ans == "y" ? "ACCEPT" : "REJECT");
            send(sock, res.c_str(), res.size(), 0);
        }

        else if (type == "SESSION") {
            string sid, other;
            getline(ss, sid, ':');
            getline(ss, other);

            sessions[sid] = other;
            cout << "\nSession " << sid << " with " << other << endl;
        }

        else if (type == "MSG") {
            string sid, from, message;
            getline(ss, sid, ':');
            getline(ss, from, ':');
            getline(ss, message);

            cout << "\n[" << sid << "] " << from << ": " << message << endl;
        }

        else if (type == "REJECTED") {
            string from;
            getline(ss, from);
            cout << "\nRequest rejected by " << from << endl;
        }
    }
}

void Client::start() {
    sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (sockaddr*)&server_addr, sizeof(server_addr));

    string username;

    while (true) {
        cout << "Enter username: ";
        cin >> username;

        string reg = "REGISTER:" + username;
        send(sock, reg.c_str(), reg.size(), 0);

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));
        recv(sock, buffer, sizeof(buffer), 0);

        string response(buffer);

        if (response == "REGISTER_OK") {
            cout << "Registered successfully!\n";
            break;
        } else {
            cout << "Username already taken. Try again.\n";
        }
    }

    thread(receiveThread).detach();

    while (true) {
        cout << "\n1. Request Chat\n2. Send Message\nChoice: ";
        int ch;
        cin >> ch;

        if (ch == 1) {
            string user;
            cout << "Enter username: ";
            cin >> user;

            string req = "REQUEST:" + user;
            send(sock, req.c_str(), req.size(), 0);
        }

        else if (ch == 2) {
            string sid, message;
            cout << "Session ID: ";
            cin >> sid;
            cin.ignore();

            cout << "Message: ";
            getline(cin, message);

            string msg = "MSG:" + sid + ":" + message;
            send(sock, msg.c_str(), msg.size(), 0);
        }
    }
}