#include "StudentManager.h"
#include "CSV.h"
#include "WsServer.h"

#include <nlohmann/json.hpp>
#include <chrono>
#include <iostream>

using json = nlohmann::json;

static json studentToJson(const Student& s) {
    return json{{"id", s.id}, {"name", s.name}, {"age", s.age}, {"grade", s.grade}};
}

static std::string makeDatasetMessage(const std::vector<Student>& students) {
    json out;
    out["type"] = "DATA_UPDATE";
    out["students"] = json::array();
    for (const auto& s : students) out["students"].push_back(studentToJson(s));
    return out.dump();
}

int main() {
    const std::string csvPath = "data/students.csv";
    StudentManager mgr;

    // Performance: load time
    auto t0 = std::chrono::high_resolution_clock::now();
    auto loaded = CSV::loadStudents(csvPath);
    auto t1 = std::chrono::high_resolution_clock::now();

    // Load into manager
    for (const auto& s : loaded) mgr.addStudent(s);

    auto load_ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    std::cout << "[Perf] Loaded " << mgr.size() << " records in " << load_ms << " ms\n";

    WsServer ws;

    ws.onMessage = [&](const std::string& payload) {
        auto op_start = std::chrono::high_resolution_clock::now();

        json req;
        try {
            req = json::parse(payload);
        } catch (...) {
            // ignore invalid JSON
            return;
        }

        std::string action = req.value("action", "");
        bool changed = false;

        // CRUD
        if (action == "CREATE") {
            if (!req.contains("student")) return;
            Student s{};
            auto st = req["student"];
            s.id = st.value("id", -1);
            s.name = st.value("name", "");
            s.age = st.value("age", 0);
            s.grade = st.value("grade", "");
            if (s.id >= 0 && !s.name.empty()) {
                changed = mgr.addStudent(s);
            }
        } else if (action == "UPDATE") {
            int id = req.value("id", -1);
            if (!req.contains("student")) return;
            Student s{};
            auto st = req["student"];
            s.id = id; // keep
            s.name = st.value("name", "");
            s.age = st.value("age", 0);
            s.grade = st.value("grade", "");
            if (id >= 0 && !s.name.empty()) {
                changed = mgr.updateStudent(id, s);
            }
        } else if (action == "DELETE") {
            int id = req.value("id", -1);
            if (id >= 0) changed = mgr.deleteStudent(id);
        } else if (action == "SORT") {
            std::string by = req.value("by", "id");
            auto sort0 = std::chrono::high_resolution_clock::now();
            if (by == "name") mgr.sortByName();
            else mgr.sortById();
            auto sort1 = std::chrono::high_resolution_clock::now();
            auto sort_ms = std::chrono::duration_cast<std::chrono::milliseconds>(sort1 - sort0).count();
            std::cout << "[Perf] Sort(" << by << ") " << sort_ms << " ms\n";
            changed = true; // dataset order changed, broadcast
        } else if (action == "LIST") {
            // No change; just broadcast current dataset 
            changed = true;
        } else if (action == "SEARCH") {
            // For simplicity: broadcast full dataset
          
            changed = true;
        } else {
            return;
        }

        if (!changed) return;

        // Save after each operation
        auto save0 = std::chrono::high_resolution_clock::now();
        try {
            CSV::saveStudents(csvPath, mgr.listAll());
        } catch (const std::exception& e) {
            std::cerr << "[Error] CSV save failed: " << e.what() << "\n";
        }
        auto save1 = std::chrono::high_resolution_clock::now();
        auto save_ms = std::chrono::duration_cast<std::chrono::milliseconds>(save1 - save0).count();

        // Broadcast update to all clients
        auto b0 = std::chrono::high_resolution_clock::now();
        std::string msg = makeDatasetMessage(mgr.listAll());
        ws.broadcast(msg);
        auto b1 = std::chrono::high_resolution_clock::now();
        auto b_ms = std::chrono::duration_cast<std::chrono::milliseconds>(b1 - b0).count();

        
        auto op_end = std::chrono::high_resolution_clock::now();
        auto op_ms = std::chrono::duration_cast<std::chrono::milliseconds>(op_end - op_start).count();

        std::cout << "[Perf] Op=" << action
                  << " records=" << mgr.size()
                  << " save_ms=" << save_ms
                  << " broadcast_ms=" << b_ms
                  << " total_ms=" << op_ms
                  << "\n";
    };

    ws.run(9002);
    return 0;
}