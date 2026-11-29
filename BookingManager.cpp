#include "BookingManager.h"
#include "Exceptions.h"
#include "UIAnimations.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

// Initialize static singleton instance pointer
BookingManager* BookingManager::instance = nullptr;

BookingManager::BookingManager() {
    loadData();
    if (customers.empty() && drivers.empty()) {
        initializeDefaultData();
    }
}

BookingManager::~BookingManager() {
    saveData();
}

BookingManager* BookingManager::getInstance() {
    if (instance == nullptr) {
        instance = new BookingManager();
    }
    return instance;
}

void BookingManager::initializeDefaultData() {
    // Populate Cabs using CabFactory (Factory Pattern)
    cabs.push_back(CabFactory::createCab(CabType::MINI, "CAB101", "Maruti WagonR", "DL-01-MN-101"));
    cabs.push_back(CabFactory::createCab(CabType::MINI, "CAB102", "Hyundai Santro", "DL-01-MN-102"));
    cabs.push_back(CabFactory::createCab(CabType::SEDAN, "CAB201", "Honda Amaze", "DL-01-SD-201"));
    cabs.push_back(CabFactory::createCab(CabType::SEDAN, "CAB202", "Maruti Dzire", "DL-01-SD-202"));
    cabs.push_back(CabFactory::createCab(CabType::SUV, "CAB301", "Toyota Innova", "DL-01-SV-301"));
    cabs.push_back(CabFactory::createCab(CabType::SUV, "CAB302", "Mahindra XUV700", "DL-01-SV-302"));

    // Populate Drivers with Indian locations
    drivers.push_back(std::make_shared<Driver>("DRV101", "Rajesh Kumar", "9811223344", "rajesh@cabs.in", "DL-98211", "Connaught Place", "CAB101", 4.9));
    drivers.push_back(std::make_shared<Driver>("DRV102", "Amit Sharma", "9822334455", "amit@cabs.in", "DL-54321", "MG Road Metro", "CAB102", 4.8));
    drivers.push_back(std::make_shared<Driver>("DRV201", "Suresh Verma", "9833445566", "suresh@cabs.in", "DL-11223", "Marine Drive", "CAB201", 4.95));
    drivers.push_back(std::make_shared<Driver>("DRV202", "Vikram Singh", "9844556677", "vikram@cabs.in", "DL-44556", "Cyber City", "CAB202", 4.7));
    drivers.push_back(std::make_shared<Driver>("DRV301", "Ramesh Patel", "9855667788", "ramesh@cabs.in", "DL-77889", "Hitec City", "CAB301", 4.85));
    drivers.push_back(std::make_shared<Driver>("DRV302", "Sunil Yadav", "9866778899", "sunil@cabs.in", "DL-99001", "IGI Airport", "CAB302", 5.0));

    // Populate Sample Demo Customers with Indian Names & Rupee Wallet Balances
    customers.push_back(std::make_shared<Customer>("CUST101", "Rahul Sharma", "9876543210", "rahul.sharma@gmail.com", 1500.00, 4.9));
    customers.push_back(std::make_shared<Customer>("CUST102", "Priya Patel", "9876543211", "priya.patel@gmail.com", 1250.50, 4.8));
    customers.push_back(std::make_shared<Customer>("CUST103", "Himanshu Satpute", "7249511721", "himanshu@gmail.com", 800.00, 5.0));
    customers.push_back(std::make_shared<Customer>("CUST104", "Ananya Deshmukh", "9834352901", "ananya.deshmukh@gmail.com", 3000.00, 5.0));

    saveData();
}

void BookingManager::saveData() {
    // Save Customers
    std::ofstream custFile("customers.csv");
    if (custFile.is_open()) {
        for (const auto& c : customers) {
            custFile << c->getId() << "," << c->getName() << "," << c->getPhone() << ","
                     << c->getEmail() << "," << c->getWalletBalance() << "," << c->getRating() << "\n";
        }
        custFile.close();
    }

    // Save Drivers
    std::ofstream drvFile("drivers.csv");
    if (drvFile.is_open()) {
        for (const auto& d : drivers) {
            drvFile << d->getId() << "," << d->getName() << "," << d->getPhone() << ","
                    << d->getEmail() << "," << d->getLicenseNumber() << "," << d->getCurrentLocation()
                    << "," << d->getAssignedCabID() << "," << (d->getAvailability() ? "1" : "0")
                    << "," << d->getTotalEarnings() << "," << d->getRating() << "\n";
        }
        drvFile.close();
    }

    // Save Cabs
    std::ofstream cabFile("cabs.csv");
    if (cabFile.is_open()) {
        for (const auto& cb : cabs) {
            cabFile << cb->getCabType() << "," << cb->getCabID() << "," << cb->getModel() << ","
                    << cb->getPlateNumber() << "," << (cb->getIsBooked() ? "1" : "0") << "\n";
        }
        cabFile.close();
    }

    // Save Trips
    std::ofstream tripFile("trips.csv");
    if (tripFile.is_open()) {
        for (const auto& t : trips) {
            tripFile << t.getTripID() << "," << t.getCustomerID() << "," << t.getCustomerName() << ","
                     << t.getDriverID() << "," << t.getDriverName() << "," << t.getCabType() << ","
                     << t.getCabPlate() << "," << t.getPickupLocation() << "," << t.getDropLocation() << ","
                     << t.getDistanceKm() << "," << t.getFare() << "," << static_cast<int>(t.getStatus()) << ","
                     << t.getTimestamp() << "\n";
        }
        tripFile.close();
    }
}

void BookingManager::loadData() {
    // Load Customers
    std::ifstream custFile("customers.csv");
    if (custFile.is_open()) {
        customers.clear();
        std::string line;
        while (std::getline(custFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string id, name, phone, email, walletStr, ratingStr;
            if (std::getline(ss, id, ',') && std::getline(ss, name, ',') &&
                std::getline(ss, phone, ',') && std::getline(ss, email, ',') &&
                std::getline(ss, walletStr, ',') && std::getline(ss, ratingStr, ',')) {
                customers.push_back(std::make_shared<Customer>(id, name, phone, email, std::stod(walletStr), std::stod(ratingStr)));
            }
        }
        custFile.close();
    }

    // Load Cabs
    std::ifstream cabFile("cabs.csv");
    if (cabFile.is_open()) {
        cabs.clear();
        std::string line;
        while (std::getline(cabFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string type, id, model, plate, bookedStr;
            if (std::getline(ss, type, ',') && std::getline(ss, id, ',') &&
                std::getline(ss, model, ',') && std::getline(ss, plate, ',') &&
                std::getline(ss, bookedStr, ',')) {
                auto cab = CabFactory::createCabFromString(type, id, model, plate);
                cab->setIsBooked(bookedStr == "1");
                cabs.push_back(cab);
            }
        }
        cabFile.close();
    }

    // Load Drivers
    std::ifstream drvFile("drivers.csv");
    if (drvFile.is_open()) {
        drivers.clear();
        std::string line;
        while (std::getline(drvFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string id, name, phone, email, license, loc, cabId, availStr, earnStr, ratingStr;
            if (std::getline(ss, id, ',') && std::getline(ss, name, ',') &&
                std::getline(ss, phone, ',') && std::getline(ss, email, ',') &&
                std::getline(ss, license, ',') && std::getline(ss, loc, ',') &&
                std::getline(ss, cabId, ',') && std::getline(ss, availStr, ',') &&
                std::getline(ss, earnStr, ',') && std::getline(ss, ratingStr, ',')) {
                auto driver = std::make_shared<Driver>(id, name, phone, email, license, loc, cabId, std::stod(ratingStr));
                driver->setAvailability(availStr == "1");
                driver->addEarnings(std::stod(earnStr));
                drivers.push_back(driver);
            }
        }
        drvFile.close();
    }

    // Load Trips
    std::ifstream tripFile("trips.csv");
    if (tripFile.is_open()) {
        trips.clear();
        std::string line;
        while (std::getline(tripFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string tripId, custId, custName, drvId, drvName, cabType, plate, pickup, drop, distStr, fareStr, statusStr, timeStr;
            if (std::getline(ss, tripId, ',') && std::getline(ss, custId, ',') &&
                std::getline(ss, custName, ',') && std::getline(ss, drvId, ',') &&
                std::getline(ss, drvName, ',') && std::getline(ss, cabType, ',') &&
                std::getline(ss, plate, ',') && std::getline(ss, pickup, ',') &&
                std::getline(ss, drop, ',') && std::getline(ss, distStr, ',') &&
                std::getline(ss, fareStr, ',') && std::getline(ss, statusStr, ',') &&
                std::getline(ss, timeStr, ',')) {
                Trip t(tripId, custId, custName, drvId, drvName, cabType, plate, pickup, drop,
                       std::stod(distStr), std::stod(fareStr), static_cast<TripStatus>(std::stoi(statusStr)), timeStr);
                trips.push_back(t);
            }
        }
        tripFile.close();
    }
}

std::shared_ptr<Customer> BookingManager::registerCustomer(const std::string& name, const std::string& phone, const std::string& email, double initialWallet) {
    std::string newID = "CUST" + std::to_string(101 + customers.size());
    auto newCust = std::make_shared<Customer>(newID, name, phone, email, initialWallet);
    customers.push_back(newCust);
    saveData();
    return newCust;
}

std::shared_ptr<Customer> BookingManager::loginCustomer(const std::string& customerID) {
    for (const auto& c : customers) {
        if (c->getId() == customerID) {
            return c;
        }
    }
    return nullptr;
}

std::shared_ptr<Customer> BookingManager::findCustomerByPhone(const std::string& phone) {
    for (const auto& c : customers) {
        if (c->getPhone() == phone) {
            return c;
        }
    }
    return nullptr;
}

const std::vector<std::shared_ptr<Customer>>& BookingManager::getAllCustomers() const {
    return customers;
}

std::shared_ptr<Driver> BookingManager::registerDriver(const std::string& name, const std::string& phone, const std::string& email,
                                                       const std::string& license, const std::string& model, const std::string& plate,
                                                       const std::string& category, const std::string& location) {
    std::string newDriverID = "DRV" + std::to_string(101 + drivers.size());
    std::string newCabID = "CAB" + std::to_string(101 + cabs.size());

    // Create Cab using Factory
    auto cab = CabFactory::createCabFromString(category, newCabID, model, plate);
    cabs.push_back(cab);

    // Create Driver
    auto driver = std::make_shared<Driver>(newDriverID, name, phone, email, license, location, newCabID, 5.0);
    drivers.push_back(driver);

    saveData();
    return driver;
}

void BookingManager::addDriver(std::shared_ptr<Driver> driver) {
    drivers.push_back(driver);
    saveData();
}

void BookingManager::addCab(std::shared_ptr<Cab> cab) {
    cabs.push_back(cab);
    saveData();
}

const std::vector<std::shared_ptr<Driver>>& BookingManager::getAllDrivers() const {
    return drivers;
}

const std::vector<std::shared_ptr<Cab>>& BookingManager::getAllCabs() const {
    return cabs;
}

std::shared_ptr<Cab> BookingManager::findCabByID(const std::string& cabID) {
    for (const auto& c : cabs) {
        if (c->getCabID() == cabID) return c;
    }
    return nullptr;
}

std::shared_ptr<Driver> BookingManager::findDriverByID(const std::string& driverID) {
    for (const auto& d : drivers) {
        if (d->getId() == driverID) return d;
    }
    return nullptr;
}

std::shared_ptr<Driver> BookingManager::findAvailableDriverForCabType(const std::string& cabTypeCategory) {
    std::string target = cabTypeCategory;
    std::transform(target.begin(), target.end(), target.begin(), ::tolower);

    for (const auto& d : drivers) {
        if (d->getAvailability() && !d->getAssignedCabID().empty()) {
            auto cab = findCabByID(d->getAssignedCabID());
            if (cab && !cab->getIsBooked()) {
                std::string cType = cab->getCabType();
                std::transform(cType.begin(), cType.end(), cType.begin(), ::tolower);
                if (cType.find(target) != std::string::npos || target.find(cType) != std::string::npos) {
                    return d;
                }
            }
        }
    }
    return nullptr;
}

double BookingManager::estimateFare(const std::string& cabTypeCategory, double distanceKm) {
    std::string target = cabTypeCategory;
    std::transform(target.begin(), target.end(), target.begin(), ::tolower);

    for (const auto& c : cabs) {
        std::string cType = c->getCabType();
        std::transform(cType.begin(), cType.end(), cType.begin(), ::tolower);
        if (cType.find(target) != std::string::npos) {
            return c->calculateFare(distanceKm);
        }
    }
    
    auto tempCab = CabFactory::createCabFromString(cabTypeCategory, "TEMP", "Temp Model", "TEMP-00");
    return tempCab->calculateFare(distanceKm);
}

Trip BookingManager::bookRide(const std::string& customerID, const std::string& cabTypeCategory,
                              const std::string& pickup, const std::string& destination, double distanceKm) {
    auto customer = loginCustomer(customerID);
    if (!customer) {
        throw InvalidInputException("Customer ID", "Customer not found in the system.");
    }

    auto driver = findAvailableDriverForCabType(cabTypeCategory);
    if (!driver) {
        throw NoDriverAvailableException(cabTypeCategory);
    }

    auto cab = findCabByID(driver->getAssignedCabID());
    if (!cab) {
        throw NoDriverAvailableException(cabTypeCategory + " (Cab not linked)");
    }

    double totalFare = cab->calculateFare(distanceKm);

    if (customer->getWalletBalance() < totalFare) {
        throw InsufficientBalanceException(totalFare, customer->getWalletBalance());
    }

    driver->setAvailability(false);
    cab->setIsBooked(true);

    customer->deductWalletBalance(totalFare);
    driver->addEarnings(totalFare * 0.85); // Driver receives 85% share

    std::string tripID = "TRIP" + std::to_string(1001 + trips.size());
    Trip trip(tripID, customer->getId(), customer->getName(),
              driver->getId(), driver->getName(), cab->getCabType(),
              cab->getPlateNumber(), pickup, destination, distanceKm, totalFare);

    customer->addTripToHistory(tripID);
    driver->addCompletedTrip(tripID);
    trips.push_back(trip);

    driver->setCurrentLocation(destination);

    saveData();
    return trip;
}

std::vector<Trip> BookingManager::getCustomerTripHistory(const std::string& customerID) const {
    std::vector<Trip> result;
    for (const auto& t : trips) {
        if (t.getCustomerID() == customerID) {
            result.push_back(t);
        }
    }
    return result;
}

std::vector<Trip> BookingManager::getDriverTripHistory(const std::string& driverID) const {
    std::vector<Trip> result;
    for (const auto& t : trips) {
        if (t.getDriverID() == driverID) {
            result.push_back(t);
        }
    }
    return result;
}

const std::vector<Trip>& BookingManager::getAllTrips() const {
    return trips;
}
