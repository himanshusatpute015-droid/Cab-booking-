#include "Person.h"
#include "Exceptions.h"

Person::Person(std::string pId, std::string pName, std::string pPhone, std::string pEmail, std::string pPassword)
    : id(pId), name(pName), phone(pPhone), email(pEmail), password(pPassword) {
    if (pName.empty()) {
        throw InvalidInputException("Name", "Name cannot be empty");
    }
}

std::string Person::getId() const { return id; }
std::string Person::getName() const { return name; }
std::string Person::getPhone() const { return phone; }
std::string Person::getEmail() const { return email; }
std::string Person::getPassword() const { return password; }

void Person::setName(const std::string& newName) {
    if (newName.empty()) {
        throw InvalidInputException("Name", "Name cannot be empty.");
    }
    name = newName;
}

void Person::setPhone(const std::string& newPhone) {
    if (newPhone.length() < 7) {
        throw InvalidInputException("Phone", "Phone number must be at least 7 digits.");
    }
    phone = newPhone;
}

void Person::setEmail(const std::string& newEmail) {
    if (newEmail.find('@') == std::string::npos) {
        throw InvalidInputException("Email", "Invalid email address format.");
    }
    email = newEmail;
}

void Person::setPassword(const std::string& newPassword) {
    if (newPassword.empty()) {
        throw InvalidInputException("Password", "Password cannot be empty.");
    }
    password = newPassword;
}
