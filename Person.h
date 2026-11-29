#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

// ============================================================================
// OOP Pillar Demonstrated: ABSTRACTION & ENCAPSULATION
// - Abstraction: Person is an abstract base class with pure virtual functions.
//   It defines a general contract for any user without revealing specifics.
// - Encapsulation: Protected data members with public getters and setters.
// ============================================================================

class Person {
protected:
    std::string id;
    std::string name;
    std::string phone;
    std::string email;
    std::string password;

public:
    // Constructor
    Person(std::string pId, std::string pName, std::string pPhone, std::string pEmail, std::string pPassword = "pass123");

    // Virtual Destructor (essential for polymorphic base classes)
    virtual ~Person() = default;

    // --- Pure Virtual Functions (Abstraction) ---
    virtual void displayProfile() const = 0;
    virtual std::string getRole() const = 0;

    // --- Getters & Setters (Encapsulation) ---
    std::string getId() const;
    std::string getName() const;
    std::string getPhone() const;
    std::string getEmail() const;
    std::string getPassword() const;

    void setName(const std::string& newName);
    void setPhone(const std::string& newPhone);
    void setEmail(const std::string& newEmail);
    void setPassword(const std::string& newPassword);
};

#endif // PERSON_H
