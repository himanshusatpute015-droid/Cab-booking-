#ifndef CABFACTORY_H
#define CABFACTORY_H

#include "Cab.h"
#include <memory>
#include <string>

// ============================================================================
// DESIGN PATTERN: FACTORY PATTERN
// CabFactory simplifies object creation by constructing concrete Cab types
// (MiniCab, SedanCab, SUVCab) dynamically without exposing creation logic.
// ============================================================================

enum class CabType {
    MINI,
    SEDAN,
    SUV
};

class CabFactory {
public:
    static std::shared_ptr<Cab> createCab(CabType type, const std::string& id, const std::string& model, const std::string& plate);
    static std::shared_ptr<Cab> createCabFromString(const std::string& typeStr, const std::string& id, const std::string& model, const std::string& plate);
};

#endif // CABFACTORY_H
