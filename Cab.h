#ifndef CAB_H
#define CAB_H

#include <string>
#include <iostream>

// ============================================================================
// OOP Pillar Demonstrated: ABSTRACTION & POLYMORPHISM (RUNTIME)
// - Abstract Base Class: Cab defines the interface for all cab categories.
// - Pure Virtual Function: calculateFare() forces every derived cab class
//   to implement its own specific fare calculation formula.
// ============================================================================

class Cab {
protected:
    std::string cabID;
    std::string model;
    std::string plateNumber;
    double baseFare;
    double ratePerKm;
    int capacity;
    bool isBooked;

public:
    Cab(std::string pId, std::string pModel, std::string pPlate, double pBaseFare, double pRatePerKm, int pCapacity);
    virtual ~Cab() = default;

    // --- Pure Virtual Functions (Abstraction & Polymorphism) ---
    virtual double calculateFare(double distanceKm) const = 0;
    virtual std::string getCabType() const = 0;
    virtual void displayCabDetails() const = 0;

    // --- Getters & Setters (Encapsulation) ---
    std::string getCabID() const;
    std::string getModel() const;
    std::string getPlateNumber() const;
    double getBaseFare() const;
    double getRatePerKm() const;
    int getCapacity() const;
    bool getIsBooked() const;
    void setIsBooked(bool booked);
};

#endif // CAB_H
