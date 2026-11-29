#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
#include <cctype>

#include "BookingManager.h"
#include "Exceptions.h"

// ============================================================================
// CAB EXPRESS INDIA - 100% PURE C++ HTTP WEB SERVER BACKEND
// No Python, no node, zero external runtimes.
// Uses native Windows Sockets (Winsock2) to serve static frontend (HTML/CSS/JS)
// and directly invokes C++ OOP classes (BookingManager, Customer, Driver, Cab,
// CabFactory, Trip) to handle all backend requests via HTTP REST API.
// ============================================================================

#define DEFAULT_PORT 8080
#define BUFFER_SIZE 65536

// URL Decoding utility for application/x-www-form-urlencoded
std::string urlDecode(const std::string& str) {
    std::string result;
    result.reserve(str.length());
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '+') {
            result += ' ';
        } else if (str[i] == '%' && i + 2 < str.length()) {
            std::string hexStr = str.substr(i + 1, 2);
            char ch = static_cast<char>(std::strtol(hexStr.c_str(), nullptr, 16));
            result += ch;
            i += 2;
        } else {
            result += str[i];
        }
    }
    return result;
}

// JSON Escaping utility
std::string escapeJSON(const std::string& input) {
    std::ostringstream ss;
    for (char c : input) {
        if (c == '"') ss << "\\\"";
        else if (c == '\\') ss << "\\\\";
        else if (c == '\b') ss << "\\b";
        else if (c == '\f') ss << "\\f";
        else if (c == '\n') ss << "\\n";
        else if (c == '\r') ss << "\\r";
        else if (c == '\t') ss << "\\t";
        else ss << c;
    }
    return ss.str();
}

// Parse URL-encoded query or body into key-value map
std::map<std::string, std::string> parseFormData(const std::string& body) {
    std::map<std::string, std::string> params;
    std::stringstream ss(body);
    std::string item;
    while (std::getline(ss, item, '&')) {
        size_t eqPos = item.find('=');
        if (eqPos != std::string::npos) {
            std::string key = urlDecode(item.substr(0, eqPos));
            std::string val = urlDecode(item.substr(eqPos + 1));
            params[key] = val;
        } else if (!item.empty()) {
            params[urlDecode(item)] = "";
        }
    }
    return params;
}

// MIME type resolver
std::string getMimeType(const std::string& path) {
    if (path.rfind(".html") != std::string::npos || path.rfind(".htm") != std::string::npos) return "text/html; charset=utf-8";
    if (path.rfind(".css") != std::string::npos) return "text/css; charset=utf-8";
    if (path.rfind(".js") != std::string::npos) return "application/javascript; charset=utf-8";
    if (path.rfind(".json") != std::string::npos) return "application/json; charset=utf-8";
    if (path.rfind(".png") != std::string::npos) return "image/png";
    if (path.rfind(".jpg") != std::string::npos || path.rfind(".jpeg") != std::string::npos) return "image/jpeg";
    if (path.rfind(".svg") != std::string::npos) return "image/svg+xml";
    if (path.rfind(".ico") != std::string::npos) return "image/x-icon";
    if (path.rfind(".csv") != std::string::npos) return "text/csv; charset=utf-8";
    return "text/plain; charset=utf-8";
}

// Send complete HTTP response
void sendHttpResponse(SOCKET client, int statusCode, const std::string& statusText,
                      const std::string& contentType, const std::string& body) {
    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n"
             << "Content-Type: " << contentType << "\r\n"
             << "Content-Length: " << body.length() << "\r\n"
             << "Access-Control-Allow-Origin: *\r\n"
             << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n"
             << "Access-Control-Allow-Headers: Content-Type\r\n"
             << "Connection: close\r\n\r\n"
             << body;
    std::string respStr = response.str();
    send(client, respStr.c_str(), static_cast<int>(respStr.length()), 0);
}

// Handle all POST actions using C++ OOP models
std::string handleApiPost(const std::map<std::string, std::string>& params) {
    BookingManager* manager = BookingManager::getInstance();
    auto itAction = params.find("action");
    std::string action = (itAction != params.end()) ? itAction->second : "";

    std::ostringstream json;

    try {
        // 1. PASSENGER LOGIN
        if (action == "passenger_login") {
            auto itUser = params.find("username");
            auto itPass = params.find("password");
            std::string username = (itUser != params.end()) ? itUser->second : "";
            std::string password = (itPass != params.end()) ? itPass->second : "";

            std::shared_ptr<Customer> cust = manager->loginCustomer(username);
            if (!cust) cust = manager->findCustomerByPhone(username);

            if (!cust) {
                return "{\"status\":\"error\",\"message\":\"Customer not found with ID or Phone!\"}";
            }
            if (!cust->getPassword().empty() && !password.empty() && cust->getPassword() != password) {
                return "{\"status\":\"error\",\"message\":\"Incorrect passenger password!\"}";
            }

            json << "{\"status\":\"success\",\"role\":\"passenger\",\"user\":{"
                 << "\"id\":\"" << escapeJSON(cust->getId()) << "\","
                 << "\"name\":\"" << escapeJSON(cust->getName()) << "\","
                 << "\"phone\":\"" << escapeJSON(cust->getPhone()) << "\","
                 << "\"email\":\"" << escapeJSON(cust->getEmail()) << "\","
                 << "\"wallet\":" << std::fixed << std::setprecision(2) << cust->getWalletBalance() << ","
                 << "\"rating\":" << std::fixed << std::setprecision(1) << cust->getRating()
                 << "}}";
            return json.str();
        }

        // 2. PASSENGER SIGNUP
        if (action == "passenger_signup") {
            std::string name = params.count("name") ? params.at("name") : "";
            std::string phone = params.count("phone") ? params.at("phone") : "";
            std::string email = params.count("email") ? params.at("email") : "";
            double wallet = params.count("wallet") ? std::stod(params.at("wallet")) : 1500.0;
            std::string pass = params.count("password") ? params.at("password") : "pass123";

            if (manager->findCustomerByPhone(phone)) {
                return "{\"status\":\"error\",\"message\":\"Phone number already registered!\"}";
            }

            auto newCust = manager->registerCustomer(name, phone, email, wallet);
            if (newCust) {
                newCust->setPassword(pass);
                manager->saveData();
                json << "{\"status\":\"success\",\"role\":\"passenger\",\"user\":{"
                     << "\"id\":\"" << escapeJSON(newCust->getId()) << "\","
                     << "\"name\":\"" << escapeJSON(newCust->getName()) << "\","
                     << "\"phone\":\"" << escapeJSON(newCust->getPhone()) << "\","
                     << "\"email\":\"" << escapeJSON(newCust->getEmail()) << "\","
                     << "\"wallet\":" << std::fixed << std::setprecision(2) << newCust->getWalletBalance() << ","
                     << "\"rating\":" << std::fixed << std::setprecision(1) << newCust->getRating()
                     << "}}";
                return json.str();
            }
            return "{\"status\":\"error\",\"message\":\"Failed to create passenger account.\"}";
        }

        // 3. DRIVER LOGIN
        if (action == "driver_login") {
            std::string username = params.count("username") ? params.at("username") : "";
            std::string password = params.count("password") ? params.at("password") : "";

            std::shared_ptr<Driver> drv = manager->findDriverByID(username);
            if (!drv) {
                for (const auto& d : manager->getAllDrivers()) {
                    if (d->getLicenseNumber() == username || d->getPhone() == username) {
                        drv = d;
                        break;
                    }
                }
            }

            if (!drv) {
                return "{\"status\":\"error\",\"message\":\"Driver profile not found!\"}";
            }
            if (!drv->getPassword().empty() && !password.empty() && drv->getPassword() != password) {
                return "{\"status\":\"error\",\"message\":\"Incorrect driver password!\"}";
            }

            auto cab = manager->findCabByID(drv->getAssignedCabID());
            std::string cabModel = cab ? cab->getModel() : "Unassigned";
            std::string cabPlate = cab ? cab->getPlateNumber() : "None";
            std::string cabType = cab ? cab->getCabType() : "Standard";

            json << "{\"status\":\"success\",\"role\":\"driver\",\"driver\":{"
                 << "\"id\":\"" << escapeJSON(drv->getId()) << "\","
                 << "\"name\":\"" << escapeJSON(drv->getName()) << "\","
                 << "\"phone\":\"" << escapeJSON(drv->getPhone()) << "\","
                 << "\"license\":\"" << escapeJSON(drv->getLicenseNumber()) << "\","
                 << "\"cabId\":\"" << escapeJSON(drv->getAssignedCabID()) << "\","
                 << "\"cabModel\":\"" << escapeJSON(cabModel) << "\","
                 << "\"cabPlate\":\"" << escapeJSON(cabPlate) << "\","
                 << "\"cabType\":\"" << escapeJSON(cabType) << "\","
                 << "\"location\":\"" << escapeJSON(drv->getCurrentLocation()) << "\","
                 << "\"isAvailable\":" << (drv->getAvailability() ? "true" : "false") << ","
                 << "\"earnings\":" << std::fixed << std::setprecision(2) << drv->getTotalEarnings() << ","
                 << "\"rating\":" << std::fixed << std::setprecision(1) << drv->getRating()
                 << "}}";
            return json.str();
        }

        // 4. DRIVER SIGNUP
        if (action == "driver_signup") {
            std::string name = params.count("name") ? params.at("name") : "";
            std::string phone = params.count("phone") ? params.at("phone") : "";
            std::string email = params.count("email") ? params.at("email") : "";
            std::string license = params.count("license") ? params.at("license") : "";
            std::string model = params.count("model") ? params.at("model") : "";
            std::string plate = params.count("plate") ? params.at("plate") : "";
            std::string category = params.count("category") ? params.at("category") : "sedan";
            std::string pass = params.count("password") ? params.at("password") : "driver123";

            auto newDrv = manager->registerDriver(name, phone, email, license, model, plate, category, "Pune City");
            if (newDrv) {
                newDrv->setPassword(pass);
                manager->saveData();

                json << "{\"status\":\"success\",\"role\":\"driver\",\"driver\":{"
                     << "\"id\":\"" << escapeJSON(newDrv->getId()) << "\","
                     << "\"name\":\"" << escapeJSON(newDrv->getName()) << "\","
                     << "\"phone\":\"" << escapeJSON(newDrv->getPhone()) << "\","
                     << "\"license\":\"" << escapeJSON(newDrv->getLicenseNumber()) << "\","
                     << "\"cabId\":\"" << escapeJSON(newDrv->getAssignedCabID()) << "\","
                     << "\"cabModel\":\"" << escapeJSON(model) << "\","
                     << "\"cabPlate\":\"" << escapeJSON(plate) << "\","
                     << "\"cabType\":\"" << escapeJSON(category) << "\","
                     << "\"location\":\"" << escapeJSON(newDrv->getCurrentLocation()) << "\","
                     << "\"isAvailable\":true,"
                     << "\"earnings\":0.00,"
                     << "\"rating\":5.0"
                     << "}}";
                return json.str();
            }
            return "{\"status\":\"error\",\"message\":\"Failed to register driver.\"}";
        }

        // 5. ESTIMATE FARES (Polymorphic calculateFare in C++)
        if (action == "estimate_fares") {
            double distance = params.count("distance") ? std::stod(params.at("distance")) : 5.0;
            double miniFare = manager->estimateFare("mini", distance);
            double sedanFare = manager->estimateFare("sedan", distance);
            double suvFare = manager->estimateFare("suv", distance);

            json << "{\"status\":\"success\","
                 << "\"distance\":" << std::fixed << std::setprecision(1) << distance << ","
                 << "\"fares\":{"
                 << "\"mini\":" << std::fixed << std::setprecision(2) << miniFare << ","
                 << "\"sedan\":" << std::fixed << std::setprecision(2) << sedanFare << ","
                 << "\"suv\":" << std::fixed << std::setprecision(2) << suvFare
                 << "}}";
            return json.str();
        }

        // 6. BOOK RIDE (Dispatches driver, updates wallet, creates Trip, writes CSV)
        if (action == "book_ride") {
            std::string custId = params.count("customer_id") ? params.at("customer_id") : "";
            std::string cabType = params.count("cab_type") ? params.at("cab_type") : "mini";
            std::string pickup = params.count("pickup") ? params.at("pickup") : "Pune";
            std::string dropoff = params.count("dropoff") ? params.at("dropoff") : "Airport";
            double distance = params.count("distance") ? std::stod(params.at("distance")) : 5.0;

            Trip trip = manager->bookRide(custId, cabType, pickup, dropoff, distance);
            auto cust = manager->loginCustomer(custId);
            double updatedWallet = cust ? cust->getWalletBalance() : 0.0;

            json << "{\"status\":\"success\",\"trip\":{"
                 << "\"tripId\":\"" << escapeJSON(trip.getTripID()) << "\","
                 << "\"customerId\":\"" << escapeJSON(trip.getCustomerID()) << "\","
                 << "\"customerName\":\"" << escapeJSON(trip.getCustomerName()) << "\","
                 << "\"driverId\":\"" << escapeJSON(trip.getDriverID()) << "\","
                 << "\"driverName\":\"" << escapeJSON(trip.getDriverName()) << "\","
                 << "\"cabType\":\"" << escapeJSON(trip.getCabType()) << "\","
                 << "\"cabPlate\":\"" << escapeJSON(trip.getCabPlate()) << "\","
                 << "\"pickup\":\"" << escapeJSON(trip.getPickupLocation()) << "\","
                 << "\"dropoff\":\"" << escapeJSON(trip.getDropLocation()) << "\","
                 << "\"distance\":" << std::fixed << std::setprecision(1) << trip.getDistanceKm() << ","
                 << "\"fare\":" << std::fixed << std::setprecision(2) << trip.getFare() << ","
                 << "\"timestamp\":\"" << escapeJSON(trip.getTimestamp()) << "\","
                 << "\"updatedWallet\":" << std::fixed << std::setprecision(2) << updatedWallet
                 << "}}";
            return json.str();
        }

        // 7. ADD FUNDS (Method Overloading in C++)
        if (action == "add_funds") {
            std::string custId = params.count("customer_id") ? params.at("customer_id") : "";
            double amount = params.count("amount") ? std::stod(params.at("amount")) : 500.0;
            std::string method = params.count("method") ? params.at("method") : "UPI / PhonePe";

            auto cust = manager->loginCustomer(custId);
            if (!cust) return "{\"status\":\"error\",\"message\":\"Customer not found.\"}";

            cust->addWalletBalance(amount, method);
            manager->saveData();

            json << "{\"status\":\"success\","
                 << "\"customerId\":\"" << escapeJSON(cust->getId()) << "\","
                 << "\"added\":" << std::fixed << std::setprecision(2) << amount << ","
                 << "\"method\":\"" << escapeJSON(method) << "\","
                 << "\"wallet\":" << std::fixed << std::setprecision(2) << cust->getWalletBalance()
                 << "}";
            return json.str();
        }

        // 8. TOGGLE DRIVER STATUS
        if (action == "toggle_driver_status") {
            std::string drvId = params.count("driver_id") ? params.at("driver_id") : "";
            auto drv = manager->findDriverByID(drvId);
            if (!drv) return "{\"status\":\"error\",\"message\":\"Driver not found.\"}";

            bool newAvail = !drv->getAvailability();
            drv->setAvailability(newAvail);
            manager->saveData();

            json << "{\"status\":\"success\","
                 << "\"driverId\":\"" << escapeJSON(drv->getId()) << "\","
                 << "\"isAvailable\":" << (newAvail ? "true" : "false") << ","
                 << "\"statusText\":\"" << (newAvail ? "Available" : "On Trip / Offline") << "\""
                 << "}";
            return json.str();
        }

        // 9. GET ALL DATA (Admin Telemetry & Roster)
        if (action == "get_all_data") {
            json << "{\"status\":\"success\",\"customers\":[";
            const auto& customers = manager->getAllCustomers();
            for (size_t i = 0; i < customers.size(); ++i) {
                const auto& c = customers[i];
                if (i > 0) json << ",";
                json << "{"
                     << "\"id\":\"" << escapeJSON(c->getId()) << "\","
                     << "\"name\":\"" << escapeJSON(c->getName()) << "\","
                     << "\"phone\":\"" << escapeJSON(c->getPhone()) << "\","
                     << "\"email\":\"" << escapeJSON(c->getEmail()) << "\","
                     << "\"wallet\":" << std::fixed << std::setprecision(2) << c->getWalletBalance() << ","
                     << "\"rating\":" << std::fixed << std::setprecision(1) << c->getRating()
                     << "}";
            }
            json << "],\"drivers\":[";
            const auto& drivers = manager->getAllDrivers();
            for (size_t i = 0; i < drivers.size(); ++i) {
                const auto& d = drivers[i];
                if (i > 0) json << ",";
                json << "{"
                     << "\"id\":\"" << escapeJSON(d->getId()) << "\","
                     << "\"name\":\"" << escapeJSON(d->getName()) << "\","
                     << "\"phone\":\"" << escapeJSON(d->getPhone()) << "\","
                     << "\"license\":\"" << escapeJSON(d->getLicenseNumber()) << "\","
                     << "\"cabId\":\"" << escapeJSON(d->getAssignedCabID()) << "\","
                     << "\"location\":\"" << escapeJSON(d->getCurrentLocation()) << "\","
                     << "\"isAvailable\":" << (d->getAvailability() ? "true" : "false") << ","
                     << "\"earnings\":" << std::fixed << std::setprecision(2) << d->getTotalEarnings() << ","
                     << "\"rating\":" << std::fixed << std::setprecision(1) << d->getRating()
                     << "}";
            }
            json << "],\"trips\":[";
            const auto& trips = manager->getAllTrips();
            for (size_t i = 0; i < trips.size(); ++i) {
                const auto& t = trips[i];
                if (i > 0) json << ",";
                json << "{"
                     << "\"tripId\":\"" << escapeJSON(t.getTripID()) << "\","
                     << "\"customerId\":\"" << escapeJSON(t.getCustomerID()) << "\","
                     << "\"customerName\":\"" << escapeJSON(t.getCustomerName()) << "\","
                     << "\"driverId\":\"" << escapeJSON(t.getDriverID()) << "\","
                     << "\"driverName\":\"" << escapeJSON(t.getDriverName()) << "\","
                     << "\"cabType\":\"" << escapeJSON(t.getCabType()) << "\","
                     << "\"cabPlate\":\"" << escapeJSON(t.getCabPlate()) << "\","
                     << "\"pickup\":\"" << escapeJSON(t.getPickupLocation()) << "\","
                     << "\"drop\":\"" << escapeJSON(t.getDropLocation()) << "\","
                     << "\"distance\":" << std::fixed << std::setprecision(1) << t.getDistanceKm() << ","
                     << "\"fare\":" << std::fixed << std::setprecision(2) << t.getFare() << ","
                     << "\"status\":" << static_cast<int>(t.getStatus()) << ","
                     << "\"timestamp\":\"" << escapeJSON(t.getTimestamp()) << "\""
                     << "}";
            }
            json << "]}";
            return json.str();
        }

        return "{\"status\":\"error\",\"message\":\"Unknown action requested.\"}";

    } catch (const CabBookingException& e) {
        std::ostringstream err;
        err << "{\"status\":\"error\",\"message\":\"" << escapeJSON(e.what()) << "\"}";
        return err.str();
    } catch (const std::exception& e) {
        std::ostringstream err;
        err << "{\"status\":\"error\",\"message\":\"" << escapeJSON(e.what()) << "\"}";
        return err.str();
    }
}

// Thread procedure to handle an accepted HTTP client connection
DWORD WINAPI ClientHandler(LPVOID lpParam) {
    SOCKET client = (SOCKET)lpParam;
    char buffer[BUFFER_SIZE];
    int bytesReceived = recv(client, buffer, BUFFER_SIZE - 1, 0);

    if (bytesReceived <= 0) {
        closesocket(client);
        return 0;
    }
    buffer[bytesReceived] = '\0';

    std::string requestStr(buffer, bytesReceived);
    std::istringstream reqStream(requestStr);
    std::string method, url, proto;
    reqStream >> method >> url >> proto;

    // Handle OPTIONS Pre-flight CORS request
    if (method == "OPTIONS") {
        sendHttpResponse(client, 200, "OK", "text/plain", "");
        closesocket(client);
        return 0;
    }

    // Handle POST API requests
    if (method == "POST") {
        // Find body after double CRLF
        size_t headerEnd = requestStr.find("\r\n\r\n");
        std::string body = "";
        if (headerEnd != std::string::npos) {
            body = requestStr.substr(headerEnd + 4);
        }

        std::map<std::string, std::string> params = parseFormData(body);
        std::string jsonResponse = handleApiPost(params);
        sendHttpResponse(client, 200, "OK", "application/json; charset=utf-8", jsonResponse);
        closesocket(client);
        return 0;
    }

    // Handle GET static files (HTML, CSS, JS, etc.)
    if (method == "GET") {
        std::string filePath = url;
        // Strip query string if present
        size_t qPos = filePath.find('?');
        if (qPos != std::string::npos) {
            filePath = filePath.substr(0, qPos);
        }

        if (filePath == "/" || filePath.empty()) {
            filePath = "/index.html";
        }

        // Relative local path
        if (filePath.front() == '/') {
            filePath = filePath.substr(1);
        }

        std::ifstream file(filePath, std::ios::binary);
        if (file.is_open()) {
            std::ostringstream content;
            content << file.rdbuf();
            std::string fileData = content.str();
            std::string mime = getMimeType(filePath);
            sendHttpResponse(client, 200, "OK", mime, fileData);
        } else {
            std::string notFound = "<html><body><h1>404 Not Found</h1><p>File not found: " + filePath + "</p></body></html>";
            sendHttpResponse(client, 404, "Not Found", "text/html; charset=utf-8", notFound);
        }
    }

    closesocket(client);
    return 0;
}

int main(int argc, char* argv[]) {
    int port = DEFAULT_PORT;
    if (argc >= 2) {
        port = std::atoi(argv[1]);
        if (port <= 0) port = DEFAULT_PORT;
    }

    // Initialize Winsock
    WSADATA wsaData;
    int wsaRes = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (wsaRes != 0) {
        std::cerr << "[ERROR] WSAStartup failed with code: " << wsaRes << std::endl;
        return 1;
    }

    // Initialize C++ Singleton BookingManager
    BookingManager* manager = BookingManager::getInstance();

    // Create IPv4 TCP listening socket
    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        std::cerr << "[ERROR] Socket creation failed: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // Allow socket address reuse
    BOOL opt = TRUE;
    setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(static_cast<u_short>(port));
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "[ERROR] Bind failed on port " << port << ": " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "[ERROR] Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "============================================================" << std::endl;
    std::cout << " CAB EXPRESS INDIA - 100% PURE C++ WEB SERVER BACKEND" << std::endl;
    std::cout << " • Winsock2 HTTP Server running natively in C++" << std::endl;
    std::cout << " • 100% Logic in OOP models: Customer, Driver, Cab, BookingManager" << std::endl;
    std::cout << " • Data Persistence: customers.csv, drivers.csv, trips.csv" << std::endl;
    std::cout << " • Active Customers: " << manager->getAllCustomers().size() << " | Active Drivers: " << manager->getAllDrivers().size() << std::endl;
    std::cout << " • Serving Web App on: http://localhost:" << port << "/" << std::endl;
    std::cout << "============================================================" << std::endl;
    std::cout << "Server is ready! Open http://localhost:" << port << "/ in your browser." << std::endl;

    while (true) {
        sockaddr_in clientAddr;
        int clientAddrLen = sizeof(clientAddr);
        SOCKET clientSocket = accept(listenSocket, (sockaddr*)&clientAddr, &clientAddrLen);

        if (clientSocket != INVALID_SOCKET) {
            HANDLE hThread = CreateThread(NULL, 0, ClientHandler, (LPVOID)clientSocket, 0, NULL);
            if (hThread) {
                CloseHandle(hThread);
            } else {
                closesocket(clientSocket);
            }
        }
    }

    closesocket(listenSocket);
    WSACleanup();
    return 0;
}
