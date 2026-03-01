#include "WsClient.h"
#include <nlohmann/json.hpp>
#include <iostream>
#include <sstream>

using json = nlohmann::json;

static void printHelp() {
    std::cout <<
        "Commands:\n"
        "  list\n"
        "  sort id|name\n"
        "  create <id> <name> <age> <grade>\n"
        "  update <id> <name> <age> <grade>\n"
        "  delete <id>\n"
        "  quit\n";
}

int main() {
    WsClient c;
    c.onMessage = [](const std::string& msg) {
        
        std::cout << "[Server] " << msg << "\n";
    };

    if (!c.connect("ws://localhost:9002")) {
        return 1;
    }

    std::cout << "Connected to ws://localhost:9002\n";
    printHelp();

    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string cmd;
        ss >> cmd;

        if (cmd == "quit" || cmd == "exit") break;
        if (cmd == "help") { printHelp(); continue; }

        json req;

        if (cmd == "list") {
            req["action"] = "LIST";
        } else if (cmd == "sort") {
            std::string by;
            ss >> by;
            req["action"] = "SORT";
            req["by"] = (by == "name") ? "name" : "id";
        } else if (cmd == "create" || cmd == "update") {
            int id, age;
            std::string name, grade;
            ss >> id >> name >> age >> grade;
            if (!ss) {
                std::cout << "Invalid format. Try: " << cmd << " <id> <name> <age> <grade>\n";
                continue;
            }
            req["action"] = (cmd == "create") ? "CREATE" : "UPDATE";
            if (cmd == "update") req["id"] = id;
            req["student"] = json{{"id", id}, {"name", name}, {"age", age}, {"grade", grade}};
        } else if (cmd == "delete") {
            int id;
            ss >> id;
            if (!ss) { std::cout << "Invalid format. Try: delete <id>\n"; continue; }
            req["action"] = "DELETE";
            req["id"] = id;
        } else {
            std::cout << "Unknown command. Type help.\n";
            continue;
        }

        c.sendText(req.dump());
    }

    c.close();
    return 0;
}