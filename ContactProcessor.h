#pragma once

#include <string>
#include <utility>

struct Contact {
    std::string surname;
    std::string name;
    std::string patronymic;
    std::string phone;
};

class ContactProcessor {
public:
    static bool isValid(const Contact& c);
    static Contact parseLine(const std::string& line);
    static char getFirstLetter(const std::string& surname);
    static std::pair<char, Contact> process(const Contact& contact);
};
