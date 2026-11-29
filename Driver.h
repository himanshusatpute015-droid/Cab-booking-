#ifndef DRIVER_H
#define DRIVER_H

#include "Person.h"
#include <vector>

// ============================================================================
// OOP Pillar Demonstrated: INHERITANCE & ENCAPSULATION
// - Driver inherits from Person.
// - Manages driver status (Available, On-Trip), assigned cab ID, location, earnings.
// ============================================================================

class Driver : public Person {
private:
    std::string licenseNumber;
    bool isAvailable;
    std::string currentLocation;
    double totalEarnings;
    double rating;
    std::string assignedCabID;
    std::vector<std::string> completedTripIDs;

public:
    Driver(std::string pId, std::string pName, std::string pPhone, std::string pEmail, 
           std::string pLicense, std::string pLocation, std::string pCabID = "", double pRating = 5.0);

    // Override pure virtual functions from Person
    void displayProfile() const override;
    std::string getRole() const override { return "Driver"; }

    // --- Getters & Setters ---
    std::string getLicenseNumber() const;
    bool getAvailability() const;
    void setAvailability(bool available);

    std::string getCurrentLocation() const;
    void setCurrentLocation(const std::string& location);

    double getTotalEarnings() const;
    void addEarnings(double amount);

    double getRating() const;
    void updateRating(double newRating);

    std::string getAssignedCabID() const;
    void setAssignedCabID(const std::string& cabID);

    void addCompletedTrip(const std::string& tripID);
    const std::vector<std::string>& getCompletedTripIDs() const;
};

#endif // DRIVER_H
