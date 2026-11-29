#include "Cab.h"
#include "Exceptions.h"

Cab::Cab(std::string pId, std::string pModel, std::string pPlate, double pBaseFare, double pRatePerKm, int pCapacity)
    : cabID(pId), model(pModel), plateNumber(pPlate), baseFare(pBaseFare), 
      ratePerKm(pRatePerKm), capacity(pCapacity), isBooked(false) {
    if (pBaseFare < 0.0 || pRatePerKm < 0.0) {
        throw InvalidInputException("Cab Pricing", "Base fare and rate per km must be non-negative.");
    }
}

std::string Cab::getCabID() const { return cabID; }
std::string Cab::getModel() const { return model; }
std::string Cab::getPlateNumber() const { return plateNumber; }
double Cab::getBaseFare() const { return baseFare; }
double Cab::getRatePerKm() const { return ratePerKm; }
int Cab::getCapacity() const { return capacity; }
bool Cab::getIsBooked() const { return isBooked; }
void Cab::setIsBooked(bool booked) { isBooked = booked; }
