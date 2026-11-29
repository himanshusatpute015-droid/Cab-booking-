#ifndef TRIP_H
#define TRIP_H

#include <string>
#include <iostream>

// ============================================================================
// OOP Concept Demonstrated: OPERATOR OVERLOADING & ENCAPSULATION
// - Overloads std::ostream operator<< for elegant formatting of receipts.
// - Encapsulates all ride telemetry, pricing, and timestamp data.
// ============================================================================

enum class TripStatus {
    SCHEDULED,
    IN_PROGRESS,
    COMPLETED,
    CANCELLED
};

class Trip {
private:
    std::string tripID;
    std::string customerID;
    std::string customerName;
    std::string driverID;
    std::string driverName;
    std::string cabType;
    std::string cabPlate;
    std::string pickupLocation;
    std::string dropLocation;
    double distanceKm;
    double fare;
    TripStatus status;
    std::string timestamp;

public:
    Trip(std::string pTripID, std::string pCustID, std::string pCustName,
         std::string pDriverID, std::string pDriverName, std::string pCabType,
         std::string pCabPlate, std::string pPickup, std::string pDrop,
         double pDistance, double pFare, TripStatus pStatus = TripStatus::COMPLETED,
         std::string pTimestamp = "");

    // Getters
    std::string getTripID() const;
    std::string getCustomerID() const;
    std::string getCustomerName() const;
    std::string getDriverID() const;
    std::string getDriverName() const;
    std::string getCabType() const;
    std::string getCabPlate() const;
    std::string getPickupLocation() const;
    std::string getDropLocation() const;
    double getDistanceKm() const;
    double getFare() const;
    TripStatus getStatus() const;
    std::string getStatusString() const;
    std::string getTimestamp() const;

    void setStatus(TripStatus newStatus);

    // Operator Overloading (Compile-Time Polymorphism)
    friend std::ostream& operator<<(std::ostream& os, const Trip& trip);
};

#endif // TRIP_H
