#ifndef SEDANCAB_H
#define SEDANCAB_H

#include "Cab.h"

// ============================================================================
// OOP Pillar Demonstrated: INHERITANCE & POLYMORPHISM
// - SedanCab inherits from Cab.
// - Provides sedan-specific comfort pricing logic.
// ============================================================================

class SedanCab : public Cab {
private:
    double comfortFee;

public:
    SedanCab(std::string pId, std::string pModel, std::string pPlate);

    double calculateFare(double distanceKm) const override;
    std::string getCabType() const override { return "Sedan (Comfort)"; }
    void displayCabDetails() const override;
};

#endif // SEDANCAB_H
