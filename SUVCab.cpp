#include "SUVCab.h"
#include "Exceptions.h"
#include <iomanip>

SUVCab::SUVCab(std::string pId, std::string pModel, std::string pPlate)
    : Cab(pId, pModel, pPlate, 180.00, 25.00, 7), xlGroupFee(70.00) {}

double SUVCab::calculateFare(double distanceKm) const {
    if (distanceKm <= 0.0) {
        throw InvalidInputException("Distance", "Trip distance must be positive.");
    }
    // SUV Indian fare: Base fare (₹180) + XL Fee (₹70) + (Rate ₹25/km * Distance)
    return baseFare + xlGroupFee + (ratePerKm * distanceKm);
}

void SUVCab::displayCabDetails() const {
    std::cout << "[SUV Cab]   ID: " << cabID 
              << " | Model: " << model 
              << " | Plate: " << plateNumber 
              << " | Base: Rs " << std::fixed << std::setprecision(2) << baseFare 
              << " | XL Surcharge: Rs " << xlGroupFee
              << " | Rate/km: Rs " << ratePerKm 
              << " | Seats: " << capacity << "\n";
}
