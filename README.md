# Cab Express India - Smart Urban Mobility Network

An Object-Oriented **Cab Booking & Fleet Management System** built with **100% C++ for core logics and backend** and clean **HTML5/CSS3/JavaScript (OpenStreetMap + Leaflet)** for the frontend interface.

Designed around **SOLID principles** and clear OOP patterns to keep the codebase simple, modular, and easy to explain.

---

## 🏛️ SOLID Principles in this Project

1. **S — Single Responsibility Principle (SRP)**:
   - [`Person`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/Person.h): Encapsulates user identity and credentials.
   - [`Customer`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/Customer.h): Manages passenger wallet balance, ratings, and ride history.
   - [`Driver`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/Driver.h): Tracks driver license, duty availability, cab assignment, and earnings.
   - [`Trip`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/Trip.h): Holds trip telemetry and receipt details.
   - [`CabFactory`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/CabFactory.h): Solely responsible for instantiating different cab types.
   - [`BookingManager`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/BookingManager.h): Coordinates fleet dispatch, booking, and CSV file persistence.

2. **O — Open/Closed Principle (OCP)**:
   - The [`Cab`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/Cab.h) abstract class defines `virtual double calculateFare(double distanceKm) const = 0`.
   - New cab categories (e.g., Bike, Auto, Luxury) can be added simply by creating a new class deriving from `Cab` without altering existing fare logic.

3. **L — Liskov Substitution Principle (LSP)**:
   - Any derived cab ([`MiniCab`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/MiniCab.h), [`SedanCab`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/SedanCab.h), [`SUVCab`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/SUVCab.h)) can substitute the base pointer `std::shared_ptr<Cab>` anywhere in `BookingManager` without breaking expectations.

4. **I — Interface Segregation Principle (ISP)**:
   - Clear, focused interfaces: `Person` defines user operations, `Cab` defines vehicle and fare operations, avoiding bloated, monolithic classes.

5. **D — Dependency Inversion Principle (DIP)**:
   - High-level modules like `BookingManager` depend upon abstractions (`Cab`, `Person`) rather than directly hardcoding concrete types, using `CabFactory` to create instances.

---

## 🗺️ Maps: OpenStreetMap + Leaflet

- **Visual Map & Tiles**: Powered by [Leaflet.js](https://leafletjs.com/) and [OpenStreetMap](https://www.openstreetmap.org/) tile servers (no paid proprietary API keys required).
- **Geocoding**: OpenStreetMap **Nominatim API** resolves custom typed landmarks and addresses in Pune and other Indian cities into exact GPS coordinates.
- **Routing**: High-speed road route polyline rendering and smooth animated taxi icons along the route.

---

## ⚙️ Architecture: 100% C++ Logics + Web Frontend

- **100% C++ Backend ([`CabWebServer.cpp`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/CabWebServer.cpp))**:
  - Native Windows Sockets (`Winsock2.h`, `-lws2_32`).
  - Directly executes C++ OOP models for authentication, fare calculations, driver dispatch, and CSV file storage (`customers.csv`, `drivers.csv`, `cabs.csv`, `trips.csv`).
  - **No external frameworks or runtimes needed.**
- **Clean Web Frontend ([`index.html`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/index.html), [`style.css`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/style.css), [`app.js`](file:///d:/2nd%20Year%20sem%201/OOP/Cab%20booking/app.js))**:
  - Pure presentation and map rendering; sends form submissions to C++ and displays the result.

---

## 🚀 How to Run

### 1. Web Application (Recommended)
Double click or run:
```cmd
start_server.bat
```
This starts **`CabWebServer.exe`** on port 8080 and automatically opens **`http://localhost:8080/`** in your browser.

### 2. Interactive Console Application
```powershell
.\CabBookingApp.exe
```

### 3. Rebuild from C++ Source
```cmd
build.bat
```
Compiles both `CabBookingApp.exe` and `CabWebServer.exe` with MinGW GCC.
