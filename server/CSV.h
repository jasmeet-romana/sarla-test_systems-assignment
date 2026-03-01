#pragma once
#include "Student.h"
#include <vector>
#include <string>

namespace CSV {
    std::vector<Student> loadStudents(const std::string& path);
    void saveStudents(const std::string& path, const std::vector<Student>& students);
}