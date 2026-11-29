#ifndef BOOKINGMANAGER_H
#define BOOKINGMANAGER_H

#include "Customer.h"
#include "Driver.h"
#include "Cab.h"
#include "Trip.h"
#include "CabFactory.h"
#include <vector>
#include <memory>
#include <map>
#include <string>

// ============================================================================
// DESIGN PATTERN: SINGLETON PATTERN & COMPOSITION/AGGREGATION
// - Singleton: Ensures exactly ONE instance of BookingManager manages fleet.
// - STL Containers: Uses vector, map, smart pointers (std::shared_ptr) to
//   aggregate Customers, Drivers, Cabs, and Trips.
// ============================================================================

class BookingManager {
private:
    std::vector<std::shared_ptr<Customer>> customers;
    std::vector<std::shared_ptr<Driver>> drivers;
    std::vector<std::shared_ptr<Cab>> cabs;
    std::vector<Trip> trips;

    // Singleton Instance
    static BookingManager* instance;

    // Private Constructor & Destructor for Singleton
    BookingManager();
    ~BookingManager();

    // Prevent Copying
    BookingManager(const BookingManager&) = delete;
    BookingManager& operator=(const BookingManager&) = delete;

public:
    // Singleton Accessor
    static BookingManager* getInstance();

    // Setup Default Data if files don't exist
    void initializeDefaultData();

    // Data Persistence (CSV File Handling)
    void saveData();
    void loadData();

    // Customer Operations
    std::shared_ptr<Customer> registerCustomer(const std::string& name, const std::string& phone, const std::string& email, double initialWallet);
    std::shared_ptr<Customer> loginCustomer(const std::string& customerID);
    std::shared_ptr<Customer> findCustomerByPhone(const std::string& phone);
    const std::vector<std::shared_ptr<Customer>>& getAllCustomers() const;

    // Driver & Cab Fleet Operations
    std::shared_ptr<Driver> registerDriver(const std::string& name, const std::string& phone, const std::string& email,
                                           const std::string& license, const std::string& model, const std::string& plate,
                                           const std::string& category, const std::string& location = "Pune City Center");
    void addDriver(std::shared_ptr<Driver> driver);
    void addCab(std::shared_ptr<Cab> cab);
    const std::vector<std::shared_ptr<Driver>>& getAllDrivers() const;
    const std::vector<std::shared_ptr<Cab>>& getAllCabs() const;
    std::shared_ptr<Cab> findCabByID(const std::string& cabID);
    std::shared_ptr<Driver> findDriverByID(const std::string& driverID);
    std::shared_ptr<Driver> findAvailableDriverForCabType(const std::string& cabTypeCategory);

    // Booking Core Workflow
    double estimateFare(const std::string& cabTypeCategory, double distanceKm);
    Trip bookRide(const std::string& customerID, const std::string& cabTypeCategory, 
                  const std::string& pickup, const std::string& destination, double distanceKm);

    // History & Telemetry
    std::vector<Trip> getCustomerTripHistory(const std::string& customerID) const;
    std::vector<Trip> getDriverTripHistory(const std::string& driverID) const;
    const std::vector<Trip>& getAllTrips() const;
};

#endif // BOOKINGMANAGER_H
