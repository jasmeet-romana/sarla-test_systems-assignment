#include "StudentManager.h"
#include <algorithm>
#include <cctype>

static std::string toLower(std::string x) {
    for (auto& c : x) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return x;
}

bool StudentManager::icontains(const std::string& s, const std::string& sub) {
    return toLower(s).find(toLower(sub)) != std::string::npos;
}

bool StudentManager::addStudent(const Student& s) {
    std::lock_guard<std::mutex> lk(mtx_);
    auto it = std::find_if(students_.begin(), students_.end(), [&](const Student& a){ return a.id == s.id; });
    if (it != students_.end()) return false; // duplicate id
    students_.push_back(s);
    return true;
}

std::optional<Student> StudentManager::getById(int id) const {
    std::lock_guard<std::mutex> lk(mtx_);
    auto it = std::find_if(students_.begin(), students_.end(), [&](const Student& a){ return a.id == id; });
    if (it == students_.end()) return std::nullopt;
    return *it;
}

std::vector<Student> StudentManager::searchByName(const std::string& q) const {
    std::lock_guard<std::mutex> lk(mtx_);
    std::vector<Student> out;
    for (const auto& s : students_) {
        if (icontains(s.name, q)) out.push_back(s);
    }
    return out;
}

bool StudentManager::updateStudent(int id, const Student& updated) {
    std::lock_guard<std::mutex> lk(mtx_);
    auto it = std::find_if(students_.begin(), students_.end(), [&](const Student& a){ return a.id == id; });
    if (it == students_.end()) return false;

    // keep id consistent (server authoritative)
    it->name = updated.name;
    it->age = updated.age;
    it->grade = updated.grade;
    return true;
}

bool StudentManager::deleteStudent(int id) {
    std::lock_guard<std::mutex> lk(mtx_);
    auto it = std::remove_if(students_.begin(), students_.end(), [&](const Student& a){ return a.id == id; });
    if (it == students_.end()) return false;
    students_.erase(it, students_.end());
    return true;
}

std::vector<Student> StudentManager::listAll() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return students_;
}

void StudentManager::sortById() {
    std::lock_guard<std::mutex> lk(mtx_);
    std::sort(students_.begin(), students_.end(), [](const Student& a, const Student& b){ return a.id < b.id; });
}

void StudentManager::sortByName() {
    std::lock_guard<std::mutex> lk(mtx_);
    std::sort(students_.begin(), students_.end(), [](const Student& a, const Student& b){ return a.name < b.name; });
}

size_t StudentManager::size() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return students_.size();
}