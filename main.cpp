#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <iomanip>
#include "BookingManager.h"
#include "UIAnimations.h"
#include "Exceptions.h"

// ============================================================================
// CAB EXPRESS - SMART URBAN MOBILITY CONSOLE INTERFACE
// Beautiful, user-friendly CLI with customer/driver portals & admin telemetry.
// ============================================================================

void handleCustomerPortal(BookingManager* manager);
void handleDriverPortal(BookingManager* manager);
void handleAdminPortal(BookingManager* manager);

int main() {
    // Initialize Windows Virtual Terminal ANSI colors & settings
    UI::initTerminal();

    BookingManager* manager = BookingManager::getInstance();

    UI::printBanner();
    UI::typewriterPrint("  Initializing Urban Mobility Core Network...\n", 15);
    UI::showSpinner("Syncing active driver locations & cab fleet", 800);

    bool running = true;
    while (running) {
        UI::printHeader("MAIN NAVIGATION MENU");
        std::cout << "  " << UI::BOLD_CYAN << "[1]" << UI::BOLD_WHITE << " Customer Portal    " << UI::GRAY << "--> Book Rides, Recharge Wallet & View History" << UI::RESET << "\n";
        std::cout << "  " << UI::BOLD_CYAN << "[2]" << UI::BOLD_WHITE << " Driver Portal      " << UI::GRAY << "--> Manage Status, Active Location & Earnings" << UI::RESET << "\n";
        std::cout << "  " << UI::BOLD_CYAN << "[3]" << UI::BOLD_WHITE << " Admin Dashboard    " << UI::GRAY << "--> Fleet Telemetry, Customers & Driver Roster" << UI::RESET << "\n";
        std::cout << "  " << UI::BOLD_RED  << "[4]" << UI::BOLD_WHITE << " Exit Application   " << UI::GRAY << "--> Save All Telemetry Data & Exit" << UI::RESET << "\n";
        UI::printDivider();
        std::cout << UI::BOLD_YELLOW << "  Select menu option [1-4]: " << UI::RESET;

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                running = false;
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << UI::BOLD_RED << "\n  [ERROR] Invalid input! Please enter a number between 1 and 4.\n" << UI::RESET;
            UI::pauseConsole();
            continue;
        }

        switch (choice) {
            case 1:
                handleCustomerPortal(manager);
                break;
            case 2:
                handleDriverPortal(manager);
                break;
            case 3:
                handleAdminPortal(manager);
                break;
            case 4:
                running = false;
                UI::showProgressBar("Saving network state & trips to CSV files", 1000);
                UI::typewriterPrint("\n  Thank you for using Cab Express India! Have a safe trip.\n\n", 20);
                break;
            default:
                std::cout << UI::BOLD_RED << "\n  [ERROR] Option not recognized! Select between 1 and 4.\n" << UI::RESET;
                UI::pauseConsole();
                break;
        }
    }

    return 0;
}

// ============================================================================
// CUSTOMER PORTAL WORKFLOW
// ============================================================================
void handleCustomerPortal(BookingManager* manager) {
    UI::clearScreen();
    UI::printHeader("CUSTOMER PORTAL - ACCOUNT ACCESS");
    std::cout << "  " << UI::BOLD_CYAN << "[1]" << UI::BOLD_WHITE << " Login with Customer ID (e.g. CUST101)\n";
    std::cout << "  " << UI::BOLD_CYAN << "[2]" << UI::BOLD_WHITE << " Login with Phone Number (e.g. 9876543210)\n";
    std::cout << "  " << UI::BOLD_CYAN << "[3]" << UI::BOLD_WHITE << " Register New Account\n";
    std::cout << "  " << UI::BOLD_RED  << "[4]" << UI::BOLD_WHITE << " Return to Main Menu\n";
    UI::printDivider();
    std::cout << UI::BOLD_YELLOW << "  Select access option [1-4]: " << UI::RESET;

    int subChoice;
    if (!(std::cin >> subChoice)) {
        if (std::cin.eof()) return;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    std::shared_ptr<Customer> currentCustomer = nullptr;

    try {
        if (subChoice == 1) {
            std::string custID;
            std::cout << UI::BOLD_WHITE << "  Enter Customer ID: " << UI::RESET;
            std::cin >> custID;
            currentCustomer = manager->loginCustomer(custID);
            if (!currentCustomer) {
                std::cout << UI::BOLD_RED << "\n  [ERROR] Customer ID '" << custID << "' not found!\n" << UI::RESET;
                UI::pauseConsole();
                return;
            }
        } else if (subChoice == 2) {
            std::string phone;
            std::cout << UI::BOLD_WHITE << "  Enter Phone Number: " << UI::RESET;
            std::cin >> phone;
            currentCustomer = manager->findCustomerByPhone(phone);
            if (!currentCustomer) {
                std::cout << UI::BOLD_RED << "\n  [ERROR] No account linked to phone '" << phone << "'!\n" << UI::RESET;
                UI::pauseConsole();
                return;
            }
        } else if (subChoice == 3) {
            std::string name, phone, email;
            double wallet;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << UI::BOLD_WHITE << "  Enter Full Name: " << UI::RESET;
            std::getline(std::cin, name);
            std::cout << UI::BOLD_WHITE << "  Enter Phone Number: " << UI::RESET;
            std::cin >> phone;
            std::cout << UI::BOLD_WHITE << "  Enter Email Address: " << UI::RESET;
            std::cin >> email;
            std::cout << UI::BOLD_WHITE << "  Enter Initial Wallet Deposit (Rs): " << UI::RESET;
            std::cin >> wallet;

            currentCustomer = manager->registerCustomer(name, phone, email, wallet);
            std::cout << UI::BOLD_GREEN << "\n  [SUCCESS] Account created! Your Customer ID is: " 
                      << UI::BOLD_WHITE << currentCustomer->getId() << UI::RESET << "\n";
            UI::pauseConsole();
        } else {
            return;
        }

        // Customer Dashboard Loop
        bool custSession = true;
        while (custSession && currentCustomer) {
            UI::clearScreen();
            std::cout << UI::BOLD_CYAN << "+----------------------------------------------------------+" << UI::RESET << "\n";
            std::cout << UI::BOLD_YELLOW << "| CUSTOMER DASHBOARD - " << std::left << std::setw(35) << currentCustomer->getName() << "|" << UI::RESET << "\n";
            std::cout << UI::BOLD_CYAN << "+----------------------------------------------------------+" << UI::RESET << "\n";
            std::cout << "  Customer ID:    " << UI::BOLD_WHITE << currentCustomer->getId() << UI::RESET << "\n";
            std::cout << "  Wallet Balance: " << UI::BOLD_GREEN << "Rs " << std::fixed << std::setprecision(2) << currentCustomer->getWalletBalance() << UI::RESET << "\n";
            std::cout << "  Rating:         " << UI::BOLD_YELLOW << currentCustomer->getRating() << " / 5.0" << UI::RESET << "\n";
            UI::printDivider();

            std::cout << "  " << UI::BOLD_CYAN << "[1]" << UI::BOLD_WHITE << " Book a Ride (Mini / Sedan / SUV)\n";
            std::cout << "  " << UI::BOLD_CYAN << "[2]" << UI::BOLD_WHITE << " Add Funds to Wallet\n";
            std::cout << "  " << UI::BOLD_CYAN << "[3]" << UI::BOLD_WHITE << " View Profile Details\n";
            std::cout << "  " << UI::BOLD_CYAN << "[4]" << UI::BOLD_WHITE << " View Ride History & Receipts\n";
            std::cout << "  " << UI::BOLD_RED  << "[5]" << UI::BOLD_WHITE << " Logout Account\n";
            UI::printDivider();
            std::cout << UI::BOLD_YELLOW << "  Select action [1-5]: " << UI::RESET;

            int action;
            if (!(std::cin >> action)) {
                if (std::cin.eof()) break;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }

            if (action == 1) {
                // BOOK A RIDE FLOW
                UI::clearScreen();
                UI::printHeader("RIDE BOOKING - TRIP ROUTE SELECTION");

                std::string pickup, destination;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << UI::BOLD_WHITE << "  Enter Pickup Location (e.g. Shaniwar Wada, Pune): " << UI::RESET;
                std::getline(std::cin, pickup);
                std::cout << UI::BOLD_WHITE << "  Enter Destination (e.g. Pune Airport): " << UI::RESET;
                std::getline(std::cin, destination);

                double distanceKm;
                std::cout << UI::BOLD_WHITE << "  Enter Estimated Route Distance (in km): " << UI::RESET;
                std::cin >> distanceKm;

                if (distanceKm <= 0.0) {
                    throw InvalidInputException("Distance", "Distance must be greater than 0");
                }

                // Show Cab Options & Dynamic Dynamic Fare Estimation
                UI::printSubHeader("Available Cab Categories & Fare Estimates");
                double miniFare  = manager->estimateFare("mini", distanceKm);
                double sedanFare = manager->estimateFare("sedan", distanceKm);
                double suvFare   = manager->estimateFare("suv", distanceKm);

                std::cout << "  " << UI::BOLD_CYAN << "[1] Mini Cab (Economy) " << UI::RESET << " -- Est: " << UI::BOLD_GREEN << "Rs " << std::fixed << std::setprecision(2) << miniFare << UI::RESET << " (4 Seats)\n";
                std::cout << "  " << UI::BOLD_CYAN << "[2] Sedan Cab (Comfort)" << UI::RESET << " -- Est: " << UI::BOLD_GREEN << "Rs " << std::fixed << std::setprecision(2) << sedanFare << UI::RESET << " (4 Seats + Luggage)\n";
                std::cout << "  " << UI::BOLD_CYAN << "[3] SUV Cab (7-Seater) " << UI::RESET << " -- Est: " << UI::BOLD_GREEN << "Rs " << std::fixed << std::setprecision(2) << suvFare << UI::RESET << " (7 Seats + XL Capacity)\n";
                UI::printDivider();
                std::cout << UI::BOLD_YELLOW << "  Select preferred cab type [1-3]: " << UI::RESET;

                int cabChoice;
                std::cin >> cabChoice;

                std::string selectedCategory;
                if (cabChoice == 1) selectedCategory = "mini";
                else if (cabChoice == 2) selectedCategory = "sedan";
                else if (cabChoice == 3) selectedCategory = "suv";
                else {
                    std::cout << UI::BOLD_RED << "\n  [ERROR] Invalid category selected!\n" << UI::RESET;
                    UI::pauseConsole();
                    continue;
                }

                UI::showSpinner("Searching driver network for nearest " + selectedCategory + " cab", 1200);

                // Book ride - might throw exceptions
                Trip bookedTrip = manager->bookRide(currentCustomer->getId(), selectedCategory, pickup, destination, distanceKm);

                UI::showProgressBar("Locking in driver assignment", 900);
                std::cout << UI::BOLD_GREEN << "\n  [DRIVER MATCHED!] Driver " << UI::BOLD_WHITE << bookedTrip.getDriverName() 
                          << UI::BOLD_GREEN << " assigned with Cab Plate [" << UI::BOLD_CYAN << bookedTrip.getCabPlate() << UI::BOLD_GREEN << "]!\n" << UI::RESET;
                UI::pauseConsole();

                // Animated Cab Ride Simulation
                UI::animateCabDrive(pickup, destination);

                UI::showProgressBar("Deducting fare from wallet & saving data to CSV", 1000);

                // Display Receipt Box via Overloaded operator<<
                UI::clearScreen();
                std::cout << bookedTrip;

                UI::pauseConsole();

            } else if (action == 2) {
                // ADD FUNDS
                UI::printSubHeader("RECHARGE WALLET");
                std::cout << UI::BOLD_WHITE << "  Enter deposit amount (Rs): " << UI::RESET;
                double deposit;
                std::cin >> deposit;

                std::cout << UI::BOLD_WHITE << "  Payment Gateway (UPI / PayTM / GPay / NetBanking): " << UI::RESET;
                std::string payMethod;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::getline(std::cin, payMethod);

                UI::showSpinner("Processing secure transaction", 1000);
                
                // Compile-Time Polymorphism (Method Overloading)
                currentCustomer->addWalletBalance(deposit, payMethod);

                std::cout << UI::BOLD_GREEN << "  Updated Wallet Balance: Rs " << std::fixed << std::setprecision(2) << currentCustomer->getWalletBalance() << UI::RESET << "\n";
                manager->saveData();
                UI::pauseConsole();

            } else if (action == 3) {
                // VIEW PROFILE (Runtime Polymorphism)
                Person* pPtr = currentCustomer.get();
                pPtr->displayProfile();
                UI::pauseConsole();

            } else if (action == 4) {
                // VIEW TRIP HISTORY
                UI::clearScreen();
                UI::printHeader("RIDE HISTORY FOR " + currentCustomer->getName());
                auto history = manager->getCustomerTripHistory(currentCustomer->getId());
                if (history.empty()) {
                    std::cout << UI::GRAY << "  No past trips recorded for this customer.\n" << UI::RESET;
                } else {
                    for (const auto& t : history) {
                        std::cout << t << "\n";
                    }
                }
                UI::pauseConsole();

            } else if (action == 5) {
                custSession = false;
            }
        }
    } catch (const CabBookingException& e) {
        std::cout << UI::BOLD_RED << "\n  [BOOKING ERROR] " << e.what() << UI::RESET << "\n";
        UI::pauseConsole();
    } catch (const std::exception& e) {
        std::cout << UI::BOLD_RED << "\n  [SYSTEM ERROR] " << e.what() << UI::RESET << "\n";
        UI::pauseConsole();
    }
}

// ============================================================================
// DRIVER PORTAL WORKFLOW
// ============================================================================
void handleDriverPortal(BookingManager* manager) {
    UI::clearScreen();
    UI::printHeader("DRIVER NETWORK ROSTER");

    std::cout << UI::BOLD_CYAN << std::left << std::setw(10) << "  ID"
              << std::setw(18) << "Driver Name"
              << std::setw(15) << "Location"
              << std::setw(14) << "Status"
              << "Assigned Cab" << UI::RESET << "\n";
    UI::printDivider();

    for (const auto& d : manager->getAllDrivers()) {
        std::cout << "  " << UI::BOLD_WHITE << std::left << std::setw(8) << d->getId() << UI::RESET
                  << std::setw(18) << d->getName()
                  << std::setw(15) << d->getCurrentLocation()
                  << (d->getAvailability() ? UI::BOLD_GREEN + std::string("Available    ") : UI::BOLD_RED + std::string("On Trip      ")) << UI::RESET
                  << (d->getAssignedCabID().empty() ? "None" : d->getAssignedCabID()) << "\n";
    }

    std::cout << UI::BOLD_YELLOW << "\n  Enter Driver ID to login (or press '0' to go back): " << UI::RESET;
    std::string drvID;
    std::cin >> drvID;

    if (drvID == "0" || std::cin.eof()) return;

    auto driver = manager->findDriverByID(drvID);
    if (!driver) {
        std::cout << UI::BOLD_RED << "\n  [ERROR] Driver ID '" << drvID << "' not found!\n" << UI::RESET;
        UI::pauseConsole();
        return;
    }

    bool drvSession = true;
    while (drvSession) {
        UI::clearScreen();
        std::cout << UI::BOLD_CYAN << "+----------------------------------------------------------+" << UI::RESET << "\n";
        std::cout << UI::BOLD_YELLOW << "| DRIVER DASHBOARD - " << std::left << std::setw(37) << driver->getName() << "|" << UI::RESET << "\n";
        std::cout << UI::BOLD_CYAN << "+----------------------------------------------------------+" << UI::RESET << "\n";
        std::cout << "  Driver ID:        " << UI::BOLD_WHITE << driver->getId() << UI::RESET << "\n";
        std::cout << "  Current Status:   " << (driver->getAvailability() ? UI::BOLD_GREEN + std::string("Available") : UI::BOLD_RED + std::string("On Trip")) << UI::RESET << "\n";
        std::cout << "  Active Location:  " << UI::BOLD_CYAN << driver->getCurrentLocation() << UI::RESET << "\n";
        std::cout << "  Total Earnings:   " << UI::BOLD_GREEN << "Rs " << std::fixed << std::setprecision(2) << driver->getTotalEarnings() << UI::RESET << "\n";
        UI::printDivider();

        std::cout << "  " << UI::BOLD_CYAN << "[1]" << UI::BOLD_WHITE << " Toggle Availability (Available <--> On Trip)\n";
        std::cout << "  " << UI::BOLD_CYAN << "[2]" << UI::BOLD_WHITE << " Update Active Location\n";
        std::cout << "  " << UI::BOLD_CYAN << "[3]" << UI::BOLD_WHITE << " View Completed Trip History\n";
        std::cout << "  " << UI::BOLD_CYAN << "[4]" << UI::BOLD_WHITE << " View Full Profile\n";
        std::cout << "  " << UI::BOLD_RED  << "[5]" << UI::BOLD_WHITE << " Back to Main Menu\n";
        UI::printDivider();
        std::cout << UI::BOLD_YELLOW << "  Select action [1-5]: " << UI::RESET;

        int dChoice;
        if (!(std::cin >> dChoice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (dChoice == 1) {
            driver->setAvailability(!driver->getAvailability());
            std::cout << UI::BOLD_GREEN << "\n  [UPDATED] Status changed to: " 
                      << (driver->getAvailability() ? "Available" : "On Trip") << UI::RESET << "\n";
            manager->saveData();
            UI::pauseConsole();
        } else if (dChoice == 2) {
            std::string newLoc;
            std::cout << UI::BOLD_WHITE << "  Enter new active location: " << UI::RESET;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::getline(std::cin, newLoc);
            driver->setCurrentLocation(newLoc);
            manager->saveData();
            std::cout << UI::BOLD_GREEN << "\n  [UPDATED] Location updated to " << newLoc << UI::RESET << "\n";
            UI::pauseConsole();
        } else if (dChoice == 3) {
            UI::clearScreen();
            UI::printHeader("COMPLETED TRIPS FOR DRIVER: " + driver->getName());
            auto trips = manager->getDriverTripHistory(driver->getId());
            if (trips.empty()) {
                std::cout << UI::GRAY << "  No completed trips logged yet.\n" << UI::RESET;
            } else {
                for (const auto& t : trips) {
                    std::cout << t << "\n";
                }
            }
            UI::pauseConsole();
        } else if (dChoice == 4) {
            Person* pPtr = driver.get();
            pPtr->displayProfile();
            UI::pauseConsole();
        } else if (dChoice == 5) {
            drvSession = false;
        }
    }
}

// ============================================================================
// ADMIN DASHBOARD WORKFLOW
// ============================================================================
void handleAdminPortal(BookingManager* manager) {
    UI::clearScreen();
    UI::printHeader("ADMIN & FLEET TELEMETRY DASHBOARD");

    std::cout << "  " << UI::BOLD_CYAN << "[1]" << UI::BOLD_WHITE << " View All Registered Customers Roster\n";
    std::cout << "  " << UI::BOLD_CYAN << "[2]" << UI::BOLD_WHITE << " View All Drivers Network Details\n";
    std::cout << "  " << UI::BOLD_CYAN << "[3]" << UI::BOLD_WHITE << " View Cab Fleet Roster & Types\n";
    std::cout << "  " << UI::BOLD_CYAN << "[4]" << UI::BOLD_WHITE << " View System-Wide Trip Logs & Revenue\n";
    std::cout << "  " << UI::BOLD_RED  << "[5]" << UI::BOLD_WHITE << " Back to Main Menu\n";
    UI::printDivider();
    std::cout << UI::BOLD_YELLOW << "  Select admin option [1-5]: " << UI::RESET;

    int aChoice;
    if (!(std::cin >> aChoice)) {
        if (std::cin.eof()) return;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return;
    }

    if (aChoice == 1) {
        UI::clearScreen();
        UI::printHeader("REGISTERED CUSTOMERS ROSTER");
        std::cout << UI::BOLD_CYAN << std::left << std::setw(10) << "  ID"
                  << std::setw(18) << "Name"
                  << std::setw(14) << "Phone"
                  << std::setw(14) << "Wallet (Rs)"
                  << "Rating" << UI::RESET << "\n";
        UI::printDivider();
        for (const auto& c : manager->getAllCustomers()) {
            std::cout << "  " << UI::BOLD_WHITE << std::left << std::setw(8) << c->getId() << UI::RESET
                      << std::setw(18) << c->getName()
                      << std::setw(14) << c->getPhone()
                      << "Rs " << std::setw(11) << std::fixed << std::setprecision(2) << c->getWalletBalance()
                      << c->getRating() << " / 5.0\n";
        }
        UI::pauseConsole();
    } else if (aChoice == 2) {
        UI::clearScreen();
        UI::printHeader("DRIVER FLEET NETWORK");
        for (const auto& d : manager->getAllDrivers()) {
            d->displayProfile();
        }
        UI::pauseConsole();
    } else if (aChoice == 3) {
        UI::clearScreen();
        UI::printHeader("CAB FLEET DETAILS");
        for (const auto& cab : manager->getAllCabs()) {
            cab->displayCabDetails();
        }
        UI::pauseConsole();
    } else if (aChoice == 4) {
        UI::clearScreen();
        UI::printHeader("SYSTEM TRIP TELEMETRY LOGS");
        const auto& allTrips = manager->getAllTrips();
        if (allTrips.empty()) {
            std::cout << UI::GRAY << "  No trips recorded in system history yet.\n" << UI::RESET;
        } else {
            double totalRev = 0.0;
            for (const auto& t : allTrips) {
                std::cout << t << "\n";
                totalRev += t.getFare();
            }
            std::cout << UI::BOLD_GREEN << "  Total Revenue Generated across " << allTrips.size() << " trips: Rs " 
                      << std::fixed << std::setprecision(2) << totalRev << UI::RESET << "\n";
        }
        UI::pauseConsole();
    }
}
