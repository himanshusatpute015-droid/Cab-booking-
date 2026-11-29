#include "Customer.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>

Customer::Customer(std::string pId, std::string pName, std::string pPhone, std::string pEmail, double initialWallet, double pRating)
    : Person(pId, pName, pPhone, pEmail), walletBalance(initialWallet), rating(pRating) {
    if (initialWallet < 0.0) {
        throw InvalidInputException("Wallet", "Initial wallet balance cannot be negative.");
    }
}

void Customer::displayProfile() const {
    std::cout << "\n=========================================\n";
    std::cout << "          CUSTOMER PROFILE               \n";
    std::cout << "=========================================\n";
    std::cout << " ID:             " << id << "\n";
    std::cout << " Name:           " << name << "\n";
    std::cout << " Phone:          " << phone << "\n";
    std::cout << " Email:          " << email << "\n";
    std::cout << " Wallet Balance: Rs " << std::fixed << std::setprecision(2) << walletBalance << "\n";
    std::cout << " Rating:         " << rating << " / 5.0\n";
    std::cout << " Total Trips:    " << tripHistoryIDs.size() << "\n";
    std::cout << "=========================================\n";
}

double Customer::getWalletBalance() const {
    return walletBalance;
}

// Compile-Time Polymorphism (Method Overloading: Version 1)
void Customer::addWalletBalance(double amount) {
    if (amount <= 0.0) {
        throw InvalidInputException("Wallet Deposit", "Amount to deposit must be positive.");
    }
    walletBalance += amount;
}

// Compile-Time Polymorphism (Method Overloading: Version 2 with payment method)
void Customer::addWalletBalance(double amount, const std::string& paymentMethod) {
    if (amount <= 0.0) {
        throw InvalidInputException("Wallet Deposit", "Amount to deposit must be positive.");
    }
    walletBalance += amount;
    std::cout << "[Payment Gateway] Recharged Rs " << amount << " via " << paymentMethod << " successfully.\n";
}

bool Customer::deductWalletBalance(double amount) {
    if (amount > walletBalance) {
        throw InsufficientBalanceException(amount, walletBalance);
    }
    walletBalance -= amount;
    return true;
}

double Customer::getRating() const {
    return rating;
}

void Customer::updateRating(double newRating) {
    if (newRating < 1.0 || newRating > 5.0) {
        throw InvalidInputException("Rating", "Rating must be between 1.0 and 5.0");
    }
    // Simple running average estimation
    rating = (rating + newRating) / 2.0;
}

void Customer::addTripToHistory(const std::string& tripID) {
    tripHistoryIDs.push_back(tripID);
}

const std::vector<std::string>& Customer::getTripHistoryIDs() const {
    return tripHistoryIDs;
}
