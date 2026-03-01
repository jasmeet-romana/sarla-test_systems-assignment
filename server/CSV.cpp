#include "CSV.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

static bool isHeaderLine(const std::string& line) {
    return line.find("id") != std::string::npos && line.find("name") != std::string::npos;
}

std::vector<Student> CSV::loadStudents(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        // If file doesn't exist, return empty rather than fail hard.
        return {};
    }

    std::vector<Student> out;
    std::string line;

    bool first = true;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        if (first && isHeaderLine(line)) {
            first = false;
            continue;
        }
        first = false;

        std::stringstream ss(line);
        std::string idStr, name, ageStr, grade;

        if (!std::getline(ss, idStr, ',')) continue;
        if (!std::getline(ss, name, ',')) continue;
        if (!std::getline(ss, ageStr, ',')) continue;
        if (!std::getline(ss, grade, ',')) grade = "";

        Student s{};
        try {
            s.id = std::stoi(idStr);
            s.age = std::stoi(ageStr);
        } catch (...) {
            continue; // skip malformed line
        }
        s.name = name;
        s.grade = grade;
        out.push_back(s);
    }
    return out;
}

void CSV::saveStudents(const std::string& path, const std::vector<Student>& students) {
    std::ofstream out(path, std::ios::trunc);
    if (!out) {
        throw std::runtime_error("Cannot write CSV: " + path);
    }
    out << "id,name,age,grade\n";
    for (const auto& s : students) {
        out << s.id << "," << s.name << "," << s.age << "," << s.grade << "\n";
    }
}