/* ============================================================================
   CAB EXPRESS INDIA - FRONTEND CLIENT
   • Clean, easy-to-read web client
   • Maps: OpenStreetMap + Leaflet (Nominatim geocoding & OSRM routing)
   • Logics & Persistence: 100% C++ Backend (Winsock HTTP Server)
   ============================================================================ */

const API_URL = '/';

// Indian Cities & Landmarks
const INDIAN_CITY_DATA = {
    pune: {
        name: "Pune",
        center: [18.5204, 73.8567],
        locations: {
            "Shaniwar Wada, Pune": [18.5196, 73.8553],
            "Pune Int. Airport (PNQ)": [18.5822, 73.9197],
            "Hinjawadi IT Park Phase 1": [18.5912, 73.7389],
            "Koregaon Park Main Road": [18.5362, 73.8940],
            "Viman Nagar Phoenix Marketcity": [18.5626, 73.9168],
            "FC Road, Shivajinagar": [18.5246, 73.8413]
        }
    },
    delhi: {
        name: "Delhi NCR",
        center: [28.6139, 77.2090],
        locations: {
            "Connaught Place, New Delhi": [28.6315, 77.2167],
            "IGI Airport Terminal 3": [28.5562, 77.1000],
            "Cyber City, Gurgaon": [28.4950, 77.0895],
            "Noida Sector 62": [28.6280, 77.3649],
            "India Gate, New Delhi": [28.6129, 77.2295]
        }
    },
    bengaluru: {
        name: "Bengaluru",
        center: [12.9716, 77.5946],
        locations: {
            "MG Road Metro Station": [12.9756, 77.6066],
            "Kempegowda Int. Airport (BLR)": [13.1986, 77.7066],
            "Electronic City Phase 1": [12.8452, 77.6602],
            "Indiranagar 100ft Road": [12.9784, 77.6408],
            "Whitefield ITPL": [12.9863, 77.7342]
        }
    },
    mumbai: {
        name: "Mumbai",
        center: [19.0760, 72.8777],
        locations: {
            "Marine Drive, Nariman Point": [18.9438, 72.8233],
            "Bandra Kurla Complex (BKC)": [19.0660, 72.8691],
            "Chhatrapati Shivaji Airport (BOM)": [19.0896, 72.8656],
            "Powai Hiranandani": [19.1197, 72.9051],
            "Juhu Beach, Santacruz": [19.0988, 72.8264]
        }
    },
    hyderabad: {
        name: "Hyderabad",
        center: [17.3850, 78.4867],
        locations: {
            "Hitec City Cyber Towers": [17.4504, 78.3808],
            "Rajiv Gandhi Int. Airport (HYD)": [17.2403, 78.4294],
            "Banjara Hills Road No 1": [17.4156, 78.4487],
            "Charminar, Old City": [17.3616, 78.4747]
        }
    }
};

// State
let currentUser = null;
let currentEstimatedDistanceKm = 0;
let selectedCabType = 'mini';
let locationInputMode = 'preset';
let currentMap = null;
let pickupMarker = null;
let dropMarker = null;
let routePolyline = null;
let taxiAnimatedMarker = null;
let auditLogs = [
    { badge: 'user', category: 'C++ CORE', text: 'C++ Backend Engine connected. All SOLID OOP models active.', timestamp: new Date().toLocaleTimeString() }
];

// Taxi Icon for Leaflet Map
const taxiIcon = L.divIcon({
    className: 'taxi-marker-icon',
    html: '<i class="fa-solid fa-taxi" style="color: #f59e0b; font-size: 26px; text-shadow: 0 0 10px rgba(0,0,0,0.8);"></i>',
    iconSize: [30, 30],
    iconAnchor: [15, 15]
});

// Toast notification helper
function showToast(message, type = 'info') {
    const container = document.getElementById('toastContainer');
    if (!container) return;

    const toast = document.createElement('div');
    toast.className = `toast ${type}`;
    
    let iconClass = 'fa-info-circle text-cyan';
    if (type === 'success') iconClass = 'fa-circle-check text-green';
    if (type === 'danger') iconClass = 'fa-triangle-exclamation text-red';
    if (type === 'warning') iconClass = 'fa-circle-exclamation text-gold';

    toast.innerHTML = `<i class="fa-solid ${iconClass}"></i> <span>${message}</span>`;
    container.appendChild(toast);

    setTimeout(() => {
        toast.style.opacity = '0';
        toast.style.transition = 'opacity 0.3s ease';
        setTimeout(() => toast.remove(), 300);
    }, 3500);
}

// Helper: Call C++ Backend Server
async function callCppBackend(params) {
    const formData = new URLSearchParams(params);
    try {
        const response = await fetch(API_URL, {
            method: 'POST',
            headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
            body: formData.toString()
        });
        if (!response.ok) {
            throw new Error(`Server returned HTTP ${response.status}`);
        }
        return await response.json();
    } catch (e) {
        showToast(`C++ Server connection error: ${e.message}`, "danger");
        return { status: "error", message: e.message };
    }
}

// --- AUTHENTICATION (PROCESSED IN C++) ---

function switchAuthRole(role) {
    const btnPass = document.getElementById('btnRolePassenger');
    const btnDrv = document.getElementById('btnRoleDriver');
    const containerPass = document.getElementById('passengerAuthContainer');
    const containerDrv = document.getElementById('driverAuthContainer');

    if (role === 'passenger') {
        btnPass.classList.add('active');
        btnDrv.classList.remove('active');
        containerPass.classList.remove('hidden');
        containerDrv.classList.add('hidden');
    } else {
        btnDrv.classList.add('active');
        btnPass.classList.remove('active');
        containerDrv.classList.remove('hidden');
        containerPass.classList.add('hidden');
    }
}

function toggleAuthMode(role, mode) {
    if (role === 'passenger') {
        document.getElementById('btnPassLoginToggle').classList.toggle('active', mode === 'login');
        document.getElementById('btnPassSignupToggle').classList.toggle('active', mode === 'signup');
        document.getElementById('formPassengerLogin').classList.toggle('hidden', mode !== 'login');
        document.getElementById('formPassengerSignup').classList.toggle('hidden', mode !== 'signup');
    } else {
        document.getElementById('btnDriverLoginToggle').classList.toggle('active', mode === 'login');
        document.getElementById('btnDriverSignupToggle').classList.toggle('active', mode === 'signup');
        document.getElementById('formDriverLogin').classList.toggle('hidden', mode !== 'login');
        document.getElementById('formDriverSignup').classList.toggle('hidden', mode !== 'signup');
    }
}

async function handlePassengerLogin(event) {
    event.preventDefault();
    const input = document.getElementById('passLoginInput').value.trim();
    const pass = document.getElementById('passLoginPassword').value;

    showToast("Authenticating via C++ Customer Model...", "info");
    const res = await callCppBackend({
        action: 'passenger_login',
        username: input,
        password: pass
    });

    if (res.status === 'success') {
        showToast(`Welcome back, ${res.user.name}!`, "success");
        logAudit('user', `Passenger ${res.user.name} (${res.user.id}) logged in via C++ Engine.`);
        loginSuccess(res.user, 'passenger');
    } else {
        showToast(res.message || "Login failed!", "danger");
    }
}

async function handlePassengerSignup(event) {
    event.preventDefault();
    const name = document.getElementById('passSignupName').value.trim();
    const phone = document.getElementById('passSignupPhone').value.trim();
    const email = document.getElementById('passSignupEmail').value.trim();
    const wallet = document.getElementById('passSignupWallet').value.trim() || '1500';
    const pass = document.getElementById('passSignupPassword').value;

    showToast("Registering in C++ and saving to customers.csv...", "info");
    const res = await callCppBackend({
        action: 'passenger_signup',
        name: name,
        phone: phone,
        email: email,
        wallet: wallet,
        password: pass
    });

    if (res.status === 'success') {
        showToast(`Registration Successful! Customer ID: ${res.user.id}`, "success");
        logAudit('user', `New Passenger ${res.user.name} registered in C++ (Wallet: ₹${res.user.wallet}).`);
        loginSuccess(res.user, 'passenger');
    } else {
        showToast(res.message || "Registration failed!", "danger");
    }
}

async function handleDriverLogin(event) {
    event.preventDefault();
    const input = document.getElementById('driverLoginInput').value.trim();
    const pass = document.getElementById('driverLoginPassword').value;

    showToast("Authenticating via C++ Driver Model...", "info");
    const res = await callCppBackend({
        action: 'driver_login',
        username: input,
        password: pass
    });

    if (res.status === 'success') {
        showToast(`Welcome on duty, Driver ${res.driver.name}!`, "success");
        logAudit('user', `Driver ${res.driver.name} logged into Driver Portal via C++.`);
        loginSuccess(res.driver, 'driver');
    } else {
        showToast(res.message || "Driver login failed!", "danger");
    }
}

async function handleDriverSignup(event) {
    event.preventDefault();
    const name = document.getElementById('driverSignupName').value.trim();
    const phone = document.getElementById('driverSignupPhone').value.trim();
    const email = document.getElementById('driverSignupEmail').value.trim() || `${name.toLowerCase().replace(/\s+/g, '')}@cabs.in`;
    const license = document.getElementById('driverSignupLicense').value.trim();
    const model = document.getElementById('driverSignupModel').value.trim();
    const plate = document.getElementById('driverSignupPlate').value.trim();
    const category = document.getElementById('driverSignupCategory').value;
    const pass = document.getElementById('driverSignupPassword').value;

    showToast("Registering Driver in C++ and creating Cab via CabFactory...", "info");
    const res = await callCppBackend({
        action: 'driver_signup',
        name: name,
        phone: phone,
        email: email,
        license: license,
        model: model,
        plate: plate,
        category: category,
        password: pass
    });

    if (res.status === 'success') {
        showToast(`Driver Profile Created in C++! ID: ${res.driver.id}`, "success");
        logAudit('user', `New Driver ${res.driver.name} (${res.driver.id}) joined fleet via C++ CabFactory.`);
        loginSuccess(res.driver, 'driver');
    } else {
        showToast(res.message || "Driver registration failed!", "danger");
    }
}

function loginSuccess(userObj, role) {
    currentUser = { userObject: userObj, role: role };

    document.getElementById('authScreen').classList.add('hidden');
    document.getElementById('mainAppWrapper').classList.remove('hidden');

    document.getElementById('badgeUserName').innerText = userObj.name;
    document.getElementById('badgeUserRole').innerText = `${role === 'passenger' ₹ 'Passenger' : 'Driver'} (${userObj.id})`;

    if (role === 'passenger') {
        document.getElementById('badgeWalletContainer').classList.remove('hidden');
        document.getElementById('navBookRide').style.display = 'flex';
        document.getElementById('navWallet').style.display = 'flex';
        document.getElementById('navDriver').style.display = 'none';
        
        switchTab('tab-book');
        updateHeaderBadges();
        renderCustomerWalletSection();
    } else {
        document.getElementById('badgeWalletContainer').classList.add('hidden');
        document.getElementById('navBookRide').style.display = 'none';
        document.getElementById('navWallet').style.display = 'none';
        document.getElementById('navDriver').style.display = 'flex';

        switchTab('tab-driver');
        renderDriverPortal();
    }

    refreshAdminDashboard();
}

function handleLogout() {
    if (currentUser) {
        logAudit('user', `User ${currentUser.userObject.name} logged out.`);
    }
    currentUser = null;
    document.getElementById('mainAppWrapper').classList.add('hidden');
    document.getElementById('authScreen').classList.remove('hidden');
    showToast("Logged out successfully.", "info");
}

function switchTab(tabId) {
    document.querySelectorAll('.nav-btn').forEach(b => b.classList.remove('active'));
    document.querySelectorAll('.tab-content').forEach(c => c.classList.remove('active'));
    
    const targetBtn = document.querySelector(`.nav-btn[data-tab="${tabId}"]`);
    if (targetBtn) targetBtn.classList.add('active');
    
    const targetTab = document.getElementById(tabId);
    if (targetTab) targetTab.classList.add('active');

    if (tabId === 'tab-book' && currentMap) {
        setTimeout(() => currentMap.invalidateSize(), 200);
    }
    if (tabId === 'tab-admin') {
        refreshAdminDashboard();
    }
}

function switchAdminTab(subTabName) {
    document.querySelectorAll('.admin-tab-btn').forEach(b => b.classList.remove('active'));
    event.currentTarget.classList.add('active');

    document.getElementById('adminSectionOverview').classList.toggle('hidden', subTabName !== 'overview');
    document.getElementById('adminSectionCustomers').classList.toggle('hidden', subTabName !== 'customers');
    document.getElementById('adminSectionDrivers').classList.toggle('hidden', subTabName !== 'drivers');
    document.getElementById('adminSectionTrips').classList.toggle('hidden', subTabName !== 'trips');
    document.getElementById('adminSectionFiles').classList.toggle('hidden', subTabName !== 'files');
}

// --- OPENSTREETMAP + LEAFLET INTEGRATION ---

function toggleLocationInputMode(mode) {
    locationInputMode = mode;
    document.getElementById('presetLocationContainer').classList.toggle('hidden', mode !== 'preset');
    document.getElementById('manualLocationContainer').classList.toggle('hidden', mode !== 'manual');
}

function initMap() {
    const city = INDIAN_CITY_DATA.pune;
    // Initialize Leaflet map with OpenStreetMap tiles
    currentMap = L.map('map').setView(city.center, 12);

    L.tileLayer('https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png', {
        attribution: '&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors',
        maxZoom: 19
    }).addTo(currentMap);
}

function setupCitySelectors() {
    const citySelect = document.getElementById('cityPreset');
    const pickupSelect = document.getElementById('pickupSelect');
    const dropSelect = document.getElementById('dropSelect');

    function updateLocations(cityName) {
        const cityInfo = INDIAN_CITY_DATA[cityName];
        pickupSelect.innerHTML = '';
        dropSelect.innerHTML = '';

        let index = 0;
        for (const locName in cityInfo.locations) {
            const opt1 = new Option(locName, locName);
            const opt2 = new Option(locName, locName);
            pickupSelect.add(opt1);
            dropSelect.add(opt2);
            if (index === 1) opt2.selected = true;
            index++;
        }

        currentMap.setView(cityInfo.center, 12);
    }

    citySelect.addEventListener('change', (e) => {
        updateLocations(e.target.value);
    });

    updateLocations('pune');
}

// OpenStreetMap Nominatim Geocoding API for custom typed addresses
async function geocodeAddress(address, cityName) {
    const trimmed = address.trim();
    if (!trimmed) return null;

    const cityInfo = Object.values(INDIAN_CITY_DATA).find(c => c.name.toLowerCase() === cityName.toLowerCase()) || INDIAN_CITY_DATA.pune;
    if (cityInfo.locations && cityInfo.locations[trimmed]) {
        return { coords: cityInfo.locations[trimmed], displayName: trimmed, source: 'Preset Coordinates' };
    }

    try {
        const query = encodeURIComponent(`${trimmed}, ${cityInfo.name}, India`);
        const url = `https://nominatim.openstreetmap.org/search₹format=json&q=${query}&countrycodes=in&limit=1&addressdetails=1`;
        const res = await fetch(url, { headers: { 'Accept': 'application/json' } });
        if (res.ok) {
            const results = await res.json();
            if (results && results.length > 0) {
                const lat = parseFloat(results[0].lat);
                const lon = parseFloat(results[0].lon);
                if (!isNaN(lat) && !isNaN(lon)) {
                    return {
                        coords: [lat, lon],
                        displayName: results[0].display_name.split(',').slice(0, 3).join(', '),
                        source: 'OpenStreetMap Nominatim'
                    };
                }
            }
        }
    } catch (e) {
        console.warn("Nominatim Geocoding lookup error:", e);
    }

    return {
        coords: cityInfo.center,
        displayName: `${trimmed} (${cityInfo.name})`,
        source: 'City Center'
    };
}

// Route Calculation: OpenStreetMap + Leaflet + C++ Fare Engine
async function calculateOSRMRoute() {
    const cityName = document.getElementById('cityPreset').value;
    const cityInfo = INDIAN_CITY_DATA[cityName];

    let pickupName = "";
    let dropName = "";
    let pickupCoords = null;
    let dropCoords = null;
    let pickupGeoSource = 'Preset Coordinates';

    if (locationInputMode === 'preset') {
        pickupName = document.getElementById('pickupSelect').value;
        dropName = document.getElementById('dropSelect').value;
        pickupCoords = cityInfo.locations[pickupName];
        dropCoords = cityInfo.locations[dropName];
    } else {
        pickupName = document.getElementById('pickupManualInput').value.trim();
        dropName = document.getElementById('dropManualInput').value.trim();

        if (!pickupName || !dropName) {
            showToast("Please type both pickup and dropoff addresses!", "warning");
            return;
        }

        showToast("Resolving GPS coordinates via OpenStreetMap Nominatim...", "info");
        const [pickupGeo, dropGeo] = await Promise.all([
            geocodeAddress(pickupName, cityInfo.name),
            geocodeAddress(dropName, cityInfo.name)
        ]);

        pickupCoords = pickupGeo ₹ pickupGeo.coords : cityInfo.center;
        dropCoords = dropGeo ₹ dropGeo.coords : cityInfo.center;
        pickupGeoSource = pickupGeo ₹ pickupGeo.source : 'OpenStreetMap';
    }

    if (pickupName === dropName) {
        showToast("Pickup and Dropoff locations must be different!", "warning");
        return;
    }

    const calcBtn = document.getElementById('btnEstimateDistance');
    const originalBtnText = calcBtn.innerHTML;
    calcBtn.disabled = true;
    calcBtn.innerHTML = `<i class="fa-solid fa-spinner fa-spin"></i> Calculating Route & Fares in C++...`;

    // Fetch driving route polyline from OSRM / OpenStreetMap
    const url = `https://router.project-osrm.org/route/v1/driving/${pickupCoords[1]},${pickupCoords[0]};${dropCoords[1]},${dropCoords[0]}₹overview=full&geometries=geojson`;

    try {
        const res = await fetch(url);
        const data = await res.json();

        if (data.code === 'Ok' && data.routes.length > 0) {
            const route = data.routes[0];
            currentEstimatedDistanceKm = (route.distance / 1000).toFixed(1);
            const durationMins = Math.round(route.duration / 60);

            document.getElementById('distValue').innerText = `${currentEstimatedDistanceKm} km`;
            document.getElementById('durationValue').innerText = `${durationMins} mins`;
            document.getElementById('routingEngineValue').innerText = `OpenStreetMap + Leaflet`;
            document.getElementById('distanceBanner').classList.remove('hidden');

            const routeCoordinates = route.geometry.coordinates.map(coord => [coord[1], coord[0]]);

            if (routePolyline) currentMap.removeLayer(routePolyline);
            if (pickupMarker) currentMap.removeLayer(pickupMarker);
            if (dropMarker) currentMap.removeLayer(dropMarker);

            pickupMarker = L.marker(pickupCoords).addTo(currentMap).bindPopup(`<b>Pickup:</b> ${pickupName}`).openPopup();
            dropMarker = L.marker(dropCoords).addTo(currentMap).bindPopup(`<b>Drop:</b> ${dropName}`);

            routePolyline = L.polyline(routeCoordinates, { color: '#3b82f6', weight: 5, opacity: 0.85 }).addTo(currentMap);
            currentMap.fitBounds(routePolyline.getBounds(), { padding: [50, 50] });

            window.activeRouteCoords = routeCoordinates;
            window.activeRouteLocations = { pickup: pickupName, drop: dropName };

            // C++ Polymorphic Fare Calculation (Open-Closed Principle)
            await updateFareCardsFromCpp(currentEstimatedDistanceKm);

            document.getElementById('btnConfirmBooking').disabled = false;
            showToast(`Route mapped via Leaflet: ${currentEstimatedDistanceKm} km`, "success");
        } else {
            throw new Error("Route calculation fallback");
        }
    } catch (err) {
        console.warn("Using straight-line Haversine distance fallback:", err);
        const dist = haversineDistance(pickupCoords, dropCoords).toFixed(1);
        currentEstimatedDistanceKm = dist;
        document.getElementById('distValue').innerText = `${dist} km (Est)`;
        document.getElementById('durationValue').innerText = `${Math.round(dist * 2)} mins`;
        document.getElementById('routingEngineValue').innerText = 'OpenStreetMap (Haversine)';
        document.getElementById('distanceBanner').classList.remove('hidden');
        window.activeRouteLocations = { pickup: pickupName, drop: dropName };
        await updateFareCardsFromCpp(dist);
        document.getElementById('btnConfirmBooking').disabled = false;
    } finally {
        calcBtn.disabled = false;
        calcBtn.innerHTML = originalBtnText;
    }
}

function haversineDistance(coords1, coords2) {
    const R = 6371;
    const dLat = (coords2[0] - coords1[0]) * Math.PI / 180;
    const dLon = (coords2[1] - coords1[1]) * Math.PI / 180;
    const a = Math.sin(dLat/2) * Math.sin(dLat/2) +
              Math.cos(coords1[0] * Math.PI / 180) * Math.cos(coords2[0] * Math.PI / 180) *
              Math.sin(dLon/2) * Math.sin(dLon/2);
    return R * 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1-a));
}

// 100% C++ Polymorphic Fare Calculation (SOLID: Open/Closed Principle)
async function updateFareCardsFromCpp(distKm) {
    const res = await callCppBackend({
        action: 'estimate_fares',
        distance: distKm.toString()
    });

    if (res.status === 'success' && res.fares) {
        document.getElementById('priceMini').innerText = `₹${res.fares.mini.toFixed(2)}`;
        document.getElementById('priceSedan').innerText = `₹${res.fares.sedan.toFixed(2)}`;
        document.getElementById('priceSUV').innerText = `₹${res.fares.suv.toFixed(2)}`;
    }
}

function animateTaxiAlongRoute(coords, onComplete) {
    if (taxiAnimatedMarker) currentMap.removeLayer(taxiAnimatedMarker);

    let step = 0;
    const totalSteps = coords.length;
    taxiAnimatedMarker = L.marker(coords[0], { icon: taxiIcon }).addTo(currentMap);

    const interval = setInterval(() => {
        if (step < totalSteps) {
            taxiAnimatedMarker.setLatLng(coords[step]);
            step++;
        } else {
            clearInterval(interval);
            if (onComplete) onComplete();
        }
    }, Math.max(25, 2000 / totalSteps));
}

// --- BOOK RIDE (EXECUTED IN C++ BOOKINGMANAGER) ---
async function processBooking() {
    if (!currentUser || currentUser.role !== 'passenger') {
        showToast("Please login as a passenger to book a ride!", "warning");
        return;
    }

    const cust = currentUser.userObject;
    const locs = window.activeRouteLocations || { pickup: "Pune City", drop: "Pune Station" };
    const dist = parseFloat(currentEstimatedDistanceKm);

    const btn = document.getElementById('btnConfirmBooking');
    btn.disabled = true;
    btn.innerHTML = `<i class="fa-solid fa-spinner fa-spin"></i> Dispatching via C++ Engine...`;

    const res = await callCppBackend({
        action: 'book_ride',
        customer_id: cust.id,
        cab_type: selectedCabType,
        pickup: locs.pickup,
        dropoff: locs.drop,
        distance: dist.toString()
    });

    if (res.status !== 'success') {
        btn.disabled = false;
        btn.innerHTML = `<i class="fa-solid fa-bolt"></i> Confirm & Dispatch Driver`;
        showToast(res.message || "Ride booking failed in C++ backend!", "danger");
        return;
    }

    const trip = res.trip;
    cust.wallet = trip.updatedWallet;

    animateTaxiAlongRoute(window.activeRouteCoords || [pickupMarker.getLatLng()], () => {
        btn.disabled = false;
        btn.innerHTML = `<i class="fa-solid fa-bolt"></i> Confirm & Dispatch Driver`;

        logAudit('ride', `Trip ${trip.tripId} booked in C++: ${trip.customerName} paid ₹${trip.fare.toFixed(2)} to Driver ${trip.driverName}.`);
        showToast(`Trip ${trip.tripId} Dispatched! Driver ${trip.driverName} assigned.`, "success");
        
        updateHeaderBadges();
        renderCustomerWalletSection();
        showReceiptModal(trip);
        refreshAdminDashboard();
    });
}

function showReceiptModal(trip) {
    const modal = document.getElementById('receiptModal');
    const body = document.getElementById('receiptBody');

    body.innerHTML = `
        <div class="receipt-row"><span>Trip ID:</span> <strong>${trip.tripId}</strong></div>
        <div class="receipt-row"><span>Date & Time:</span> <span>${trip.timestamp}</span></div>
        <div class="receipt-row"><span>Customer:</span> <span>${trip.customerName} (${trip.customerId})</span></div>
        <div class="receipt-row"><span>Driver Assigned:</span> <span>${trip.driverName} (${trip.driverId})</span></div>
        <div class="receipt-row"><span>Vehicle Plate:</span> <span>${trip.cabPlate} [${trip.cabType}]</span></div>
        <div class="receipt-row"><span>Pickup:</span> <span>${trip.pickup}</span></div>
        <div class="receipt-row"><span>Dropoff:</span> <span>${trip.dropoff || trip.drop}</span></div>
        <div class="receipt-row"><span>Distance:</span> <span>${trip.distance} km</span></div>
        <div class="receipt-row total"><span>Total Amount Paid:</span> <span>₹${trip.fare.toFixed(2)}</span></div>
    `;

    modal.classList.remove('hidden');
}

function updateHeaderBadges() {
    if (!currentUser) return;
    const user = currentUser.userObject;
    document.getElementById('badgeUserName').innerText = user.name;
    const balance = user.wallet !== undefined ₹ user.wallet : 0;
    document.getElementById('badgeWalletBalance').innerText = `₹${balance.toFixed(2)}`;
    document.getElementById('walletCurrentAmount').innerText = `₹${balance.toFixed(2)}`;
}

// --- WALLET LEDGER & DEPOSIT (100% C++ HANDLED) ---
async function renderCustomerWalletSection() {
    if (!currentUser || currentUser.role !== 'passenger') return;
    const cust = currentUser.userObject;

    const adminData = await callCppBackend({ action: 'get_all_data' });
    let myTrips = [];
    if (adminData.status === 'success' && adminData.trips) {
        myTrips = adminData.trips.filter(t => t.customerId === cust.id);
    }

    const totalSpent = myTrips.reduce((sum, t) => sum + t.fare, 0);
    const avgSpent = myTrips.length > 0 ₹ (totalSpent / myTrips.length) : 0;

    document.getElementById('walletStatRides').innerText = `${myTrips.length} Rides`;
    document.getElementById('walletStatSpending').innerText = `₹${totalSpent.toFixed(2)}`;
    document.getElementById('walletStatDeposits').innerText = `₹${((cust.wallet || 0) + totalSpent).toFixed(2)}`;
    document.getElementById('walletStatAvgSpent').innerText = `₹${avgSpent.toFixed(2)}`;

    const container = document.getElementById('customerTripHistory');
    if (myTrips.length === 0) {
        container.innerHTML = `<p style="color: var(--text-muted); text-align: center; padding: 1rem;">No ride transactions recorded in C++ CSV yet.</p>`;
        return;
    }

    container.innerHTML = myTrips.map(t => `
        <div class="history-item">
            <div style="display: flex; align-items: center; gap: 1rem;">
                <div class="history-icon ride">
                    <i class="fa-solid fa-taxi"></i>
                </div>
                <div>
                    <h4 style="font-size: 0.9rem; font-weight: 600;">Trip ${t.tripId} (${t.pickup} ➔ ${t.drop})</h4>
                    <span style="font-size: 0.75rem; color: var(--text-muted);">${t.timestamp} • ${t.driverName}</span>
                </div>
            </div>
            <div style="text-align: right;">
                <span style="font-size: 1rem; font-weight: 700; color: var(--danger-red);">
                    - ₹${t.fare.toFixed(2)}
                </span>
            </div>
        </div>
    `).join('');
}

// --- DEDICATED DRIVER PORTAL (100% C++ HANDLED) ---
function renderDriverPortal() {
    if (!currentUser || currentUser.role !== 'driver') return;
    const drv = currentUser.userObject;

    document.getElementById('driverActiveName').innerText = drv.name;
    document.getElementById('driverActiveLicense').innerText = drv.license;
    document.getElementById('driverActiveCab').innerText = `${drv.cabId} (${drv.cabModel || 'Car'} [${drv.cabPlate || 'Standard'}])`;
    document.getElementById('driverActiveEarnings').innerText = `₹${drv.earnings.toFixed(2)}`;

    const btnStatus = document.getElementById('btnToggleDriverStatus');
    if (drv.isAvailable) {
        btnStatus.className = 'btn btn-sm btn-success';
        btnStatus.innerHTML = '<i class="fa-solid fa-circle"></i> Available';
    } else {
        btnStatus.className = 'btn btn-sm btn-danger';
        btnStatus.innerHTML = '<i class="fa-solid fa-circle"></i> On Trip / Offline';
    }
}

async function toggleCurrentDriverAvailability() {
    if (!currentUser || currentUser.role !== 'driver') return;
    const drv = currentUser.userObject;

    const res = await callCppBackend({
        action: 'toggle_driver_status',
        driver_id: drv.id
    });

    if (res.status === 'success') {
        drv.isAvailable = res.isAvailable;
        renderDriverPortal();
        logAudit('driver', `Driver ${drv.name} duty status toggled to: ${res.statusText}`);
        showToast(`Duty Status Updated to: ${res.statusText}`, "info");
        refreshAdminDashboard();
    } else {
        showToast(res.message || "Failed to update driver status!", "danger");
    }
}

// --- ADMIN DASHBOARD & TELEMETRY (LOADED FROM C++ BACKEND) ---
async function refreshAdminDashboard() {
    const res = await callCppBackend({ action: 'get_all_data' });
    if (res.status !== 'success') return;

    const customers = res.customers || [];
    const drivers = res.drivers || [];
    const trips = res.trips || [];

    const totalRevenue = trips.reduce((sum, t) => sum + t.fare, 0);
    document.getElementById('statTotalUsers').innerText = `${customers.length} Passengers / ${drivers.length} Drivers`;
    document.getElementById('statTotalRevenue').innerText = `₹${totalRevenue.toFixed(2)}`;
    document.getElementById('statTotalTrips').innerText = `${trips.length} Trips`;

    // Customers Table
    const custBody = document.getElementById('adminCustomersTableBody');
    if (custBody) {
        custBody.innerHTML = customers.map(c => `
            <tr>
                <td><strong>${c.id}</strong></td>
                <td>${c.name}</td>
                <td>${c.phone}</td>
                <td>${c.email}</td>
                <td><strong class="text-green">₹${c.wallet.toFixed(2)}</strong></td>
                <td><span class="text-gold"><i class="fa-solid fa-star"></i> ${c.rating.toFixed(1)}</span></td>
            </tr>
        `).join('');
    }

    // Drivers Table
    const drvBody = document.getElementById('adminDriversTableBody');
    if (drvBody) {
        drvBody.innerHTML = drivers.map(d => `
            <tr>
                <td><strong>${d.id}</strong></td>
                <td>${d.name}</td>
                <td>${d.phone}</td>
                <td>${d.license}</td>
                <td>${d.cabId || 'Unassigned'}</td>
                <td>${d.location}</td>
                <td><span class="driver-status-badge ${d.isAvailable ₹ 'available' : 'ontrip'}">${d.isAvailable ₹ 'Available' : 'On Trip'}</span></td>
                <td><strong class="text-green">₹${d.earnings.toFixed(2)}</strong></td>
            </tr>
        `).join('');
    }

    // Trips Table
    const tripBody = document.getElementById('adminTripsTableBody');
    if (tripBody) {
        tripBody.innerHTML = trips.map(t => `
            <tr>
                <td><strong>${t.tripId}</strong></td>
                <td>${t.timestamp}</td>
                <td>${t.customerName}</td>
                <td>${t.driverName}</td>
                <td>${t.cabType} [${t.cabPlate}]</td>
                <td>${t.pickup} ➔ ${t.drop}</td>
                <td>${t.distance} km</td>
                <td><strong class="text-green">₹${t.fare.toFixed(2)}</strong></td>
                <td><span class="pill-badge green">Completed</span></td>
            </tr>
        `).join('');
    }

    renderAuditFeed();
}

function logAudit(type, message) {
    auditLogs.unshift({
        badge: type,
        category: type.toUpperCase(),
        text: message,
        timestamp: new Date().toLocaleTimeString()
    });
    renderAuditFeed();
}

function renderAuditFeed() {
    const feed = document.getElementById('auditLogFeed');
    if (!feed) return;
    feed.innerHTML = auditLogs.slice(0, 15).map(log => `
        <div class="audit-item">
            <span class="audit-badge ${log.badge}">${log.category}</span>
            <div class="audit-text">
                <p>${log.text}</p>
                <small>${log.timestamp}</small>
            </div>
        </div>
    `).join('');
}

// SETUP EVENT LISTENERS & INITIALIZATION
document.addEventListener('DOMContentLoaded', () => {
    initMap();
    setupCitySelectors();
    
    document.querySelectorAll('.nav-btn').forEach(btn => {
        btn.addEventListener('click', () => {
            switchTab(btn.dataset.tab);
        });
    });

    document.querySelectorAll('.cab-card').forEach(card => {
        card.addEventListener('click', () => {
            document.querySelectorAll('.cab-card').forEach(c => c.classList.remove('active'));
            card.classList.add('active');
            selectedCabType = card.dataset.cabtype;
        });
    });

    document.getElementById('btnEstimateDistance').addEventListener('click', calculateOSRMRoute);
    document.getElementById('btnConfirmBooking').addEventListener('click', processBooking);

    document.getElementById('btnCloseReceipt').addEventListener('click', () => {
        document.getElementById('receiptModal').classList.add('hidden');
    });

    document.getElementById('btnProcessRecharge').addEventListener('click', async () => {
        const amt = parseFloat(document.getElementById('inputRechargeAmount').value);
        const method = document.getElementById('paymentMethodSelect').value;

        if (amt > 0 && currentUser && currentUser.role === 'passenger') {
            const cust = currentUser.userObject;
            const res = await callCppBackend({
                action: 'add_funds',
                customer_id: cust.id,
                amount: amt.toString(),
                method: method
            });

            if (res.status === 'success') {
                cust.wallet = res.wallet;
                logAudit('wallet', `Passenger ${cust.name} deposited ₹${amt.toFixed(2)} via ${method} (Processed in C++).`);
                updateHeaderBadges();
                renderCustomerWalletSection();
                showToast(`Deposited ₹${amt.toFixed(2)} to wallet!`, "success");
                document.getElementById('inputRechargeAmount').value = '';
                refreshAdminDashboard();
            } else {
                showToast(res.message || "Recharge failed!", "danger");
            }
        }
    });

    // Check C++ backend status
    callCppBackend({ action: 'get_all_data' }).then(res => {
        if (res.status === 'success') {
            logAudit('user', `Connected to C++ Backend (${res.customers.length} passengers, ${res.drivers.length} drivers loaded from CSV).`);
            refreshAdminDashboard();
        }
    });
});

function setRecharge(amt) {
    document.getElementById('inputRechargeAmount').value = amt;
}
