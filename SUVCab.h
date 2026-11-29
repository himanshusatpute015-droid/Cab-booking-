#ifndef SUVCAB_H
#define SUVCAB_H

#include "Cab.h"

// ============================================================================
// OOP Pillar Demonstrated: INHERITANCE & POLYMORPHISM
// - SUVCab inherits from Cab.
// - Provides SUV-specific large group capacity pricing logic.
// ============================================================================

class SUVCab : public Cab {
private:
    double xlGroupFee;

public:
    SUVCab(std::string pId, std::string pModel, std::string pPlate);

    double calculateFare(double distanceKm) const override;
    std::string getCabType() const override { return "SUV (7-Seater)"; }
    void displayCabDetails() const override;
};

#endif // SUVCAB_H
