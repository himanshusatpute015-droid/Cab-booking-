#include "Driver.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>

Driver::Driver(std::string pId, std::string pName, std::string pPhone, std::string pEmail, 
               std::string pLicense, std::string pLocation, std::string pCabID, double pRating)
    : Person(pId, pName, pPhone, pEmail), licenseNumber(pLicense), isAvailable(true),
      currentLocation(pLocation), totalEarnings(0.0), rating(pRating), assignedCabID(pCabID) {
    if (pLicense.empty()) {
        throw InvalidInputException("License", "Driver license number cannot be empty.");
    }
}

void Driver::displayProfile() const {
    std::cout << "\n=========================================\n";
    std::cout << "           DRIVER PROFILE                \n";
    std::cout << "=========================================\n";
    std::cout << " Driver ID:      " << id << "\n";
    std::cout << " Name:           " << name << "\n";
    std::cout << " Phone:          " << phone << "\n";
    std::cout << " License No:     " << licenseNumber << "\n";
    std::cout << " Location:       " << currentLocation << "\n";
    std::cout << " Cab Assigned:   " << (assignedCabID.empty() ? "None" : assignedCabID) << "\n";
    std::cout << " Status:         " << (isAvailable ? "Available" : "On Trip") << "\n";
    std::cout << " Rating:         " << rating << " / 5.0\n";
    std::cout << " Earnings:      Rs " << std::fixed << std::setprecision(2) << totalEarnings << "\n";
    std::cout << "=========================================\n";
}

std::string Driver::getLicenseNumber() const { return licenseNumber; }
bool Driver::getAvailability() const { return isAvailable; }
void Driver::setAvailability(bool available) { isAvailable = available; }

std::string Driver::getCurrentLocation() const { return currentLocation; }
void Driver::setCurrentLocation(const std::string& location) { currentLocation = location; }

double Driver::getTotalEarnings() const { return totalEarnings; }
void Driver::addEarnings(double amount) {
    if (amount < 0.0) {
        throw InvalidInputException("Earnings", "Earnings added cannot be negative.");
    }
    totalEarnings += amount;
}

double Driver::getRating() const { return rating; }
void Driver::updateRating(double newRating) {
    if (newRating < 1.0 || newRating > 5.0) {
        throw InvalidInputException("Rating", "Rating must be between 1.0 and 5.0");
    }
    rating = (rating + newRating) / 2.0;
}

std::string Driver::getAssignedCabID() const { return assignedCabID; }
void Driver::setAssignedCabID(const std::string& cabID) { assignedCabID = cabID; }

void Driver::addCompletedTrip(const std::string& tripID) {
    completedTripIDs.push_back(tripID);
}

const std::vector<std::string>& Driver::getCompletedTripIDs() const {
    return completedTripIDs;
}
