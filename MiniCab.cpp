#include "MiniCab.h"
#include "Exceptions.h"
#include <iomanip>

MiniCab::MiniCab(std::string pId, std::string pModel, std::string pPlate)
    : Cab(pId, pModel, pPlate, 50.00, 12.00, 4) {}

double MiniCab::calculateFare(double distanceKm) const {
    if (distanceKm <= 0.0) {
        throw InvalidInputException("Distance", "Trip distance must be positive.");
    }
    // Economy Indian fare: Base fare (₹50) + (Rate ₹12/km * Distance)
    return baseFare + (ratePerKm * distanceKm);
}

void MiniCab::displayCabDetails() const {
    std::cout << "[Mini Cab] ID: " << cabID 
              << " | Model: " << model 
              << " | Plate: " << plateNumber 
              << " | Base: Rs " << std::fixed << std::setprecision(2) << baseFare 
              << " | Rate/km: Rs " << ratePerKm 
              << " | Seats: " << capacity << "\n";
}
