#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Person.h"
#include <vector>

// ============================================================================
// OOP Pillar Demonstrated: INHERITANCE, ENCAPSULATION & POLYMORPHISM
// - Inheritance: Customer derives from Person (is-a relationship).
// - Encapsulation: Wallet balance is strictly controlled via getters/setters.
// - Runtime Polymorphism: Overrides displayProfile() and getRole().
// - Compile-time Polymorphism: Method overloading for addWalletBalance().
// ============================================================================

class Customer : public Person {
private:
    double walletBalance;
    double rating;
    std::vector<std::string> tripHistoryIDs;

public:
    // Constructor
    Customer(std::string pId, std::string pName, std::string pPhone, std::string pEmail, double initialWallet = 0.0, double pRating = 5.0);

    // Override pure virtual functions from Person (Runtime Polymorphism)
    void displayProfile() const override;
    std::string getRole() const override { return "Customer"; }

    // --- Encapsulation: Wallet Management ---
    double getWalletBalance() const;
    
    // Method Overloading (Compile-Time Polymorphism)
    void addWalletBalance(double amount);
    void addWalletBalance(double amount, const std::string& paymentMethod);

    bool deductWalletBalance(double amount);

    double getRating() const;
    void updateRating(double newRating);

    void addTripToHistory(const std::string& tripID);
    const std::vector<std::string>& getTripHistoryIDs() const;
};

#endif // CUSTOMER_H
