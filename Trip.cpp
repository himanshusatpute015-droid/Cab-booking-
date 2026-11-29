#include "Trip.h"
#include "UIAnimations.h"
#include <iomanip>
#include <ctime>

Trip::Trip(std::string pTripID, std::string pCustID, std::string pCustName,
           std::string pDriverID, std::string pDriverName, std::string pCabType,
           std::string pCabPlate, std::string pPickup, std::string pDrop,
           double pDistance, double pFare, TripStatus pStatus, std::string pTimestamp)
    : tripID(pTripID), customerID(pCustID), customerName(pCustName),
      driverID(pDriverID), driverName(pDriverName), cabType(pCabType),
      cabPlate(pCabPlate), pickupLocation(pPickup), dropLocation(pDrop),
      distanceKm(pDistance), fare(pFare), status(pStatus) {
    if (pTimestamp.empty()) {
        std::time_t now = std::time(nullptr);
        char buf[80];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        timestamp = std::string(buf);
    } else {
        timestamp = pTimestamp;
    }
}

std::string Trip::getTripID() const { return tripID; }
std::string Trip::getCustomerID() const { return customerID; }
std::string Trip::getCustomerName() const { return customerName; }
std::string Trip::getDriverID() const { return driverID; }
std::string Trip::getDriverName() const { return driverName; }
std::string Trip::getCabType() const { return cabType; }
std::string Trip::getCabPlate() const { return cabPlate; }
std::string Trip::getPickupLocation() const { return pickupLocation; }
std::string Trip::getDropLocation() const { return dropLocation; }
double Trip::getDistanceKm() const { return distanceKm; }
double Trip::getFare() const { return fare; }
TripStatus Trip::getStatus() const { return status; }

std::string Trip::getStatusString() const {
    switch (status) {
        case TripStatus::SCHEDULED: return "Scheduled";
        case TripStatus::IN_PROGRESS: return "In Progress";
        case TripStatus::COMPLETED: return "Completed";
        case TripStatus::CANCELLED: return "Cancelled";
        default: return "Unknown";
    }
}

std::string Trip::getTimestamp() const { return timestamp; }
void Trip::setStatus(TripStatus newStatus) { status = newStatus; }

// ============================================================================
// OPERATOR OVERLOADING IMPLEMENTATION (operator<<)
// ============================================================================
std::ostream& operator<<(std::ostream& os, const Trip& trip) {
    os << UI::BOLD_CYAN << "\n  +--------------------------------------------------------+\n";
    os << UI::BOLD_YELLOW << "  |                 OFFICIAL RIDE INVOICE                  |\n";
    os << UI::BOLD_CYAN << "  +--------------------------------------------------------+\n" << UI::RESET;
    os << "   Trip ID:       " << UI::BOLD_WHITE << trip.tripID << UI::RESET << "\n";
    os << "   Date & Time:   " << trip.timestamp << "\n";
    os << "   Customer:      " << trip.customerName << " (" << trip.customerID << ")\n";
    os << "   Driver:        " << trip.driverName << " (" << trip.driverID << ")\n";
    os << "   Cab:           " << trip.cabType << " [" << UI::BOLD_CYAN << trip.cabPlate << UI::RESET << "]\n";
    os << "   Pickup:        " << trip.pickupLocation << "\n";
    os << "   Destination:   " << trip.dropLocation << "\n";
    os << "   Distance:      " << std::fixed << std::setprecision(1) << trip.distanceKm << " km\n";
    os << "   Total Paid:    " << UI::BOLD_GREEN << "Rs " << std::fixed << std::setprecision(2) << trip.fare << UI::RESET << "\n";
    os << "   Status:        " << UI::BOLD_GREEN << trip.getStatusString() << UI::RESET << "\n";
    os << UI::BOLD_CYAN << "  +--------------------------------------------------------+\n" << UI::RESET;
    return os;
}
