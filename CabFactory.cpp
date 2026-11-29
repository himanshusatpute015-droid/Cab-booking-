#include "CabFactory.h"
#include "MiniCab.h"
#include "SedanCab.h"
#include "SUVCab.h"
#include "Exceptions.h"
#include <algorithm>

std::shared_ptr<Cab> CabFactory::createCab(CabType type, const std::string& id, const std::string& model, const std::string& plate) {
    switch (type) {
        case CabType::MINI:
            return std::make_shared<MiniCab>(id, model, plate);
        case CabType::SEDAN:
            return std::make_shared<SedanCab>(id, model, plate);
        case CabType::SUV:
            return std::make_shared<SUVCab>(id, model, plate);
        default:
            throw InvalidInputException("Cab Factory", "Unknown Cab Type requested.");
    }
}

std::shared_ptr<Cab> CabFactory::createCabFromString(const std::string& typeStr, const std::string& id, const std::string& model, const std::string& plate) {
    std::string t = typeStr;
    std::transform(t.begin(), t.end(), t.begin(), ::tolower);

    if (t.find("mini") != std::string::npos) {
        return createCab(CabType::MINI, id, model, plate);
    } else if (t.find("sedan") != std::string::npos) {
        return createCab(CabType::SEDAN, id, model, plate);
    } else if (t.find("suv") != std::string::npos) {
        return createCab(CabType::SUV, id, model, plate);
    }
    throw InvalidInputException("Cab Factory", "Invalid cab category string: " + typeStr);
}
