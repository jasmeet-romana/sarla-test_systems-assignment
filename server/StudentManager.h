#pragma once
#include "Student.h"
#include <vector>
#include <optional>
#include <mutex>
#include <string>

class StudentManager {
public:
    bool addStudent(const Student& s);
    std::optional<Student> getById(int id) const;
    std::vector<Student> searchByName(const std::string& q) const;
    bool updateStudent(int id, const Student& updated);
    bool deleteStudent(int id);

    std::vector<Student> listAll() const;

    void sortById();
    void sortByName();

    size_t size() const;

private:
    static bool icontains(const std::string& s, const std::string& sub);

private:
    mutable std::mutex mtx_;
    std::vector<Student> students_;
};