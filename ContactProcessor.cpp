#include "ContactProcessor.h"
#include <sstream>
#include <cctype>

bool ContactProcessor::isValid(const Contact& c) {
    if (c.surname.empty()) return false;
    if (c.phone.size() != 12 || c.phone.substr(0, 2) != "+7") return false;
    for (size_t i = 2; i < c.phone.size(); ++i) {
        if (!std::isdigit(c.phone[i])) return false;
    }
    return true;
}

Contact ContactProcessor::parseLine(const std::string& line) {
    Contact c;
    std::stringstream ss(line);
    std::getline(ss, c.surname, ';');
    std::getline(ss, c.name, ';');
    std::getline(ss, c.patronymic, ';');
    std::getline(ss, c.phone);
    return c;
}

char ContactProcessor::getFirstLetter(const std::string& surname) {
    if (surname.empty()) return '?';
    unsigned char ch = surname[0];
    if (ch >= 'a' && ch <= 'z') ch -= 32;
    return static_cast<char>(ch);
}

std::pair<char, Contact> ContactProcessor::process(const Contact& contact) {
    char letter = getFirstLetter(contact.surname);
    return {letter, contact};
}
