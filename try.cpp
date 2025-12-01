#include <iostream>      // For input/output operations
#include <string>        // For string manipulation
#include <vector>        // For dynamic arrays (e.g., list of flights)
#include <map>           // For key-value pairs (e.g., flightNumber -> Flight object)
#include <mutex>         // For thread safety (mutual exclusion)
#include <thread>        // For simulating concurrent users
#include <chrono>        // For time-related calculations (e.g., days to departure)
#include <fstream>       // For file input/output
#include <iomanip>       // For output formatting (e.g., std::fixed, std::setprecision, std::setw, std::left)
#include <random>        // For generating random booking IDs
#include <memory>        // For std::unique_ptr
#include <limits>        // For std::numeric_limits
#include <queue>         // For std::priority_queue
#include <algorithm>     // For std::max, std::transform
#include <sstream>       // For string stream operations
#include <ctime>         // For tm struct and mktime
#include <cctype>        // For std::tolower

// --- Enums for Priority Logic ---
enum class LoyaltyTier {
    Bronze = 0,
    Silver = 1,
    Gold = 2,
    Platinum = 3
};

enum class CabinClass {
    Economy = 0,
    PremiumEconomy = 1,
    Business = 2
};

// NEW: Enum for Seat Size
enum class SeatSelection {
    Standard,
    XL,
    Free
};

// NEW: Enum for Meal Option
enum class MealOption {
    None,
    Vegetarian,
    NonVegetarian
};

// NEW: Enum for Baggage Add-on
enum class BaggageAddon {
    None,
    One,
    Two
};

// NEW: Enum for Booking Status
enum class BookingStatus {
    Active,
    Cancelled
};

// Helper to convert string to LoyaltyTier
LoyaltyTier stringToLoyaltyTier(const std::string& s) {
    if (s == "Platinum") return LoyaltyTier::Platinum;
    if (s == "Gold") return LoyaltyTier::Gold;
    if (s == "Silver") return LoyaltyTier::Silver;
    return LoyaltyTier::Bronze;
}

// Helper to convert string to CabinClass
CabinClass stringToCabinClass(const std::string& s) {
    if (s == "Business") return CabinClass::Business;
    if (s == "Premium Economy") return CabinClass::PremiumEconomy;
    return CabinClass::Economy;
}

// Helper to convert LoyaltyTier to string
std::string loyaltyTierToString(LoyaltyTier tier) {
    switch (tier) {
        case LoyaltyTier::Platinum: return "Platinum";
        case LoyaltyTier::Gold: return "Gold";
        case LoyaltyTier::Silver: return "Silver";
        case LoyaltyTier::Bronze: return "Bronze";
    }
    return "Unknown";
}

// Helper to convert CabinClass to string
std::string cabinClassToString(CabinClass cabin) {
    switch (cabin) {
        case CabinClass::Business:       return "Business";
        case CabinClass::PremiumEconomy: return "Premium Economy";
        case CabinClass::Economy:        return "Economy";
    }
    return "Unknown";
}

// NEW: Helper to convert SeatSelection to string
std::string seatSelectionToString(SeatSelection size) {
    switch (size) {
        case SeatSelection::XL:       return "XL";
        case SeatSelection::Standard: return "Standard";
        case SeatSelection::Free:     return "Free";
    }
    return "Unknown";
}

// NEW: Helper to convert string to SeatSelection
SeatSelection stringToSeatSelection(const std::string& s) {
    if (s == "XL") return SeatSelection::XL;
    if (s == "Standard") return SeatSelection::Standard;
    return SeatSelection::Free;
}

// NEW: Helper to convert MealOption to string
std::string mealOptionToString(MealOption meal) {
    switch (meal) {
        case MealOption::Vegetarian:    return "Vegetarian";
        case MealOption::NonVegetarian: return "Non-Vegetarian";
        case MealOption::None:          return "None";
    }
    return "Unknown";
}

// NEW: Helper to convert string to MealOption
MealOption stringToMealOption(const std::string& s) {
    if (s == "Vegetarian") return MealOption::Vegetarian;
    if (s == "Non-Vegetarian") return MealOption::NonVegetarian;
    return MealOption::None;
}

// NEW: Helper to convert BaggageAddon to string
std::string baggageAddonToString(BaggageAddon bag) {
    if (bag == BaggageAddon::One)  return "1";
    if (bag == BaggageAddon::Two)  return "2";
    return "None";
}

// NEW: Helper to convert string to BaggageAddon
BaggageAddon stringToBaggageAddon(const std::string& s) {
    if (s == "1") return BaggageAddon::One;
    if (s == "2") return BaggageAddon::Two;
    return BaggageAddon::None;
}

// NEW: Helper to convert BookingStatus to string
std::string bookingStatusToString(BookingStatus status) {
    switch (status) {
        case BookingStatus::Active:    return "Active";
        case BookingStatus::Cancelled: return "Cancelled";
    }
    return "Unknown";
}

// NEW: Helper to convert string to BookingStatus
BookingStatus stringToBookingStatus(const std::string& s) {
    if (s == "Cancelled") return BookingStatus::Cancelled;
    return BookingStatus::Active;
}

// --- User Class ---
class User {
public:
    std::string email;
    std::string name;
    int flightsBooked;
    LoyaltyTier loyaltyTier;
    

    User(const std::string& userEmail, const std::string& userName)
        : email(userEmail), name(userName), flightsBooked(0), loyaltyTier(LoyaltyTier::Bronze) {}
    
    // Deserialize constructor
    User(const std::string& userEmail, const std::string& userName, int flights, LoyaltyTier tier)
        : email(userEmail), name(userName), flightsBooked(flights), loyaltyTier(tier) {}
    
    void updateLoyaltyTier() {
        if (flightsBooked >= 50) {
            loyaltyTier = LoyaltyTier::Platinum;
        } else if (flightsBooked >= 20) {
            loyaltyTier = LoyaltyTier::Gold;
        } else if (flightsBooked >= 10) {
            loyaltyTier = LoyaltyTier::Silver;
        } else {
            loyaltyTier = LoyaltyTier::Bronze;
        }
    }

    std::string serialize() const {
        return email + "," + name + "," + std::to_string(flightsBooked) + "," + loyaltyTierToString(loyaltyTier);
    }
};

// Helper function to deserialize User data from a string
User deserializeUser(const std::string& data) {
    size_t pos = 0;
    size_t prev = 0;
    std::vector<std::string> parts;
    while ((pos = data.find(',', prev)) != std::string::npos) {
        parts.push_back(data.substr(prev, pos - prev));
        prev = pos + 1;
    }
    parts.push_back(data.substr(prev));

    if (parts.size() != 4) {
        throw std::runtime_error("Malformed user data for deserialization: " + data);
    }

    return User(parts[0], parts[1], std::stoi(parts[2]), stringToLoyaltyTier(parts[3]));
}

// --- Forward Declarations ---
class Flight; // Needed by Booking and WaitlistEntry

// --- Booking Class ---
class Booking {
public:
    std::string bookingID;
    std::string passengerName;
    std::string passengerEmail;
    std::string passengerGender;
    std::string flightNumber;
    std::string seatNumber;
    double pricePaid;
    LoyaltyTier passengerLoyaltyTier;
    CabinClass originalCabinClass;
    BookingStatus status; // NEW: Booking status
    SeatSelection seatSelection; // NEW: Seat selection
    MealOption mealOption; // NEW: Meal option
    BaggageAddon baggageAddon; // NEW: Baggage add-on

    // Constructor updated to include all new fields
    Booking(const std::string& id, const std::string& name, const std::string& email,
            const std::string& gender, const std::string& fNum,
            const std::string& sNum, double price,
            LoyaltyTier loyalty, CabinClass cabin, SeatSelection sSelection, MealOption meal, BaggageAddon bag,
            BookingStatus bookStatus = BookingStatus::Active)
        : bookingID(id), passengerName(name), passengerEmail(email),
          passengerGender(gender), flightNumber(fNum),
          seatNumber(sNum), pricePaid(price),
          passengerLoyaltyTier(loyalty), originalCabinClass(cabin), status(bookStatus),
          seatSelection(sSelection), mealOption(meal), baggageAddon(bag) {}

    void displayBookingInfo() const {
        std::cout << "    " << std::left << std::setw(15) << bookingID
                  << std::left << std::setw(20) << passengerName
                  << std::left << std::setw(30) << passengerEmail
                  << std::left << std::setw(15) << flightNumber
                  << std::left << std::setw(10) << seatNumber
                  << "$" << std::right << std::setw(8) << static_cast<int>(pricePaid)
                  << std::left << " " << std::setw(12) << loyaltyTierToString(passengerLoyaltyTier)
                  << std::left << std::setw(18) << cabinClassToString(originalCabinClass)
                  << std::left << std::setw(10) << bookingStatusToString(status)
                  << std::left << " " << std::setw(10) << seatSelectionToString(seatSelection)
                  << std::left << std::setw(15) << mealOptionToString(mealOption)
                  << std::left << std::setw(10) << baggageAddonToString(baggageAddon)
                  << std::endl;
    }

    std::string serialize() const {
        return bookingID + "," + passengerName + "," + passengerEmail + "," + passengerGender + "," +
               flightNumber + "," + seatNumber + "," + std::to_string(pricePaid) + "," +
               loyaltyTierToString(passengerLoyaltyTier) + "," + cabinClassToString(originalCabinClass) + "," +
               bookingStatusToString(status) + "," + seatSelectionToString(seatSelection) + "," + mealOptionToString(mealOption) + "," + baggageAddonToString(baggageAddon);
    }

    static Booking deserialize(const std::string& data) {
        size_t pos = 0;
        size_t prev = 0;
        std::vector<std::string> parts;
        while ((pos = data.find(',', prev)) != std::string::npos) {
            parts.push_back(data.substr(prev, pos - prev));
            prev = pos + 1;
        }
        parts.push_back(data.substr(prev));

        

        return Booking(parts[0], parts[1], parts[2], parts[3], parts[4], parts[5], std::stod(parts[6]),
                       stringToLoyaltyTier(parts[7]), stringToCabinClass(parts[8]), stringToSeatSelection(parts[10]),
                       stringToMealOption(parts[11]), stringToBaggageAddon(parts[12]), stringToBookingStatus(parts[9]));
    }
};

// --- WaitlistEntry Struct ---
enum class WaitlistType {
    Standby,
    Upgrade
};

struct WaitlistEntry {
    std::string bookingID;
    std::string passengerName; // For easier display
    LoyaltyTier loyaltyTier;
    CabinClass originalCabinClass;
    std::chrono::system_clock::time_point requestTime;
    std::string targetFlightNumber; // For standby or upgrade on this flight
    WaitlistType type;

    // Constructor
    WaitlistEntry(const std::string& bID, const std::string& pName, LoyaltyTier lt, CabinClass cc,
                  const std::string& tfNum, WaitlistType t)
                : bookingID(bID), passengerName(pName), loyaltyTier(lt), originalCabinClass(cc),
                  requestTime(std::chrono::system_clock::now()), targetFlightNumber(tfNum), type(t) {}

    void displayInfo() const {
        std::cout << "      - Booking ID: " << bookingID
                  << ", Passenger: " << passengerName
                  << ", Type: " << ((type == WaitlistType::Standby) ? "Standby" : "Upgrade")
                  << ", Target Flight: " << targetFlightNumber
                  << ", Loyalty: " << loyaltyTierToString(loyaltyTier)
                  << ", Cabin: " << cabinClassToString(originalCabinClass) << std::endl;
    }
};

// --- Custom Comparator for Priority Queue ---
// Higher priority means 'less than' in std::priority_queue (max-heap by default)
struct WaitlistEntryComparator {
    bool operator()(const WaitlistEntry& a, const WaitlistEntry& b) const {
        // Priority 1: Loyalty Tier (Platinum > Gold > Silver > Bronze)
        if (a.loyaltyTier != b.loyaltyTier) {
            return a.loyaltyTier < b.loyaltyTier; // Higher enum value means higher priority (so 'less' for max-heap)
        }
        // Priority 2: Original Cabin Class (Business > Premium Economy > Economy)
        if (a.originalCabinClass != b.originalCabinClass) {
            return a.originalCabinClass < b.originalCabinClass; // Higher enum value means higher priority
        }
        // Priority 3: Time of Request (earlier requests receive higher priority)
        return a.requestTime > b.requestTime; // Earlier time (smaller value) means higher priority (so 'greater' for max-heap)
    }
};


// --- Flight Class ---
class Flight {
public:
    std::string flightNumber;
    std::string from; // Renamed from origin
    std::string to;   // Renamed from destination
    std::string departureDate; // Format: YYYY-MM-DD
    std::string departureTime; // Format: HH:MM
    std::string arrivalTime;   // Arrival Time (HH:MM)
    double basePrice;
    int totalSeats;
    int availableSeats;
    std::mutex flightMutex; // Mutex for thread-safe access to availableSeats

    // Constructor updated to include arrivalTime and renamed parameters
    Flight(const std::string& fNum, const std::string& org, const std::string& dest,
           const std::string& depDate, const std::string& depTime, const std::string& arrTime,
           double bPrice, int tSeats)
        : flightNumber(fNum), from(org), to(dest), // Corrected member names
          departureDate(depDate), departureTime(depTime), arrivalTime(arrTime),
          basePrice(bPrice), totalSeats(tSeats), availableSeats(tSeats) {}

    // IMPORTANT: Delete copy constructor and copy assignment operator
    // because std::mutex is not copyable.
    Flight(const Flight&) = delete;
    Flight& operator=(const Flight&) = delete;

    // Allow move construction and assignment (needed for unique_ptr)
    Flight(Flight&&) = default;
    Flight& operator=(Flight&&) = default;


    // Method to calculate the dynamic price of a ticket
    // daysToDeparture: Number of days remaining until the flight departs.
    double calculatePrice(int daysToDeparture) const {
        double price = basePrice;

        // Demand-based surge: Price increases as available seats decrease.
        double demandRatio = 1.0 - static_cast<double>(availableSeats) / totalSeats;
        double demandSurge = basePrice * demandRatio * 0.75; // Up to 75% surge based on demand
        price += demandSurge;

        // Timing-based surge: Price increases as departure date gets closer.
        if (daysToDeparture <= 30) { // Surge starts when 30 days or less to departure
            double timingFactor = (30.0 - std::max(0, daysToDeparture)) / 30.0; // 0 at 30 days, 1 at 0 days
            double timingSurge = basePrice * timingFactor * 0.5; // Up to 50% surge based on timing
            price += timingSurge;
        }

        // Ensures the calculated price is never less than the base price.
        return std::max(basePrice, price);
    }

    // Method to book a seat, ensures thread safety
    double bookSeat(int daysToDeparture) {
        std::lock_guard<std::mutex> lock(flightMutex);

        if (availableSeats > 0) {
            availableSeats--;
            double price = calculatePrice(daysToDeparture);
            std::cout << "    Flight " << flightNumber << ": Seat booked. Available seats: "
                      << availableSeats << "/" << totalSeats << std::endl;
            return price;
        } else {
            std::cout << "    Flight " << flightNumber << ": Booking failed. No seats available." << std::endl;
            return -1.0;
        }
    }

    // Method to cancel a seat, ensures thread safety
    void cancelSeat() {
        std::lock_guard<std::mutex> lock(flightMutex);

        if (availableSeats < totalSeats) {
            availableSeats++;
            std::cout << "    Flight " << flightNumber << ": Seat cancelled. Available seats: "
                      << availableSeats << "/" << totalSeats << std::endl;
        } else {
            std::cout << "    Flight " << flightNumber << ": Cannot cancel, all seats are already available." << std::endl;
        }
    }

    void displayFlightInfo() const {
        std::cout << "    " << std::left << std::setw(10) << flightNumber
                  << std::left << std::setw(12) << from
                  << std::left << std::setw(12) << to
                  << std::left << std::setw(12) << departureDate
                  << std::left << std::setw(10) << departureTime
                  << "$" << std::right << std::setw(8) << static_cast<int>(basePrice)
                  << std::left << " " << std::setw(10) << availableSeats << "/" << totalSeats
                  << std::endl;
    }

    std::string serialize() const {
        return flightNumber + "," + from + "," + to + "," + departureDate + "," +
               departureTime + "," + arrivalTime + "," +
               std::to_string(basePrice) + "," +
               std::to_string(totalSeats) + "," + std::to_string(availableSeats);
    }
};

// --- Functions for File Handling (outside the class) ---

// Function to load flights from a file
void loadFlightsFromFile(const std::string& filename, std::map<std::string, std::unique_ptr<Flight>>& flights) {
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        std::cerr << "Warning: Could not open " << filename << " for reading. Starting with default flights." << std::endl;
        return; // Return early, letting the caller use default flights
    }

    flights.clear(); // Clear existing flights before loading
    std::string line;
    while (std::getline(ifs, line)) {
        try {
            size_t pos = 0;
            size_t prev = 0;
            std::vector<std::string> parts;
            while ((pos = line.find(',', prev)) != std::string::npos) {
                parts.push_back(line.substr(prev, pos - prev));
                prev = pos + 1;
            }
            parts.push_back(line.substr(prev));

            if (parts.size() == 9) {
                flights.insert({parts[0], std::make_unique<Flight>(
                    parts[0], parts[1], parts[2], parts[3], parts[4], parts[5],
                    std::stod(parts[6]), std::stoi(parts[7]))});
                flights.at(parts[0])->availableSeats = std::stoi(parts[8]);
            } else {
                std::cerr << "Warning: Malformed flight data line (expected 9 parts): " << line << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Error loading flight: " << line << " - " << e.what() << std::endl;
        }
    }
    ifs.close();
    std::cout << "Flight data loaded from " << filename << std::endl;
}

// --- XOR Encryption/Decryption Helper ---
std::string xorEncryptDecrypt(const std::string& data, const std::string& key) {
    std::string result = data;
    for (size_t i = 0; i < data.size(); ++i) {
        result[i] = data[i] ^ key[i % key.size()];
    }
    return result;
}

// Function to load bookings from a file (with XOR decryption)
void loadBookingsFromFile(const std::string& filename, std::map<std::string, Booking>& bookings) {
    const std::string xorKey = "mySecretKey";
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs.is_open()) {
        std::cerr << "Warning: Could not open " << filename << " for reading. No bookings loaded." << std::endl;
        return; // Return early
    }

    bookings.clear(); // Clear existing bookings before loading
    std::string line;
    while (std::getline(ifs, line)) {
        try {
            std::string decrypted = xorEncryptDecrypt(line, xorKey);
            Booking booking = Booking::deserialize(decrypted);
            bookings.insert({booking.bookingID, booking});
        } catch (const std::exception& e) {
            std::cerr << "Error loading booking: " << line << " - " << e.what() << std::endl;
        }
    }
    ifs.close();
    std::cout << "Booking data loaded from " << filename << " (decrypted)" << std::endl;
}

// Function to save all flights to a file
void saveFlightsToFile(const std::string& filename, const std::map<std::string, std::unique_ptr<Flight>>& flights) {
    std::ofstream ofs(filename);
    if (ofs.is_open()) {
        for (const auto& pair : flights) {
            ofs << pair.second->serialize() << std::endl;
        }
        ofs.close();
        std::cout << "Flight data saved to " << filename << std::endl;
    } else {
        std::cerr << "Error: Could not open " << filename << " for writing." << std::endl;
    }
}

// Function to save all bookings to a file (with XOR encryption)
void saveBookingsToFile(const std::string& filename, const std::map<std::string, Booking>& bookings) {
    const std::string xorKey = "mySecretKey";
    std::ofstream ofs(filename, std::ios::binary);
    if (ofs.is_open()) {
        for (const auto& pair : bookings) {
            std::string line = pair.second.serialize();
            std::string encrypted = xorEncryptDecrypt(line, xorKey);
            ofs << encrypted << std::endl;
        }
        ofs.close();
        std::cout << "Booking data saved to " << filename << " (encrypted)" << std::endl;
    } else {
        std::cerr << "Error: Could not open " << filename << " for writing." << std::endl;
    }
}

// Function to load users from a file (with XOR decryption)
void loadUsersFromFile(const std::string& filename, std::map<std::string, User>& users) {
    const std::string xorKey = "mySecretKey";
    std::ifstream ifs(filename, std::ios::binary);
    if (!ifs.is_open()) {
        std::cerr << "Warning: Could not open " << filename << " for reading. Starting with no user data." << std::endl;
        return;
    }

    users.clear(); // Clear existing users before loading
    std::string line;
    while (std::getline(ifs, line)) {
        try {
            std::string decrypted = xorEncryptDecrypt(line, xorKey);
            User user = deserializeUser(decrypted);
            users.insert({user.email, user});
        } catch (const std::exception& e) {
            std::cerr << "Error loading user: " << line << " - " << e.what() << std::endl;
        }
    }
    ifs.close();
    std::cout << "User data loaded from " << filename << " (decrypted)" << std::endl;
}

// Function to save all users to a file (with XOR encryption)
void saveUsersToFile(const std::string& filename, const std::map<std::string, User>& users) {
    const std::string xorKey = "mySecretKey";
    std::ofstream ofs(filename, std::ios::binary);
    if (ofs.is_open()) {
        for (const auto& pair : users) {
            std::string line = pair.second.serialize();
            std::string encrypted = xorEncryptDecrypt(line, xorKey);
            ofs << encrypted << std::endl;
        }
        ofs.close();
        std::cout << "User data saved to " << filename << " (encrypted)" << std::endl;
    } else {
        std::cerr << "Error: Could not open " << filename << " for writing." << std::endl;
    }
}


// --- AirlineSystem Class ---
class AirlineSystem {
public:
    std::map<std::string, std::unique_ptr<Flight>> flights;
    std::map<std::string, Booking> bookings;
    std::map<std::string, User> users;
    mutable std::mutex systemMutex;

    // New: Waitlists for standby and upgrade
    std::map<std::string, std::priority_queue<WaitlistEntry, std::vector<WaitlistEntry>, WaitlistEntryComparator>> standbyWaitlists;
    std::map<std::string, std::priority_queue<WaitlistEntry, std::vector<WaitlistEntry>, WaitlistEntryComparator>> upgradeWaitlists;

    std::string generateBookingID() {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_int_distribution<> distrib(100000, 999999);
        return "BOOK" + std::to_string(distrib(gen));
    }

    // Handles the process of booking a regular ticket.
    void bookTicket(const std::string& origin, const std::string& destination, const std::string& date) {
        std::lock_guard<std::mutex> lock(systemMutex);

        std::cout << "\n--- Searching for flights from " << origin << " to " << destination << " on " << date << " ---" << std::endl;
        std::vector<Flight*> matchingFlights;

        std::cout << "    " << std::left << std::setw(10) << "Flight No"
                  << std::left << std::setw(12) << "From"
                  << std::left << std::setw(12) << "To"
                  << std::left << std::setw(12) << "Date"
                  << std::left << std::setw(10) << "Depart"
                  << std::left << std::setw(10) << "Price"
                  << std::left << std::setw(10) << "Seats" << std::endl;
        std::cout << "    " << "........................................................................" << std::endl;

        for (auto& pair : flights) {
            Flight* flight = pair.second.get();
            if (flight->from == origin && flight->to == destination && flight->departureDate == date) {
                matchingFlights.push_back(flight);
                std::cout << "    ";
                flight->displayFlightInfo();
            }
        }

        if (matchingFlights.empty()) {
            std::cout << "No flights found for the specified criteria." << std::endl;
            return;
        }

        std::string selectedFlightNumber;
        Flight* selectedFlight = nullptr;

        while (selectedFlight == nullptr) {
            std::cout << "\nEnter Flight Number to book (e.g., AI101): ";
            std::getline(std::cin, selectedFlightNumber);

            auto it = flights.find(selectedFlightNumber);
            if (it != flights.end()) {
                Flight* potentialFlight = it->second.get();
                bool isValidSelection = false;
                for (Flight* mf : matchingFlights) {
                    if (mf->flightNumber == potentialFlight->flightNumber) {
                        isValidSelection = true;
                        break;
                    }
                }

                if (isValidSelection) {
                    selectedFlight = potentialFlight;
                } else {
                    std::cout << "Invalid flight number. Please select from the listed flights." << std::endl;
                }
            } else {
                std::cout << "Flight number not found. Please try again." << std::endl;
            }
        }


        std::string passengerName, passengerEmail, passengerGender, loyaltyTierStr, cabinClassStr;
        std::cout << "Enter Passenger Name: ";
        std::getline(std::cin, passengerName);
        std::cout << "Enter Passenger Email: ";
        std::getline(std::cin, passengerEmail);

        std::string inputGender;
        while (true) {
            std::cout << "Enter Passenger Gender (Male/Female/Other): ";
            std::getline(std::cin, inputGender);
            std::string tempGender = inputGender;
            std::transform(tempGender.begin(), tempGender.end(), tempGender.begin(), ::tolower);
            if (tempGender == "male" || tempGender == "female" || tempGender == "other") {
                passengerGender = inputGender;
                break;
            }
            std::cout << "Invalid gender. Please enter Male, Female, or Other." << std::endl;
        }

        // Cabin class input validation loop (single prompt)
        while (true) {
            std::cout << "Enter Original Cabin Class (Business/Premium Economy/Economy): ";
            std::getline(std::cin, cabinClassStr);
            std::string tempCabin = cabinClassStr;
            std::transform(tempCabin.begin(), tempCabin.end(), tempCabin.begin(), ::tolower);
            if (tempCabin == "business" || tempCabin == "premium economy" || tempCabin == "economy") {
                break;
            }
            std::cout << "Invalid cabin class. Please enter only Business, Premium Economy, or Economy." << std::endl;
        }

        LoyaltyTier loyalty;
        if (users.count(passengerEmail)) {
            // User exists, update their flight count and loyalty
            users.at(passengerEmail).flightsBooked++;
            users.at(passengerEmail).updateLoyaltyTier();
            loyalty = users.at(passengerEmail).loyaltyTier;
            std::cout << "Welcome back, " << passengerName << "! Your loyalty tier is now " << loyaltyTierToString(loyalty) << "." << std::endl;
        } else {
            // New user
            User newUser(passengerEmail, passengerName);
            newUser.flightsBooked++;
            newUser.updateLoyaltyTier();
            users.insert({passengerEmail, newUser});
            loyalty = newUser.loyaltyTier;
            std::cout << "Welcome, " << passengerName << "! You are a new Bronze member." << std::endl;
        }

        // Seat selection
        SeatSelection seatSelection = SeatSelection::Standard;
        while (true) {
            std::cout << "Select Seat Type (Standard/XL/Free): ";
            std::string seatInput;
            std::getline(std::cin, seatInput);
            std::string tempSeat = seatInput;
            std::transform(tempSeat.begin(), tempSeat.end(), tempSeat.begin(), ::tolower);
            if (tempSeat == "standard") {
                seatSelection = SeatSelection::Standard;
                break;
            } else if (tempSeat == "xl") {
                seatSelection = SeatSelection::XL;
                break;
            } else if (tempSeat == "free") {
                seatSelection = SeatSelection::Free;
                break;
            }
            std::cout << "Invalid seat type. Please enter Standard, XL, or Free." << std::endl;
        }

        // Meal type selection
        MealOption mealOption = MealOption::None;
        while (true) {
            std::cout << "Select Meal Option (None/Vegetarian/Non-Vegetarian): ";
            std::string mealInput;
            std::getline(std::cin, mealInput);
            std::string tempMeal = mealInput;
            std::transform(tempMeal.begin(), tempMeal.end(), tempMeal.begin(), ::tolower);
            if (tempMeal == "none") {
                mealOption = MealOption::None;
                break;
            } else if (tempMeal == "vegetarian") {
                mealOption = MealOption::Vegetarian;
                break;
            } else if (tempMeal == "non-vegetarian" || tempMeal == "nonvegetarian") {
                mealOption = MealOption::NonVegetarian;
                break;
            }
            std::cout << "Invalid meal option. Please enter None, Vegetarian, or Non-Vegetarian." << std::endl;
        }

        // Baggage add-on selection
        BaggageAddon baggageAddon = BaggageAddon::None;
        while (true) {
            std::cout << "Select Baggage Add-on (None/1/2): ";
            std::string bagInput;
            std::getline(std::cin, bagInput);
            std::string tempBag = bagInput;
            std::transform(tempBag.begin(), tempBag.end(), tempBag.begin(), ::tolower);
            if (tempBag == "none" || tempBag == "0") {
                baggageAddon = BaggageAddon::None;
                break;
            } else if (tempBag == "1") {
                baggageAddon = BaggageAddon::One;
                break;
            } else if (tempBag == "2") {
                baggageAddon = BaggageAddon::Two;
                break;
            }
            std::cout << "Invalid baggage add-on. Please enter None, 1, or 2." << std::endl;
        }

        // LoyaltyTier loyalty already declared above
        CabinClass cabin = stringToCabinClass(cabinClassStr);

        int daysToDeparture;
        std::cout << "Enter days until departure (e.g., 30 for a month away, 1 for tomorrow): ";
        std::cin >> daysToDeparture;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "\n--- Attempting to book for " << passengerName << " on Flight " << selectedFlight->flightNumber << " ---" << std::endl;
        double price = selectedFlight->bookSeat(daysToDeparture);
        
        if (price != -1.0) {
            double finalPrice = price;
            if (loyalty == LoyaltyTier::Platinum) {
                finalPrice *= 0.85;
                std::cout << "    Platinum discount applied! (-15%)" << std::endl;
            } else if (loyalty == LoyaltyTier::Gold) {
                finalPrice *= 0.90;
                std::cout << "    Gold discount applied! (-10%)" << std::endl;
            } else if (loyalty == LoyaltyTier::Silver) {
                finalPrice *= 0.95;
                std::cout << "    Silver discount applied! (-5%)" << std::endl;
            }

            std::string bookingID = generateBookingID();
            bookings.insert({bookingID, Booking(bookingID, passengerName, passengerEmail, passengerGender,
                                             selectedFlight->flightNumber, "A1", finalPrice, loyalty, cabin,
                                             seatSelection, mealOption, baggageAddon)});
            std::cout << "\nBooking successful! Details:" << std::endl;
            const Booking& b = bookings.at(bookingID);
            std::cout << "+---------------------------------------------+" << std::endl;
            std::cout << "| Booking ID      : " << b.bookingID << std::endl;
            std::cout << "| Passenger Name  : " << b.passengerName << std::endl;
            std::cout << "| Email           : " << b.passengerEmail << std::endl;
            std::cout << "| Gender          : " << b.passengerGender << std::endl;
            std::cout << "| Flight Number   : " << b.flightNumber << std::endl;
            std::cout << "| Seat Number     : " << b.seatNumber << std::endl;
            std::cout << "| Seat Type       : " << seatSelectionToString(b.seatSelection) << std::endl;
            std::cout << "| Cabin Class     : " << cabinClassToString(b.originalCabinClass) << std::endl;
            std::cout << "| Loyalty Tier    : " << loyaltyTierToString(b.passengerLoyaltyTier) << std::endl;
            std::cout << "| Meal Option     : " << mealOptionToString(b.mealOption) << std::endl;
            std::cout << "| Baggage Add-on  : " << baggageAddonToString(b.baggageAddon) << std::endl;
            std::cout << "| Price Paid      : $" << static_cast<int>(b.pricePaid) << std::endl;
            std::cout << "| Status          : " << bookingStatusToString(b.status) << std::endl;
            std::cout << "+---------------------------------------------+" << std::endl;

            saveFlightsToFile("flights.txt", flights);
            saveBookingsToFile("bookings.txt", bookings);
            saveUsersToFile("users.txt", users);
        }
    }

    void emergencyBookTicket(const std::string& origin, const std::string& destination, const std::string& date) {
        std::lock_guard<std::mutex> lock(systemMutex);

        std::cout << "\n--- EMERGENCY BOOKING: Searching for flights from " << origin << " to " << destination << " on " << date << " ---" << std::endl;
        std::vector<Flight*> matchingFlights;

        for (auto& pair : flights) {
            Flight* flight = pair.second.get();
            if (flight->from == origin && flight->to == destination && flight->departureDate == date) {
                matchingFlights.push_back(flight);
                std::cout << "    ";
                flight->displayFlightInfo();
            }
        }

        if (matchingFlights.empty()) {
            std::cout << "No flights found for the specified criteria." << std::endl;
            return;
        }

        std::string selectedFlightNumber;
        Flight* selectedFlight = nullptr;

        while (selectedFlight == nullptr) {
            std::cout << "\nEnter Flight Number for emergency booking: ";
            std::getline(std::cin, selectedFlightNumber);

            auto it = flights.find(selectedFlightNumber);
            if (it != flights.end()) {
                Flight* potentialFlight = it->second.get();
                bool isValidSelection = false;
                for (Flight* mf : matchingFlights) {
                    if (mf->flightNumber == potentialFlight->flightNumber) {
                        isValidSelection = true;
                        break;
                    }
                }

                if (isValidSelection) {
                    selectedFlight = potentialFlight;
                } else {
                    std::cout << "Invalid flight number. Please select from the listed flights." << std::endl;
                }
            } else {
                std::cout << "Flight number not found. Please try again." << std::endl;
            }
        }

        std::string filePath;
        std::cout << "Please provide a file path for emergency verification (e.g., C:\\emergency_doc.pdf): ";
        std::getline(std::cin, filePath);
        std::cout << "File '" << filePath << "' submitted for verification. (In a real system, this would be processed.)" << std::endl;

        std::string passengerName, passengerEmail, passengerGender, loyaltyTierStr, cabinClassStr;
        std::cout << "Enter Passenger Name: ";
        std::getline(std::cin, passengerName);
        std::cout << "Enter Passenger Email: ";
        std::getline(std::cin, passengerEmail);
        std::cout << "Enter Passenger Gender (Male/Female/Other): ";
        std::getline(std::cin, passengerGender);
        std::cout << "Enter Loyalty Tier (Platinum/Gold/Silver/Bronze): ";
        std::getline(std::cin, loyaltyTierStr);
        std::cout << "Enter Original Cabin Class (Business/Premium Economy/Economy): ";
        std::getline(std::cin, cabinClassStr);

        LoyaltyTier loyalty = stringToLoyaltyTier(loyaltyTierStr);
        CabinClass cabin = stringToCabinClass(cabinClassStr);

        int daysToDeparture = 1;

        std::cout << "\n--- Attempting emergency booking for " << passengerName << " on Flight " << selectedFlight->flightNumber << " ---" << std::endl;
        double price = selectedFlight->bookSeat(daysToDeparture);
        
        if (price != -1.0) {
            double finalPrice = price * 0.75;
            if (loyalty == LoyaltyTier::Platinum) {
                finalPrice *= 0.85;
                std::cout << "    Platinum discount applied! (-15%)" << std::endl;
            } else if (loyalty == LoyaltyTier::Gold) {
                finalPrice *= 0.90;
                std::cout << "    Gold discount applied! (-10%)" << std::endl;
            } else if (loyalty == LoyaltyTier::Silver) {
                finalPrice *= 0.95;
                std::cout << "    Silver discount applied! (-5%)" << std::endl;
            }
            std::cout << "    Emergency discount applied! (-25%)" << std::endl;

        std::string bookingID = generateBookingID();
        bookings.insert({bookingID, Booking(bookingID, passengerName, passengerEmail, passengerGender,
                                         selectedFlight->flightNumber, "A1", finalPrice, loyalty, cabin,
                                         SeatSelection::Standard, MealOption::None, BaggageAddon::None)});
        std::cout << "Emergency Booking successful! Final Price: $" << static_cast<int>(finalPrice) << ". Details:" << std::endl;
        bookings.at(bookingID).displayBookingInfo();
        }
    }

    void modifyTicket(const std::string& bookingID, const std::string& newDate) {
        std::lock_guard<std::mutex> lock(systemMutex);

        auto it = bookings.find(bookingID);
        if (it == bookings.end()) {
            std::cout << "Error: Booking with ID " << bookingID << " not found." << std::endl;
            return;
        }

        Booking& oldBooking = it->second;
        std::cout << "\n--- Modifying Booking ID: " << bookingID << " ---" << std::endl;
        oldBooking.displayBookingInfo();


        auto oldFlightIt = flights.find(oldBooking.flightNumber);
        if (oldFlightIt == flights.end()) {
            std::cout << "Error: Original flight not found for this booking." << std::endl;
            return;
        }
        
        const std::string& oldFrom = oldFlightIt->second->from;
        const std::string& oldTo = oldFlightIt->second->to;

        oldFlightIt->second->cancelSeat();
        
        std::cout << "\n--- Searching for flights from " << oldFrom << " to " << oldTo << " on " << newDate << " ---" << std::endl;
        std::vector<Flight*> matchingFlights;

        std::cout << "+-------------------------------------------------------------------------+" << std::endl;
        std::cout << "|             Flights from " << std::left << std::setw(11) << oldFrom 
                  << " to " << std::left << std::setw(11) << oldTo 
                  << " on " << std::left << std::setw(11) << newDate << " |" << std::endl;
        std::cout << "+-------------------------------------------------------------------------+" << std::endl;
        std::cout << "| " << std::left << std::setw(10) << "Flight No"
                  << "| " << std::left << std::setw(12) << "From"
                  << "| " << std::left << std::setw(12) << "To"
                  << "| " << std::left << std::setw(12) << "Depart"
                  << "| " << std::left << std::setw(10) << "Seats" << std::endl;
        std::cout << "+-------------------------------------------------------------------------+" << std::endl;

        bool found = false;
        for (auto& pair : flights) {
            Flight* flight = pair.second.get();
            if (flight->from == oldFrom && flight->to == oldTo && flight->departureDate == newDate) {
                matchingFlights.push_back(flight);
                found = true;
                std::cout << "| " << std::left << std::setw(10) << flight->flightNumber
                          << "| " << std::left << std::setw(12) << flight->from
                          << "| " << std::left << std::setw(12) << flight->to
                          << "| " << std::left << std::setw(12) << flight->departureTime
                          << "| " << std::left << std::setw(10) << (flight->availableSeats > 0 ? "Yes" : "No")
                          << "|" << std::endl;
            }
        }
        std::cout << "+-------------------------------------------------------------------------+" << std::endl;

        if (!found) {
            std::cout << "|                      No flights found for this route.                   |" << std::endl;
            std::cout << "+-------------------------------------------------------------------------+" << std::endl;
            return;
        }

        std::string newFlightNumber;
        Flight* newFlight = nullptr;
        while (newFlight == nullptr) {
            std::cout << "\nEnter New Flight Number to rebook (e.g., AI101): ";
            std::getline(std::cin, newFlightNumber);

            auto newFlightIt = flights.find(newFlightNumber);
            if (newFlightIt != flights.end()) {
                bool isValidSelection = false;
                for (Flight* mf : matchingFlights) {
                    if (mf->flightNumber == newFlightIt->second->flightNumber) {
                        newFlight = newFlightIt->second.get();
                        isValidSelection = true;
                        break;
                    }
                }
                if (!isValidSelection) {
                    std::cout << "Invalid flight number. Please select from the listed flights." << std::endl;
                }
            } else {
                std::cout << "Flight number not found. Please try again." << std::endl;
            }
        }

        std::tm dep_tm = {};
        std::istringstream dep_ss(newDate);
        dep_ss >> std::get_time(&dep_tm, "%Y-%m-%d");

        std::time_t dep_time_c = std::mktime(&dep_tm);
        std::chrono::system_clock::time_point dep_time_point = std::chrono::system_clock::from_time_t(dep_time_c);
        std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
        
        int newDaysToDeparture = std::chrono::duration_cast<std::chrono::hours>(dep_time_point - now).count() / 24;
        if (newDaysToDeparture < 0) newDaysToDeparture = 0;

        double newPrice = newFlight->bookSeat(newDaysToDeparture);

        if (newPrice != -1.0) {
            oldFlightIt->second->cancelSeat();
            
            if (oldBooking.passengerLoyaltyTier == LoyaltyTier::Platinum) {
                newPrice *= 0.85;
            } else if (oldBooking.passengerLoyaltyTier == LoyaltyTier::Gold) {
                newPrice *= 0.90;
            } else if (oldBooking.passengerLoyaltyTier == LoyaltyTier::Silver) {
                newPrice *= 0.95;
            }

            oldBooking.flightNumber = newFlight->flightNumber;
            oldBooking.pricePaid = newPrice;
            oldBooking.status = BookingStatus::Active;
            
            std::cout << "\nBooking modified successfully! New details:" << std::endl;
            oldBooking.displayBookingInfo();

            saveFlightsToFile("flights.txt", flights);
            saveBookingsToFile("bookings.txt", bookings);
            saveUsersToFile("users.txt", users);
        } else {
            std::cout << "Modification failed: New flight has no available seats. Original booking retained." << std::endl;
            oldFlightIt->second->bookSeat(30);
        }
    }

    void cancelTicket(const std::string& bookingID) {
        std::lock_guard<std::mutex> lock(systemMutex);

        auto it = bookings.find(bookingID);
        if (it != bookings.end()) {
            Booking& bookingToCancel = it->second;
            std::cout << "\n--- Cancelling Booking ID: " << bookingID << " ---" << std::endl;

            // Display in table format (like modifyTicket)
            std::cout << "+---------------------------------------------+" << std::endl;
            std::cout << "| Booking ID      : " << bookingToCancel.bookingID << std::endl;
            std::cout << "| Passenger Name  : " << bookingToCancel.passengerName << std::endl;
            std::cout << "| Email           : " << bookingToCancel.passengerEmail << std::endl;
            std::cout << "| Gender          : " << bookingToCancel.passengerGender << std::endl;
            std::cout << "| Flight Number   : " << bookingToCancel.flightNumber << std::endl;
            std::cout << "| Seat Number     : " << bookingToCancel.seatNumber << std::endl;
            std::cout << "| Seat Type       : " << seatSelectionToString(bookingToCancel.seatSelection) << std::endl;
            std::cout << "| Cabin Class     : " << cabinClassToString(bookingToCancel.originalCabinClass) << std::endl;
            std::cout << "| Loyalty Tier    : " << loyaltyTierToString(bookingToCancel.passengerLoyaltyTier) << std::endl;
            std::cout << "| Meal Option     : " << mealOptionToString(bookingToCancel.mealOption) << std::endl;
            std::cout << "| Baggage Add-on  : " << baggageAddonToString(bookingToCancel.baggageAddon) << std::endl;
            std::cout << "| Price Paid      : $" << static_cast<int>(bookingToCancel.pricePaid) << std::endl;
            std::cout << "| Status          : " << bookingStatusToString(bookingToCancel.status) << std::endl;
            std::cout << "+---------------------------------------------+" << std::endl;

            auto flightIt = flights.find(bookingToCancel.flightNumber);
            if (flightIt != flights.end()) {
                flightIt->second->cancelSeat();
                
                auto userIt = users.find(bookingToCancel.passengerEmail);
                if (userIt != users.end()) {
                    userIt->second.flightsBooked--;
                    userIt->second.updateLoyaltyTier();
                    std::cout << "User " << userIt->second.name << " now has " << userIt->second.flightsBooked
                              << " flights and a loyalty tier of " << loyaltyTierToString(userIt->second.loyaltyTier) << "." << std::endl;
                }

                bookings.erase(it);
                std::cout << "Booking " << bookingID << " cancelled successfully and removed from the system." << std::endl;
                saveFlightsToFile("flights.txt", flights);
                saveBookingsToFile("bookings.txt", bookings);
                saveUsersToFile("users.txt", users);
            } else {
                std::cout << "Error: Flight " << bookingToCancel.flightNumber << " not found for seat cancellation." << std::endl;
                bookings.erase(it);
            }
        } else {
            std::cout << "Error: Booking with ID " << bookingID << " not found." << std::endl;
        }
    }

    void addToWaitlist(const std::string& bookingID, const std::string& targetFlightNum, WaitlistType type) {
        std::lock_guard<std::mutex> lock(systemMutex);
        auto bookingIt = bookings.find(bookingID);
        if (bookingIt == bookings.end()) {
            std::cout << "Error: Booking ID " << bookingID << " not found. Cannot add to waitlist." << std::endl;
            return;
        }
        Booking& booking = bookingIt->second;
        Flight* targetFlight = nullptr;
        auto flightIt = flights.find(targetFlightNum);
        if (flightIt != flights.end()) {
            targetFlight = flightIt->second.get();
        } else {
            std::cout << "Error: Target flight " << targetFlightNum << " not found. Cannot add to waitlist." << std::endl;
            return;
        }
        if (targetFlight->availableSeats > 0) {
            std::cout << "Flight " << targetFlightNum << " has available seats. No need for waitlist." << std::endl;
            return;
        }
        WaitlistEntry entry(bookingID, booking.passengerName, booking.passengerLoyaltyTier,
                            booking.originalCabinClass, targetFlightNum, type);
        if (type == WaitlistType::Standby) {
            standbyWaitlists[targetFlightNum].push(entry);
            std::cout << "Added booking " << bookingID << " to standby list for flight " << targetFlightNum << std::endl;
        } else {
            upgradeWaitlists[targetFlightNum].push(entry);
            std::cout << "Added booking " << bookingID << " to upgrade list for flight " << targetFlightNum << std::endl;
        }
    }

    

    void displayAllFlights() const {
        std::lock_guard<std::mutex> lock(systemMutex);
        std::cout << "\n--- Available Flights ---" << std::endl;
        std::cout << "+-------------------------------------------------------------------------+" << std::endl;
        std::cout << "| " << std::left << std::setw(10) << "Flight No"
                  << "| " << std::left << std::setw(12) << "From"
                  << "| " << std::left << std::setw(12) << "To"
                  << "| " << std::left << std::setw(12) << "Date"
                  << "| " << std::left << std::setw(12) << "Depart"
                  << "| " << std::left << std::setw(12) << "Arrive"
                  << "|" << std::endl;
        std::cout << "+-------------------------------------------------------------------------+" << std::endl;
        
        if (flights.empty()) {
            std::cout << "| No flights available.                                                     |" << std::endl;
        } else {
            for (const auto& pair : flights) {
                std::cout << "| " << std::left << std::setw(10) << pair.second->flightNumber
                          << "| " << std::left << std::setw(12) << pair.second->from
                          << "| " << std::left << std::setw(12) << pair.second->to
                          << "| " << std::left << std::setw(12) << pair.second->departureDate
                          << "| " << std::left << std::setw(12) << pair.second->departureTime
                          << "| " << std::left << std::setw(12) << pair.second->arrivalTime
                          << "|" << std::endl;
            }
        }
        std::cout << "+-------------------------------------------------------------------------+" << std::endl;
    }

    void displayAllBookings() const {
        std::lock_guard<std::mutex> lock(systemMutex);
        std::cout << "\n--- All Bookings ---" << std::endl;
        std::cout << "    " << std::left << std::setw(15) << "Booking ID"
                  << std::left << std::setw(20) << "Passenger"
                  << std::left << std::setw(30) << "Email"
                  << std::left << std::setw(15) << "Flight"
                  << std::left << std::setw(10) << "Seat"
                  << std::left << std::setw(10) << "Price"
                  << std::left << std::setw(12) << "Loyalty"
                  << std::left << std::setw(18) << "Cabin"
                  << std::left << std::setw(10) << "Status" << std::endl;
        std::cout << "    " << "................................................................................................................................" << std::endl;

        if (bookings.empty()) {
            std::cout << "No bookings made yet." << std::endl;
            return;
        }
        for (const auto& pair : bookings) {
            pair.second.displayBookingInfo();
        }
    }

    void displayAllBookingsIncludingCancelled() const {
        std::lock_guard<std::mutex> lock(systemMutex);
        std::cout << "\n--- All Bookings (Including Cancelled) ---" << std::endl;
        if (bookings.empty()) {
            std::cout << "No bookings made yet." << std::endl;
            return;
        }
        for (const auto& pair : bookings) {
            pair.second.displayBookingInfo();
        }
    }



    void saveData(const std::string& flightsFile, const std::string& bookingsFile, const std::string& usersFile) const {
        std::lock_guard<std::mutex> lock(systemMutex);
        saveFlightsToFile(flightsFile, flights);
        saveBookingsToFile(bookingsFile, bookings);
        saveUsersToFile(usersFile, users);
    }

    void loadData(const std::string& flightsFile, const std::string& bookingsFile, const std::string& usersFile) {
        std::lock_guard<std::mutex> lock(systemMutex);
        loadFlightsFromFile(flightsFile, flights);
        loadBookingsFromFile(bookingsFile, bookings);
        loadUsersFromFile(usersFile, users);
    }

    void simulateConcurrentBookings() {
        std::cout << "\n--- Simulating Concurrent Bookings (10 users) ---" << std::endl;
        std::vector<std::thread> userThreads;
        for (int i = 0; i < 10; ++i) {
            std::string passengerName = "SimUser_" + std::to_string(i + 1);
            std::string passengerEmail = "simuser" + std::to_string(i + 1) + "@example.com";
            std::string passengerGender = (i % 2 == 0) ? "Male" : "Female";
            LoyaltyTier simLoyalty;
            if (i < 50) simLoyalty = LoyaltyTier::Platinum;
            else if (i < 30) simLoyalty = LoyaltyTier::Gold;
            else if (i < 10) simLoyalty = LoyaltyTier::Silver;
            else simLoyalty = LoyaltyTier::Bronze;
            CabinClass simCabin = CabinClass::Economy;
            Flight* targetFlight = nullptr;
            auto it = flights.find("AI001");
            if (it != flights.end()) {
                targetFlight = it->second.get();
            }
            if (targetFlight) {
                userThreads.emplace_back([this, targetFlight, passengerName, passengerEmail, passengerGender, simLoyalty, simCabin]() {
                    std::lock_guard<std::mutex> lock(systemMutex);
                    int daysToDeparture = 30;
                    double price = targetFlight->bookSeat(daysToDeparture);
                    if (price != -1.0) {
                        std::string bookingID = generateBookingID();
                        bookings.insert({bookingID, Booking(bookingID, passengerName, passengerEmail, passengerGender,
                                                           targetFlight->flightNumber, "A1", price, simLoyalty, simCabin,
                                                           SeatSelection::Standard, MealOption::None, BaggageAddon::None)});
                        std::cout << "Simulated booking successful for " << passengerName << " on " << targetFlight->flightNumber << std::endl;
                    } else {
                        std::cout << "Simulated booking failed for " << passengerName << " on " << targetFlight->flightNumber << ". Adding to standby." << std::endl;
                        std::string bookingID = generateBookingID();
                        bookings.insert({bookingID, Booking(bookingID, passengerName, passengerEmail, passengerGender,
                                                           targetFlight->flightNumber, "N/A", 0.0, simLoyalty, simCabin,
                                                           SeatSelection::Standard, MealOption::None, BaggageAddon::None)});
                    }
                });
            } else {
                std::cerr << "Error: Flight AI001 not found for concurrent simulation. Please ensure 'AI001' is in flights.txt and has low total seats for effective waitlist testing." << std::endl;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        for (auto& t : userThreads) {
            t.join();
        }
        std::cout << "--- Concurrent booking simulation finished ---" << std::endl;
        displayAllFlights();
        displayAllBookings();
    }
};

// --- Main Function ---
int main() {
    AirlineSystem system;
    const std::string flightsFile = "flights.txt";
    const std::string bookingsFile = "bookings.txt";
    const std::string usersFile = "users.txt";

    system.loadData(flightsFile, bookingsFile, usersFile);

    int choice;
    do {
        std::cout << "\n===== Airline Reservation System =====" << std::endl;
        std::cout << "1. Book a Ticket" << std::endl;
        std::cout << "2. Modify a Ticket" << std::endl;
        std::cout << "3. Cancel a Ticket" << std::endl;
        std::cout << "4. Save Data" << std::endl;
        std::cout << "5. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
            case 1: {
                std::string from, to, date;
                std::cout << "Enter From: ";
                std::getline(std::cin, from);
                std::cout << "Enter To: ";
                std::getline(std::cin, to);
                std::cout << "Enter Departure Date (YYYY-MM-DD): ";
                std::getline(std::cin, date);
                system.bookTicket(from, to, date);
                break;
            }
            case 2: {
                std::string bookingID, newDate;
                std::cout << "Enter Booking ID to modify: ";
                std::getline(std::cin, bookingID);
                std::cout << "Enter New Departure Date (YYYY-MM-DD): ";
                std::getline(std::cin, newDate);
                system.modifyTicket(bookingID, newDate);
                break;
            }
            case 3: {
                std::string bookingID;
                std::cout << "Enter Booking ID to cancel: ";
                std::getline(std::cin, bookingID);
                system.cancelTicket(bookingID);
                break;
            }
            case 4:
                system.saveData(flightsFile, bookingsFile, usersFile);
                break;
            case 5:
                std::cout << "Exiting Airline Reservation System. Goodbye!" << std::endl;
                system.saveData(flightsFile, bookingsFile, usersFile);
                break;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
    } while (choice != 5);
    return 0;
}