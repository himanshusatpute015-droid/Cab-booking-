#include "SedanCab.h"
#include "Exceptions.h"
#include <iomanip>

SedanCab::SedanCab(std::string pId, std::string pModel, std::string pPlate)
    : Cab(pId, pModel, pPlate, 100.00, 18.00, 4), comfortFee(40.00) {}

double SedanCab::calculateFare(double distanceKm) const {
    if (distanceKm <= 0.0) {
        throw InvalidInputException("Distance", "Trip distance must be positive.");
    }
    // Comfort Indian fare: Base fare (₹100) + Comfort Fee (₹40) + (Rate ₹18/km * Distance)
    return baseFare + comfortFee + (ratePerKm * distanceKm);
}

void SedanCab::displayCabDetails() const {
    std::cout << "[Sedan Cab] ID: " << cabID 
              << " | Model: " << model 
              << " | Plate: " << plateNumber 
              << " | Base: Rs " << std::fixed << std::setprecision(2) << baseFare 
              << " | Comfort Surcharge: Rs " << comfortFee
              << " | Rate/km: Rs " << ratePerKm 
              << " | Seats: " << capacity << "\n";
}
