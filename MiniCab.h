#ifndef MINICAB_H
#define MINICAB_H

#include "Cab.h"

// ============================================================================
// OOP Pillar Demonstrated: INHERITANCE & POLYMORPHISM
// - MiniCab inherits from Cab.
// - Overrides calculateFare(), getCabType(), displayCabDetails() to demonstrate
//   runtime polymorphic behavior.
// ============================================================================

class MiniCab : public Cab {
public:
    MiniCab(std::string pId, std::string pModel, std::string pPlate);

    // Dynamic Fare Calculation Override (Runtime Polymorphism)
    double calculateFare(double distanceKm) const override;
    std::string getCabType() const override { return "Mini (Economy)"; }
    void displayCabDetails() const override;
};

#endif // MINICAB_H
