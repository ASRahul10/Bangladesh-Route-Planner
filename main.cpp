
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <sstream>
#include <cctype>

using namespace std;

struct Edge {
    int destination;
    int distance;
    int cost;
};

struct ScheduleInfo {
    string name;
    string type;
    int depMinutes;       
    int availableSeats;    
    double fareMultiplier;
    bool divSupport[8];   
};

const int NUM_VEHICLES = 3;
const string VEHICLE_NAMES[NUM_VEHICLES] = {"Bus", "Car", "Train"};

vector<string> cities;
vector<vector<Edge>> graphs[NUM_VEHICLES];

int routeCount = 0;
long long dfsOps = 0;
const int MAX_DFS_ROUTES = 25;
const long long MAX_DFS_OPS = 200000;
const string DATA_FILE = "routes_data.txt";
const string FILE_HEADER = "V2_3VEHICLES";

const int NUM_BUSES = 20;
ScheduleInfo busList[NUM_BUSES] = {
    {"Al-Mobaraka / Tisha",   "Non-AC",       6 * 60 + 0,   14, 1.00, {true,  true,  false, false, false, false, false, false}},
    {"Hanif Enterprise",      "Non-AC",       7 * 60 + 0,   18, 1.00, {true,  true,  true,  true,  true,  true,  true,  true}},
    {"Shyamoli NR Travels",   "AC / Non-AC",  8 * 60 + 0,   20, 1.15, {true,  true,  true,  true,  true,  true,  true,  true}},
    {"Ena Transport",         "Hyundai AC",   8 * 60 + 30,  12, 1.50, {true,  true,  true,  false, false, true,  true,  true}},
    {"Green Line Paribahan",  "Scania AC",    9 * 60 + 0,    9, 1.85, {true,  true,  true,  true,  false, true,  false, false}},
    {"Shohagh Paribahan",     "AC / Sleeper",10 * 60 + 30,  15, 1.65, {true,  true,  false, true,  true,  false, false, false}},
    {"Desh Travels",          "Hyundai AC",  11 * 60 + 30,  14, 1.55, {true,  true,  true,  false, false, false, false, false}},
    {"Nabil Paribahan",       "AC / Non-AC", 12 * 60 + 30,  16, 1.25, {true,  false, true,  false, false, false, true,  false}},
    {"Agomony Express",       "Non-AC / AC", 13 * 60 + 30,  14, 1.05, {true,  false, true,  false, false, false, true,  false}},
    {"SR Travels",            "AC / Non-AC", 14 * 60 + 30,  11, 1.30, {true,  false, true,  false, false, false, true,  false}},
    {"National Travels",      "Hyundai AC",  15 * 60 + 0,   10, 1.55, {true,  false, true,  true,  false, false, false, false}},
    {"Eagle Paribahan",       "Non-AC / AC", 15 * 60 + 30,  19, 1.05, {true,  false, false, true,  true,  false, false, false}},
    {"Soudia Coach Service",  "AC / Non-AC", 16 * 60 + 0,   11, 1.25, {true,  true,  false, false, false, false, false, false}},
    {"SB Super Deluxe",       "Non-AC / AC", 17 * 60 + 30,  13, 1.15, {true,  false, true,  true,  false, false, false, false}},
    {"Soukhin Paribahan",     "Non-AC",      18 * 60 + 30,  22, 1.00, {true,  false, false, false, false, false, false, true}},
    {"Rajib Enterprise",      "Non-AC / AC", 19 * 60 + 30,  15, 1.05, {true,  false, false, false, false, false, true,  true}},
    {"Mamun Enterprise",      "Non-AC",      21 * 60 + 0,   17, 1.00, {true,  false, false, false, false, true,  false, false}},
    {"Saintmartin Paribahan", "Sleeper AC",  21 * 60 + 30,   4, 1.90, {true,  true,  false, false, false, false, false, false}},
    {"London Express",        "MAN/Benz AC", 22 * 60 + 0,    7, 1.80, {true,  true,  true,  false, false, true,  false, false}},
    {"Sakura Paribahan",      "AC / Non-AC", 22 * 60 + 30,  16, 1.15, {true,  false, false, true,  true,  false, false, false}}
};

const int NUM_TRAINS = 24;
ScheduleInfo trainList[NUM_TRAINS] = {
    {"Subarna Express",        "Non-Stop AC",     7 * 60 + 0,   28, 1.40, {true,  true,  false, false, false, false, false, false}},
    {"Sonar Bangla Express",   "Non-Stop AC",    17 * 60 + 0,   22, 1.40, {true,  true,  false, false, false, false, false, false}},
    {"Cox's Bazar Express",    "AC / Chair",     22 * 60 + 30,  18, 1.30, {true,  true,  false, false, false, false, false, false}},
    {"Turna Express",          "Night AC/Sleep", 23 * 60 + 30,  24, 1.50, {true,  true,  false, false, false, false, false, false}},
    {"Parabat Express",        "AC / Chair",      6 * 60 + 20,  25, 1.20, {true,  false, false, false, false, true,  false, false}},
    {"Kalni Express",          "Chair / AC",     14 * 60 + 55,  30, 1.10, {true,  false, false, false, false, true,  false, false}},
    {"Upaban Express",         "Night AC/Sleep", 20 * 60 + 30,  20, 1.40, {true,  false, false, false, false, true,  false, false}},
    {"Banalata Express",       "Non-Stop AC",    13 * 60 + 30,  15, 1.40, {true,  false, true,  false, false, false, false, false}},
    {"Silk City Express",      "AC / Chair",     14 * 60 + 40,  26, 1.20, {true,  false, true,  false, false, false, false, false}},
    {"Padma Express",          "Night AC/Chair", 23 * 60 + 0,   19, 1.25, {true,  false, true,  false, false, false, false, false}},
    {"Sundarban Express",      "AC / Chair",      8 * 60 + 15,  24, 1.20, {true,  false, false, true,  false, false, false, false}},
    {"Ruposhi Bangla Express", "AC / Chair",     10 * 60 + 45,  27, 1.20, {true,  false, false, true,  false, false, false, false}},
    {"Chitra Express",         "AC / Sleeper",   19 * 60 + 30,  21, 1.35, {true,  false, true,  true,  false, false, false, false}},
    {"Nilsagar Express",       "AC / Chair",      6 * 60 + 40,  25, 1.20, {true,  false, true,  false, false, false, true,  false}},
    {"Rangpur Express",        "AC / Chair",      9 * 60 + 10,  22, 1.20, {true,  false, true,  false, false, false, true,  false}},
    {"Ekota Express",          "AC / Chair",     10 * 60 + 15,  20, 1.20, {true,  false, true,  false, false, false, true,  false}},
    {"Panchagarh Express",     "Non-Stop AC",    23 * 60 + 30,  16, 1.35, {true,  false, true,  false, false, false, true,  false}},
    {"Tista Express",          "AC / Chair",      7 * 60 + 30,  32, 1.00, {true,  false, false, false, false, false, false, true}},
    {"Haor Express",           "Chair / AC",     22 * 60 + 15,  28, 1.10, {true,  false, false, false, false, false, false, true}},
    {"Bijoy Express",          "AC / Chair",      9 * 60 + 0,   23, 1.15, {true,  true,  false, false, false, false, false, true}},
    {"Paharika Express",       "AC / Chair",      9 * 60 + 0,   24, 1.15, {false, true,  false, false, false, true,  false, false}},
    {"Kapotaksha Express",     "Chair / AC",     14 * 60 + 30,  26, 1.05, {false, false, true,  true,  false, false, false, false}},
    {"Titumir Express",        "Chair / AC",      6 * 60 + 20,  29, 1.00, {false, false, true,  false, false, false, true,  false}},
    {"Simanta Express",        "Night AC/Chair", 21 * 60 + 15,  21, 1.15, {false, false, true,  true,  false, false, true,  false}}
};

//jate code crash na kore...
string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) start++;
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

string toLowerStr(string s) {
    for (char& c : s) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

bool parseStrictInt(const string& raw, int& value) {
    string line = trim(raw);
    if (line.empty()) return false;
    try {
        size_t pos = 0;
        long long val = stoll(line, &pos);
        if (pos != line.size() || val < INT_MIN || val > INT_MAX) return false;
        value = static_cast<int>(val);
        return true;
    } catch (...) {
        return false;
    }
}

bool readInt(const string& prompt, int& value) {
    cout << prompt;
    string line;
    getline(cin, line);
    return parseStrictInt(line, value);
}

string readLineTrimmed(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return trim(s);
}

// Feature #3: Search/Select City by EITHER City ID OR City Name
int resolveCityInput(const string& prompt) {
    string raw = readLineTrimmed(prompt);//city name or id inter dawar joonno
    if (raw.empty()) {
        cout << "[Error] City input cannot be empty!\n";
        return -1;
    }

    int V = static_cast<int>(cities.size());//মোট শহরের সংখ্যা নেওয়া
    int id = -1;
    if (parseStrictInt(raw, id)) {//city id/name check kore
        if (id >= 0 && id < V) {
            return id;
        }
        cout << "[Error] Invalid City ID '" << raw << "'! Valid IDs are 0 to " << (V - 1) << ".\n";
        return -1;
    }

    string lowerRaw = toLowerStr(raw);
    for (int i = 0; i < V; i++) {
        if (toLowerStr(cities[i]) == lowerRaw) {
            return i;
        }
    }

    cout << "[Error] City '" << raw << "' not found! Check spelling or enter City ID.\n";
    return -1;//konotar sathe na mille "City not found" dekhai
}

string formatTime12h(int totalMinutes) {//bus ba train charar time tracking kora hoi
    int dayOffset = totalMinutes / 1440;
    int minsInDay = totalMinutes % 1440;
    int hour24 = minsInDay / 60;
    int minute = minsInDay % 60;
    string period = (hour24 >= 12) ? "PM" : "AM";
    int hour12 = hour24 % 12;
    if (hour12 == 0) hour12 = 12;

    ostringstream oss;
    oss << setw(2) << setfill('0') << hour12 << ":"
        << setw(2) << setfill('0') << minute << " " << period;
    if (dayOffset > 0) {
        oss << " (+" << dayOffset << "d)";
    }
    return oss.str();
}

int getCityDivision(int cityId) {
    if (cityId >= 0 && cityId <= 12) return 0;   // Dhaka
    if (cityId >= 13 && cityId <= 23) return 1;  // Chattogram
    if (cityId >= 24 && cityId <= 31) return 2;  // Rajshahi
    if (cityId >= 32 && cityId <= 41) return 3;  // Khulna
    if (cityId >= 42 && cityId <= 47) return 4;  // Barishal
    if (cityId >= 48 && cityId <= 51) return 5;  // Sylhet
    if (cityId >= 52 && cityId <= 59) return 6;  // Rangpur
    if (cityId >= 60 && cityId <= 63) return 7;  // Mymensingh
    return -1; // Custom added city
}
//bus ba train er route serve kore  ck kore
 bool doesScheduleServeRoute(const ScheduleInfo& item, int idx, bool isTrain, int src, int dest) {
    int d1 = getCityDivision(src);
    int d2 = getCityDivision(dest);
    if (d1 == -1 || d2 == -1) {
        if (!isTrain) {
            return (idx == 1 || idx == 2 || idx == 3 || idx == 4);
        } else {
            return (idx == 0 || idx == 4 || idx == 8 || idx == 10 || idx == 14);
        }
    }
    return item.divSupport[d1] && item.divSupport[d2];
}

int calculateTicketPrice(const ScheduleInfo& item, int baseCheapestCost) {
    int raw = static_cast<int>(baseCheapestCost * item.fareMultiplier);
    int rounded = ((raw + 5) / 10) * 10;
    return max(25, rounded);
}

int selectVehicle() {
    cout << "\nSelect Vehicle:\n";
    cout << "  1. Bus\n";
    cout << "  2. Car\n";
    cout << "  3. Train\n";
    int vChoice;
    if (!readInt("Enter Vehicle choice (1-3): ", vChoice) || vChoice < 1 || vChoice > 3) {
        cout << "[Error] Invalid vehicle choice! Please enter 1, 2, or 3.\n";
        return -1;
    }
    return vChoice - 1;
}

void addRoad(int vType, int u, int v, int distance, int cost) {
    graphs[vType][u].push_back({v, distance, cost});
    graphs[vType][v].push_back({u, distance, cost});
}

bool roadExists(int vType, int u, int v) {
    for (const Edge& e : graphs[vType][u]) {
        if (e.destination == v) return true;
    }
    return false;
}

// --- File Handling: Save & Load ---
void saveToFile() {
    ofstream out(DATA_FILE);
    if (!out.is_open()) {
        cout << "[Warning] Could not save data to '" << DATA_FILE << "'!\n";
        return;
    }

    int V = static_cast<int>(cities.size());
    out << FILE_HEADER << "\n";
    out << V << "\n";
    for (int i = 0; i < V; i++) {
        out << cities[i] << "\n";
    }

    for (int vType = 0; vType < NUM_VEHICLES; vType++) {
        vector<pair<int, Edge>> uniqueEdges;
        for (int u = 0; u < V; u++) {
            for (const Edge& e : graphs[vType][u]) {
                if (u < e.destination) {
                    uniqueEdges.push_back({u, e});
                }
            }
        }
        out << uniqueEdges.size() << "\n";
        for (const auto& item : uniqueEdges) {
            out << item.first << " " << item.second.destination << " "
                << item.second.distance << " " << item.second.cost << "\n";
        }
    }
    out.close();
}

bool loadFromFile() {
    ifstream in(DATA_FILE);
    if (!in.is_open()) return false;

    string header;
    if (!getline(in, header)) return false;
    if (trim(header) != FILE_HEADER) return false;

    int V = 0;
    if (!(in >> V) || V < 0) return false;

    string dummy;
    getline(in, dummy);

    vector<string> loadedCities;
    for (int i = 0; i < V; i++) {
        string city;
        if (!getline(in, city)) return false;
        city = trim(city);
        if (city.empty()) return false;
        loadedCities.push_back(city);
    }

    vector<vector<Edge>> loadedGraphs[NUM_VEHICLES];
    for (int vType = 0; vType < NUM_VEHICLES; vType++) {
        loadedGraphs[vType].assign(V, vector<Edge>());
        int E = 0;
        if (!(in >> E) || E < 0) return false;

        for (int i = 0; i < E; i++) {
            int u, v, d, c;
            if (!(in >> u >> v >> d >> c)) return false;
            if (u < 0 || u >= V || v < 0 || v >= V || u == v || d <= 0 || c <= 0) return false;
            loadedGraphs[vType][u].push_back({v, d, c});
            loadedGraphs[vType][v].push_back({u, d, c});
        }
    }

    cities = loadedCities;
    for (int vType = 0; vType < NUM_VEHICLES; vType++) {
        graphs[vType] = loadedGraphs[vType];
    }
    return true;
}

void addBusAndCarRoad(int u, int v, int busDist, int busCost) {
    addRoad(0, u, v, busDist, busCost);
    int carDist = max(10, busDist - 3);
    int carCost = busCost * 3;
    addRoad(1, u, v, carDist, carCost);
}

// Create 64-district Bangladesh graph for Bus (0), Car (1), and Train (2)
void createGraph() {
    cities = {
        "Dhaka", "Gazipur", "Narayanganj", "Narsingdi", "Munshiganj", "Manikganj",
        "Tangail", "Kishoreganj", "Faridpur", "Gopalganj", "Madaripur", "Shariatpur", "Rajbari",
        "Chattogram", "Cox's Bazar", "Cumilla", "Brahmanbaria", "Chandpur", "Feni",
        "Lakshmipur", "Noakhali", "Khagrachhari", "Rangamati", "Bandarban",
        "Rajshahi", "Natore", "Naogaon", "Chapainawabganj", "Pabna", "Sirajganj", "Bogura", "Joypurhat",
        "Khulna", "Bagerhat", "Satkhira", "Jashore", "Jhenaidah", "Magura", "Narail", "Kushtia", "Chuadanga", "Meherpur",
        "Barishal", "Bhola", "Jhalokathi", "Patuakhali", "Pirojpur", "Barguna",
        "Sylhet", "Moulvibazar", "Habiganj", "Sunamganj",
        "Rangpur", "Dinajpur", "Gaibandha", "Kurigram", "Lalmonirhat", "Nilphamari", "Panchagarh", "Thakurgaon",
        "Mymensingh", "Jamalpur", "Netrokona", "Sherpur"
    };

    for (int vType = 0; vType < NUM_VEHICLES; vType++) {
        graphs[vType].assign(cities.size(), vector<Edge>());
    }

    // BUS & CAR ROUTES (All 64 Districts) ---
    addBusAndCarRoad(0, 1, 35, 80);
    addBusAndCarRoad(0, 2, 22, 60);
    addBusAndCarRoad(0, 4, 30, 80);
    addBusAndCarRoad(0, 5, 65, 150);
    addBusAndCarRoad(1, 6, 65, 160);
    addBusAndCarRoad(1, 3, 45, 110);
    addBusAndCarRoad(2, 3, 40, 100);
    addBusAndCarRoad(3, 7, 65, 160);
    addBusAndCarRoad(1, 7, 90, 220);
    addBusAndCarRoad(4, 10, 55, 150);
    addBusAndCarRoad(4, 11, 65, 180);
    addBusAndCarRoad(10, 11, 30, 80);
    addBusAndCarRoad(10, 8, 65, 160);
    addBusAndCarRoad(10, 9, 55, 140);
    addBusAndCarRoad(5, 12, 55, 160);
    addBusAndCarRoad(8, 12, 35, 90);
    addBusAndCarRoad(8, 9, 75, 180);

    addBusAndCarRoad(1, 60, 85, 220);
    addBusAndCarRoad(6, 61, 80, 200);
    addBusAndCarRoad(60, 61, 55, 140);
    addBusAndCarRoad(60, 62, 42, 110);
    addBusAndCarRoad(60, 63, 68, 170);
    addBusAndCarRoad(61, 63, 35, 90);
    addBusAndCarRoad(7, 62, 65, 170);

    addBusAndCarRoad(7, 50, 75, 200);
    addBusAndCarRoad(16, 50, 65, 170);
    addBusAndCarRoad(50, 49, 55, 140);
    addBusAndCarRoad(49, 48, 62, 160);
    addBusAndCarRoad(48, 51, 68, 180);
    addBusAndCarRoad(62, 51, 95, 250);

    addBusAndCarRoad(2, 15, 78, 220);
    addBusAndCarRoad(3, 16, 65, 170);
    addBusAndCarRoad(15, 16, 65, 160);
    addBusAndCarRoad(15, 17, 62, 160);
    addBusAndCarRoad(15, 18, 55, 150);
    addBusAndCarRoad(15, 20, 75, 190);
    addBusAndCarRoad(17, 19, 45, 120);
    addBusAndCarRoad(19, 20, 35, 90);
    addBusAndCarRoad(18, 20, 42, 110);
    addBusAndCarRoad(18, 13, 95, 260);
    addBusAndCarRoad(18, 21, 75, 220);
    addBusAndCarRoad(13, 21, 110, 300);
    addBusAndCarRoad(13, 22, 75, 220);
    addBusAndCarRoad(21, 22, 70, 210);
    addBusAndCarRoad(13, 23, 75, 220);
    addBusAndCarRoad(22, 23, 85, 260);
    addBusAndCarRoad(13, 14, 150, 400);
    addBusAndCarRoad(23, 14, 115, 340);

    addBusAndCarRoad(6, 29, 55, 150);
    addBusAndCarRoad(29, 28, 65, 170);
    addBusAndCarRoad(29, 25, 85, 220);
    addBusAndCarRoad(29, 30, 75, 190);
    addBusAndCarRoad(28, 25, 62, 160);
    addBusAndCarRoad(25, 24, 47, 120);
    addBusAndCarRoad(24, 27, 52, 130);
    addBusAndCarRoad(24, 26, 75, 190);
    addBusAndCarRoad(25, 30, 68, 170);
    addBusAndCarRoad(26, 30, 55, 140);
    addBusAndCarRoad(26, 31, 45, 120);
    addBusAndCarRoad(30, 31, 52, 130);

    addBusAndCarRoad(30, 54, 65, 170);
    addBusAndCarRoad(30, 52, 108, 280);
    addBusAndCarRoad(54, 52, 68, 170);
    addBusAndCarRoad(54, 55, 70, 180);
    addBusAndCarRoad(52, 55, 52, 130);
    addBusAndCarRoad(52, 56, 48, 120);
    addBusAndCarRoad(55, 56, 35, 90);
    addBusAndCarRoad(52, 57, 62, 160);
    addBusAndCarRoad(52, 53, 68, 180);
    addBusAndCarRoad(31, 53, 85, 220);
    addBusAndCarRoad(53, 59, 60, 150);
    addBusAndCarRoad(57, 58, 72, 190);
    addBusAndCarRoad(59, 58, 42, 110);

    addBusAndCarRoad(12, 39, 65, 170);
    addBusAndCarRoad(28, 39, 45, 120);
    addBusAndCarRoad(39, 41, 60, 150);
    addBusAndCarRoad(39, 40, 52, 130);
    addBusAndCarRoad(41, 40, 32, 85);
    addBusAndCarRoad(39, 36, 48, 125);
    addBusAndCarRoad(40, 36, 42, 110);
    addBusAndCarRoad(8, 37, 55, 145);
    addBusAndCarRoad(36, 37, 28, 75);
    addBusAndCarRoad(36, 35, 46, 120);
    addBusAndCarRoad(37, 38, 45, 120);
    addBusAndCarRoad(9, 38, 48, 130);
    addBusAndCarRoad(35, 38, 35, 90);
    addBusAndCarRoad(35, 32, 62, 160);
    addBusAndCarRoad(35, 34, 65, 170);
    addBusAndCarRoad(32, 34, 60, 155);
    addBusAndCarRoad(32, 33, 38, 100);
    addBusAndCarRoad(9, 33, 55, 150);

    addBusAndCarRoad(10, 42, 55, 150);
    addBusAndCarRoad(42, 43, 45, 140);
    addBusAndCarRoad(19, 43, 40, 150);
    addBusAndCarRoad(42, 44, 22, 60);
    addBusAndCarRoad(42, 45, 42, 110);
    addBusAndCarRoad(44, 46, 32, 85);
    addBusAndCarRoad(33, 46, 48, 130);
    addBusAndCarRoad(44, 47, 58, 155);
    addBusAndCarRoad(45, 47, 45, 120);

    addRoad(1, 0, 15, 92, 650);
    addRoad(1, 0, 8, 90, 620);

    //TRAIN ROUTES (Railway Network) ---
    addRoad(2, 0, 1, 34, 45);
    addRoad(2, 0, 2, 18, 25);
    addRoad(2, 0, 4, 32, 50);
    addRoad(2, 4, 8, 65, 110);
    addRoad(2, 8, 9, 70, 120);
    addRoad(2, 8, 12, 34, 55);
    addRoad(2, 12, 39, 68, 110);
    addRoad(2, 8, 38, 62, 100);
    addRoad(2, 38, 35, 36, 60);
    addRoad(2, 38, 32, 58, 95);
    addRoad(2, 1, 3, 46, 70);
    addRoad(2, 3, 7, 62, 95);
    addRoad(2, 7, 60, 64, 95);
    addRoad(2, 1, 60, 88, 130);
    addRoad(2, 60, 62, 40, 65);
    addRoad(2, 60, 61, 56, 85);
    addRoad(2, 3, 16, 54, 85);
    addRoad(2, 16, 50, 68, 110);
    addRoad(2, 50, 49, 52, 85);
    addRoad(2, 49, 48, 60, 95);
    addRoad(2, 16, 15, 62, 95);
    addRoad(2, 15, 17, 65, 100);
    addRoad(2, 15, 18, 54, 85);
    addRoad(2, 18, 20, 44, 70);
    addRoad(2, 18, 13, 92, 145);
    addRoad(2, 13, 14, 150, 260);
    addRoad(2, 1, 6, 68, 105);
    addRoad(2, 6, 29, 52, 85);
    addRoad(2, 29, 28, 64, 100);
    addRoad(2, 29, 25, 84, 130);
    addRoad(2, 28, 25, 60, 95);
    addRoad(2, 28, 39, 44, 70);
    addRoad(2, 25, 24, 48, 75);
    addRoad(2, 24, 27, 50, 80);
    addRoad(2, 25, 26, 68, 105);
    addRoad(2, 26, 30, 52, 85);
    addRoad(2, 26, 31, 44, 70);
    addRoad(2, 30, 54, 64, 100);
    addRoad(2, 54, 52, 66, 105);
    addRoad(2, 52, 55, 50, 80);
    addRoad(2, 52, 56, 46, 75);
    addRoad(2, 31, 53, 82, 130);
    addRoad(2, 53, 52, 68, 110);
    addRoad(2, 53, 57, 56, 90);
    addRoad(2, 53, 59, 58, 90);
    addRoad(2, 59, 58, 44, 70);
    addRoad(2, 39, 40, 50, 80);
    addRoad(2, 40, 36, 40, 65);
    addRoad(2, 36, 35, 45, 75);
    addRoad(2, 35, 32, 60, 95);
    addRoad(2, 32, 33, 36, 60);
}

void displayCities() {
    cout << "\nAvailable Destinations (" << cities.size() << " Districts):\n";
    if (cities.empty()) {
        cout << "  (No destinations available)\n";
        return;
    }
    for (size_t i = 0; i < cities.size(); i++) {
        cout << right << setw(3) << i << ". " << left << setw(18) << cities[i];
        if ((i + 1) % 3 == 0 || i + 1 == cities.size()) cout << "\n";
    }
}

void displayGraph() {
    int vType = selectVehicle();
    if (vType == -1) return;

    cout << "\n======================================================\n";
    cout << "   " << VEHICLE_NAMES[vType] << " ROUTES (" << cities.size() << " Districts)\n";
    cout << "======================================================\n";
    if (cities.empty()) {
        cout << "No destinations in the map.\n";
        return;
    }
    for (size_t i = 0; i < cities.size(); i++) {
        cout << "\n[" << i << "] " << cities[i] << ":\n";
        if (graphs[vType][i].empty()) {
            cout << "  (No " << VEHICLE_NAMES[vType] << " route available)\n";
        } else {
            for (const Edge& road : graphs[vType][i]) {
                cout << "  -> " << cities[road.destination]
                     << " | Distance: " << road.distance << " km"
                     << " | Cost: " << road.cost << " BDT\n";
            }
        }
    }
}

int getShortestWeight(int vType, int source, int destination, bool useCost) {
    int V = static_cast<int>(cities.size());
    vector<int> dist(V, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d != dist[u]) continue;
        if (u == destination) return d;

        for (const Edge& road : graphs[vType][u]) {
            int w = useCost ? road.cost : road.distance;
            if (dist[u] + w < dist[road.destination]) {
                dist[road.destination] = dist[u] + w;
                pq.push({dist[road.destination], road.destination});
            }
        }
    }
    return -1;
}

int showScheduleAndSelect(bool isTrain, int source, int destination, int& outTravelMins, int& outTicketPrice) {
    int vType = isTrain ? 2 : 0;
    const ScheduleInfo* list = isTrain ? trainList : busList;
    int listCount = isTrain ? NUM_TRAINS : NUM_BUSES;
    string labelUpper = isTrain ? "TRAINS" : "BUSES";
    string labelSingle = isTrain ? "Train" : "Bus";

    int minDist = getShortestWeight(vType, source, destination, false);
    int minBaseCost = getShortestWeight(vType, source, destination, true);

    if (minDist == -1 || minBaseCost == -1) {
        cout << "\n[Info] No " << (isTrain ? "railway" : "bus road") << " connection exists between "
             << cities[source] << " and " << cities[destination] << ".\n";
        return -1;
    }

    int avgSpeed = isTrain ? 55 : 50;
    int extraStop = (minDist > 150) ? (isTrain ? 15 : 20) : 0;
    int travelMins = (minDist * 60) / avgSpeed + extraStop;
    travelMins = max(30, ((travelMins + 4) / 5) * 5);
    outTravelMins = travelMins;

    vector<int> matchingIndices;
    for (int i = 0; i < listCount; i++) {
        if (doesScheduleServeRoute(list[i], i, isTrain, source, destination) && list[i].availableSeats > 0) {
            matchingIndices.push_back(i);
        }
    }

    cout << "\n====================================================================================================\n";
    cout << "   AVAILABLE " << labelUpper << " & TIME SCHEDULE (" << cities[source] << " -> " << cities[destination] << ")\n";
    cout << "   Est. Travel Duration: " << (travelMins / 60) << "h " << (travelMins % 60) << "m (" << minDist << " km)\n";
    cout << "====================================================================================================\n";

    if (matchingIndices.empty()) {
        cout << "No direct " << labelSingle << " operates on this corridor (transfer required).\n";
        cout << "====================================================================================================\n";
        return -1;
    }

    cout << left << setw(4) << "No."
         << setw(25) << (labelSingle + " Name")
         << setw(16) << "Class / Type"
         << setw(11) << "Departs"
         << setw(16) << "Arrives"
         << setw(13) << "Ticket"
         << "Availability\n";
    cout << "----------------------------------------------------------------------------------------------------\n";

    for (size_t k = 0; k < matchingIndices.size(); k++) {
        int idx = matchingIndices[k];
        string depStr = formatTime12h(list[idx].depMinutes);
        string arrStr = formatTime12h(list[idx].depMinutes + travelMins);
        int ticket = calculateTicketPrice(list[idx], minBaseCost);
        string ticketStr = to_string(ticket) + " BDT";
        string availStr = "Available (" + to_string(list[idx].availableSeats) + " seats)";

        cout << left << setw(4) << (k + 1)
             << setw(25) << list[idx].name
             << setw(16) << list[idx].type
             << setw(11) << depStr
             << setw(16) << arrStr
             << setw(13) << ticketStr
             << availStr << "\n";
    }
    cout << "====================================================================================================\n";
    cout << "Total Available " << labelUpper << " on this route: " << matchingIndices.size() << "\n";

    while (true) {
        int choice;
        string prompt = "\nSelect " + labelSingle + " No. (1-" + to_string(matchingIndices.size()) + ") or enter 0 to skip: ";
        if (!readInt(prompt, choice)) {
            cout << "[Error] Invalid input! Enter a valid number.\n";
            continue;
        }
        if (choice == 0) return -1;
        if (choice < 1 || choice > static_cast<int>(matchingIndices.size())) {
            cout << "[Error] Please enter between 1 and " << matchingIndices.size() << " (or 0 to skip).\n";
            continue;
        }

        int selectedIdx = matchingIndices[choice - 1];
        outTicketPrice = calculateTicketPrice(list[selectedIdx], minBaseCost);
        cout << "\n[Selected " << labelSingle << "] " << list[selectedIdx].name
             << " | Departs: " << formatTime12h(list[selectedIdx].depMinutes)
             << " | Arrives: " << formatTime12h(list[selectedIdx].depMinutes + travelMins)
             << " | Ticket: " << outTicketPrice << " BDT\n";
        return selectedIdx;
    }
}

// --- Core Algorithms (DFS + Dijkstra) ---
void DFS(int vType, int current, int destination,
         vector<bool>& visited, vector<int>& path,
         int totalDistance, int totalCost) {
    if (routeCount >= MAX_DFS_ROUTES || dfsOps >= MAX_DFS_OPS) return;
    dfsOps++;

    visited[current] = true;
    path.push_back(current);

    if (current == destination) {
        routeCount++;
        cout << "\nRoute " << routeCount << ": ";
        for (size_t i = 0; i < path.size(); i++) {
            cout << cities[path[i]];
            if (i + 1 < path.size()) cout << " -> ";
        }
        cout << "\nTotal Distance: " << totalDistance << " km";
        cout << "\nTotal Cost: " << totalCost << " BDT\n";
    } else {
        for (const Edge& road : graphs[vType][current]) {
            if (routeCount >= MAX_DFS_ROUTES || dfsOps >= MAX_DFS_OPS) break;
            if (!visited[road.destination]) {
                DFS(vType, road.destination, destination, visited, path,
                    totalDistance + road.distance, totalCost + road.cost);
            }
        }
    }

    path.pop_back();
    visited[current] = false;
}

void dijkstra(int vType, int source, int destination, bool useCost) {
    int V = static_cast<int>(cities.size());
    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int currentDistance = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (currentDistance != dist[u]) continue;
        if (u == destination) break;

        for (const Edge& road : graphs[vType][u]) {
            int v = road.destination;
            int weight = useCost ? road.cost : road.distance;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INT_MAX) {
        cout << "\n[Result] No " << VEHICLE_NAMES[vType] << " route found! Target is unreachable.\n";
        return;
    }

    vector<int> path;
    for (int v = destination; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    int totalDistance = 0;
    int totalCost = 0;
    for (size_t i = 0; i + 1 < path.size(); i++) {
        int u = path[i];
        int v = path[i + 1];
        for (const Edge& road : graphs[vType][u]) {
            if (road.destination == v) {
                totalDistance += road.distance;
                totalCost += road.cost;
                break;
            }
        }
    }

    cout << "\n====================================\n";
    if (useCost)
        cout << "CHEAPEST " << VEHICLE_NAMES[vType] << " ROUTE (DIJKSTRA - LOWEST COST)\n";
    else
        cout << "SHORTEST " << VEHICLE_NAMES[vType] << " ROUTE (DIJKSTRA - MIN DISTANCE)\n";
    cout << "====================================\n";

    cout << "Path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << cities[path[i]];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal Distance: " << totalDistance << " km";
    cout << "\nTotal Cost: " << totalCost << " BDT\n";
}

// Serial: 1) Destination (ID or Name) -> 2) Vehicle -> 3) Schedule -> 4) DFS & Dijkstra
void findRoutesFeature() {
    int V = static_cast<int>(cities.size());
    if (V < 2) {
        cout << "\n[Error] Need at least 2 destinations to plan a route!\n";
        return;
    }

    displayCities();

    int source = resolveCityInput("\nEnter Source City (ID or Name): ");
    if (source == -1) return;

    int destination = resolveCityInput("Enter Destination City (ID or Name): ");
    if (destination == -1) return;

    if (source == destination) {
        cout << "\n[Info] Source and Destination are same (" << cities[source]
             << ")! Distance: 0 km, Cost: 0 BDT.\n";
        return;
    }

    int vType = selectVehicle();
    if (vType == -1) return;

    int chosenIdx = -1;
    int travelMins = 0;
    int ticketPrice = 0;
    if (vType == 0) {
        chosenIdx = showScheduleAndSelect(false, source, destination, travelMins, ticketPrice);
    } else if (vType == 2) {
        chosenIdx = showScheduleAndSelect(true, source, destination, travelMins, ticketPrice);
    }

    vector<bool> visited(V, false);
    vector<int> path;
    routeCount = 0;
    dfsOps = 0;

    cout << "\n--- Possible " << VEHICLE_NAMES[vType] << " Routes (DFS) ---\n";
    DFS(vType, source, destination, visited, path, 0, 0);

    if (routeCount == 0) {
        cout << "\nNo " << VEHICLE_NAMES[vType] << " route found between "
             << cities[source] << " and " << cities[destination] << "!\n";
    } else if (routeCount >= MAX_DFS_ROUTES || dfsOps >= MAX_DFS_OPS) {
        cout << "\n[Note] Displayed first " << routeCount << " route(s) to keep output fast.\n";
    }
    cout << "Total Routes Shown: " << routeCount << "\n";

    dijkstra(vType, source, destination, false);
    dijkstra(vType, source, destination, true);

    if ((vType == 0 || vType == 2) && chosenIdx != -1) {
        bool isTrain = (vType == 2);
        const ScheduleInfo& chosen = isTrain ? trainList[chosenIdx] : busList[chosenIdx];
        string labelUpper = isTrain ? "TRAIN" : "BUS";
        string labelSingle = isTrain ? "Train" : "Bus";

        cout << "\n====================================\n";
        cout << "YOUR SELECTED " << labelUpper << " TICKET & SCHEDULE\n";
        cout << "====================================\n";
        cout << labelSingle << " Name   : " << chosen.name << " (" << chosen.type << ")\n";
        cout << "Route        : " << cities[source] << " -> " << cities[destination] << "\n";
        cout << "Departs      : " << formatTime12h(chosen.depMinutes) << "\n";
        cout << "Arrives      : " << formatTime12h(chosen.depMinutes + travelMins) << "\n";
        cout << "Ticket Price : " << ticketPrice << " BDT\n";
        cout << "Seats Left   : " << chosen.availableSeats << "\n";
        cout << "====================================\n";
    }
}

// Feature #5: Budget Travel Finder (Single-Source Dijkstra by Cost)
struct BudgetOption {
    int cityId;
    int cost;
    int distance;
    vector<int> path;
};

void budgetTravelFinder() {
    int V = static_cast<int>(cities.size());
    if (V < 2) {
        cout << "\n[Error] Need at least 2 destinations!\n";
        return;
    }

    displayCities();
    int source = resolveCityInput("\nEnter Starting City (ID or Name): ");
    if (source == -1) return;

    int vType = selectVehicle();
    if (vType == -1) return;

    int budget = 0;
    if (!readInt("Enter Your Maximum Budget (in BDT, > 0): ", budget) || budget <= 0) {
        cout << "[Error] Budget must be a positive number!\n";
        return;
    }

    // Run Single-Source Dijkstra (Cost-optimized) to ALL cities
    vector<int> minCost(V, INT_MAX);
    vector<int> parent(V, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    minCost[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int c = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (c != minCost[u]) continue;

        for (const Edge& road : graphs[vType][u]) {
            int v = road.destination;
            if (minCost[u] + road.cost < minCost[v]) {
                minCost[v] = minCost[u] + road.cost;
                parent[v] = u;
                pq.push({minCost[v], v});
            }
        }
    }

    vector<BudgetOption> affordable;
    int minNeeded = INT_MAX;

    for (int i = 0; i < V; i++) {
        if (i == source || minCost[i] == INT_MAX) continue;

        if (minCost[i] <= budget) {
            vector<int> path;
            for (int curr = i; curr != -1; curr = parent[curr]) {
                path.push_back(curr);
            }
            reverse(path.begin(), path.end());

            int totalDist = 0;
            for (size_t k = 0; k + 1 < path.size(); k++) {
                int u = path[k], v = path[k + 1];
                for (const Edge& e : graphs[vType][u]) {
                    if (e.destination == v) {
                        totalDist += e.distance;
                        break;
                    }
                }
            }
            affordable.push_back({i, minCost[i], totalDist, path});
        } else {
            minNeeded = min(minNeeded, minCost[i]);
        }
    }

    sort(affordable.begin(), affordable.end(), [](const BudgetOption& a, const BudgetOption& b) {
        if (a.cost != b.cost) return a.cost < b.cost;
        return a.distance < b.distance;
    });

    cout << "\n====================================================================================================\n";
    cout << "   BUDGET TRAVEL FINDER | Start: " << cities[source]
         << " | Vehicle: " << VEHICLE_NAMES[vType]
         << " | Budget: " << budget << " BDT\n";
    cout << "====================================================================================================\n";

    if (affordable.empty()) {
        if (minNeeded == INT_MAX) {
            cout << "[Info] No " << VEHICLE_NAMES[vType] << " routes available from " << cities[source] << ".\n";
        } else {
            cout << "[Info] No destinations are reachable within " << budget << " BDT.\n"
                 << "       Minimum budget required from " << cities[source] << " by "
                 << VEHICLE_NAMES[vType] << " is " << minNeeded << " BDT.\n";
        }
        cout << "====================================================================================================\n";
        return;
    }

    cout << left << setw(4) << "No."
         << setw(18) << "Destination"
         << setw(11) << "Cost"
         << setw(10) << "Distance"
         << setw(11) << "Balance"
         << "Best Route\n";
    cout << "----------------------------------------------------------------------------------------------------\n";

    for (size_t i = 0; i < affordable.size(); i++) {
        const BudgetOption& opt = affordable[i];
        string costStr = to_string(opt.cost) + " BDT";
        string distStr = to_string(opt.distance) + " km";
        string balStr = to_string(budget - opt.cost) + " BDT";

        cout << left << setw(4) << (i + 1)
             << setw(18) << cities[opt.cityId]
             << setw(11) << costStr
             << setw(10) << distStr
             << setw(11) << balStr;

        for (size_t p = 0; p < opt.path.size(); p++) {
            cout << cities[opt.path[p]];
            if (p + 1 < opt.path.size()) cout << " -> ";
        }
        cout << "\n";
    }
    cout << "====================================================================================================\n";
    cout << "Total Reachable Destinations within " << budget << " BDT: " << affordable.size() << "\n";
}

// --- Admin Features: Add, Delete, Update ---
void addDestination() {
    string name = readLineTrimmed("\nEnter new destination (city) name: ");
    if (name.empty()) {
        cout << "[Error] Destination name cannot be empty!\n";
        return;
    }
    int numCheck = 0;
    if (parseStrictInt(name, numCheck)) {
        cout << "[Error] Destination name cannot be just a number!\n";
        return;
    }
    for (const string& c : cities) {
        if (toLowerStr(c) == toLowerStr(name)) {
            cout << "[Error] Duplicate! '" << c << "' already exists.\n";
            return;
        }
    }

    cities.push_back(name);
    for (int vType = 0; vType < NUM_VEHICLES; vType++) {
        graphs[vType].push_back(vector<Edge>());
    }
    int newId = static_cast<int>(cities.size()) - 1;
    saveToFile();
    cout << "[Success] Added destination '" << name << "' with ID " << newId << " (Saved).\n";

    if (cities.size() > 1) {
        string ans = readLineTrimmed("Do you want to connect a route to it now? (y/n): ");
        if (!ans.empty() && tolower(static_cast<unsigned char>(ans[0])) == 'y') {
            displayCities();
            int targetId = resolveCityInput("Enter City (ID or Name) to connect with: ");
            if (targetId == -1 || targetId == newId) {
                if (targetId == newId) cout << "[Error] Cannot connect a city to itself!\n";
                return;
            }
            int vType = selectVehicle();
            if (vType == -1) return;

            int dist, cost;
            if (!readInt("Enter Distance (km > 0): ", dist) || dist <= 0) {
                cout << "[Error] Invalid distance! Route not added.\n";
                return;
            }
            if (!readInt("Enter Cost (BDT > 0): ", cost) || cost <= 0) {
                cout << "[Error] Invalid cost! Route not added.\n";
                return;
            }
            addRoad(vType, newId, targetId, dist, cost);
            saveToFile();
            cout << "[Success] " << VEHICLE_NAMES[vType] << " route added between "
                 << cities[newId] << " and " << cities[targetId] << " (Saved).\n";
        }
    }
}

void deleteDestination() {
    int V = static_cast<int>(cities.size());
    if (V == 0) {
        cout << "\n[Error] No destinations to delete!\n";
        return;
    }

    displayCities();
    int delId = resolveCityInput("\nEnter Destination (ID or Name) to delete: ");
    if (delId == -1) return;

    string removedName = cities[delId];

    for (int vType = 0; vType < NUM_VEHICLES; vType++) {
        for (int i = 0; i < V; i++) {
            if (i == delId) continue;
            vector<Edge> updatedEdges;
            for (const Edge& e : graphs[vType][i]) {
                if (e.destination == delId) continue;
                Edge adjusted = e;
                if (adjusted.destination > delId) adjusted.destination--;
                updatedEdges.push_back(adjusted);
            }
            graphs[vType][i] = updatedEdges;
        }
        graphs[vType].erase(graphs[vType].begin() + delId);
    }

    cities.erase(cities.begin() + delId);
    saveToFile();

    cout << "[Success] Deleted '" << removedName << "' and all its routes across Bus/Car/Train (Saved).\n";
}

void addNewRoadOption() {
    int V = static_cast<int>(cities.size());
    if (V < 2) {
        cout << "\n[Error] Need at least 2 destinations!\n";
        return;
    }

    displayCities();
    int u = resolveCityInput("\nEnter First City (ID or Name): ");
    if (u == -1) return;

    int v = resolveCityInput("Enter Second City (ID or Name): ");
    if (v == -1) return;

    if (u == v) {
        cout << "[Error] Source and destination cannot be same!\n";
        return;
    }

    int vType = selectVehicle();
    if (vType == -1) return;

    if (roadExists(vType, u, v)) {
        cout << "[Error] " << VEHICLE_NAMES[vType] << " route already exists between "
             << cities[u] << " and " << cities[v] << "! Use Update option to modify it.\n";
        return;
    }
    int dist, cost;
    if (!readInt("Enter Distance (km > 0): ", dist) || dist <= 0) {
        cout << "[Error] Distance must be a positive number!\n";
        return;
    }
    if (!readInt("Enter Cost (BDT > 0): ", cost) || cost <= 0) {
        cout << "[Error] Cost must be a positive number!\n";
        return;
    }

    addRoad(vType, u, v, dist, cost);
    saveToFile();
    cout << "[Success] " << VEHICLE_NAMES[vType] << " route added: "
         << cities[u] << " <-> " << cities[v]
         << " (" << dist << " km, " << cost << " BDT) (Saved).\n";
}

void updateMenu() {
    while (true) {
        cout << "\n--- UPDATE MENU ---\n";
        cout << "1. Update Destination Name\n";
        cout << "2. Update Route Distance & Cost (Bus / Car / Train)\n";
        cout << "0. Back to Admin Menu\n";

        int ch;
        if (!readInt("Enter choice: ", ch)) {
            cout << "[Error] Invalid input!\n";
            continue;
        }

        if (ch == 0) break;
        else if (ch == 1) {
            int V = static_cast<int>(cities.size());
            if (V == 0) {
                cout << "[Error] No destinations available!\n";
                continue;
            }
            displayCities();
            int id = resolveCityInput("Enter City (ID or Name) to rename: ");
            if (id == -1) continue;

            string newName = readLineTrimmed("Enter new name: ");
            if (newName.empty()) {
                cout << "[Error] Name cannot be empty!\n";
                continue;
            }
            int numCheck = 0;
            if (parseStrictInt(newName, numCheck)) {
                cout << "[Error] Name cannot be just a number!\n";
                continue;
            }
            bool dup = false;
            for (int i = 0; i < V; i++) {
                if (i != id && toLowerStr(cities[i]) == toLowerStr(newName)) {
                    dup = true;
                    break;
                }
            }
            if (dup) {
                cout << "[Error] Another destination already has this name!\n";
                continue;
            }
            cout << "[Success] Renamed '" << cities[id] << "' to '" << newName << "' (Saved).\n";
            cities[id] = newName;
            saveToFile();
        } else if (ch == 2) {
            int V = static_cast<int>(cities.size());
            if (V < 2) {
                cout << "[Error] Not enough destinations!\n";
                continue;
            }
            displayCities();
            int u = resolveCityInput("Enter First City (ID or Name): ");
            if (u == -1) continue;

            int v = resolveCityInput("Enter Second City (ID or Name): ");
            if (v == -1) continue;

            int vType = selectVehicle();
            if (vType == -1) continue;

            if (u == v || !roadExists(vType, u, v)) {
                cout << "[Error] No direct " << VEHICLE_NAMES[vType]
                     << " route exists between these two cities!\n";
                continue;
            }
            int newDist, newCost;
            if (!readInt("Enter New Distance (km > 0): ", newDist) || newDist <= 0) {
                cout << "[Error] Invalid distance!\n";
                continue;
            }
            if (!readInt("Enter New Cost (BDT > 0): ", newCost) || newCost <= 0) {
                cout << "[Error] Invalid cost!\n";
                continue;
            }
            for (Edge& e : graphs[vType][u]) {
                if (e.destination == v) {
                    e.distance = newDist;
                    e.cost = newCost;
                }
            }
            for (Edge& e : graphs[vType][v]) {
                if (e.destination == u) {
                    e.distance = newDist;
                    e.cost = newCost;
                }
            }
            saveToFile();
            cout << "[Success] Updated " << VEHICLE_NAMES[vType] << " route "
                 << cities[u] << " <-> " << cities[v]
                 << " to " << newDist << " km, " << newCost << " BDT (Saved).\n";
        } else {
            cout << "[Error] Invalid choice!\n";
        }
    }
}

void resetDefaultData() {
    string ans = readLineTrimmed("\nReset all 64 districts & Bus/Car/Train routes to default? (y/n): ");
    if (!ans.empty() && tolower(static_cast<unsigned char>(ans[0])) == 'y') {
        createGraph();
        saveToFile();
        cout << "[Success] Map reset to default 64 districts (Bus, Car & Train) and saved!\n";
    } else {
        cout << "[Info] Reset cancelled.\n";
    }
}

// --- Admin & User Panels ---
void adminPanel() {
    while (true) {
        cout << "\n====================================\n";
        cout << "            ADMIN PANEL\n";
        cout << "====================================\n";
        cout << "1. View Destinations & Routes (Bus/Car/Train)\n";
        cout << "2. Add Destination\n";
        cout << "3. Delete Destination\n";
        cout << "4. Add New Route (Bus/Car/Train)\n";
        cout << "5. Update (Destination / Route)\n";
        cout << "6. Test Route Finder (Destination -> Vehicle)\n";
        cout << "7. Test Budget Travel Finder\n";
        cout << "8. Reset to Default 64 Districts\n";
        cout << "9. Logout\n";
        cout << "0. Exit Program\n";
        cout << "====================================\n";

        int choice;
        if (!readInt("Enter choice: ", choice)) {
            cout << "[Error] Invalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: displayGraph(); break;
            case 2: addDestination(); break;
            case 3: deleteDestination(); break;
            case 4: addNewRoadOption(); break;
            case 5: updateMenu(); break;
            case 6: findRoutesFeature(); break;
            case 7: budgetTravelFinder(); break;
            case 8: resetDefaultData(); break;
            case 9:
                cout << "Logged out from Admin Panel.\n";
                return;
            case 0:
                cout << "Exiting program. Goodbye!\n";
                exit(0);
            default:
                cout << "[Error] Invalid choice! Please choose 0-9.\n";
        }
    }
}

void userPanel() {
    while (true) {
        cout << "\n====================================\n";
        cout << "             USER PANEL\n";
        cout << "====================================\n";
        cout << "1. Find Routes (Destination -> Select Vehicle)\n";
        cout << "2. Budget Travel Finder (Search by Budget)\n";
        cout << "3. View All Destinations & Routes\n";
        cout << "4. Logout\n";
        cout << "0. Exit Program\n";
        cout << "====================================\n";

        int choice;
        if (!readInt("Enter choice: ", choice)) {
            cout << "[Error] Invalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: findRoutesFeature(); break;
            case 2: budgetTravelFinder(); break;
            case 3: displayGraph(); break;
            case 4:
                cout << "Logged out from User Panel.\n";
                return;
            case 0:
                cout << "Exiting program. Goodbye!\n";
                exit(0);
            default:
                cout << "[Error] Invalid choice! Please choose 0-4.\n";
        }
    }
}

bool login(const string& role, const string& validUser, const string& validPass) {
    cout << "\n--- " << role << " Login ---\n";
    for (int attempt = 1; attempt <= 3; attempt++) {
        string uname = readLineTrimmed("Username: ");
        string pass = readLineTrimmed("Password: ");

        if (uname == validUser && pass == validPass) {
            cout << "[Success] Welcome, " << role << "!\n";
            return true;
        }
        cout << "[Error] Wrong username or password! Attempts left: " << (3 - attempt) << "\n";
    }
    cout << "[Warning] Too many failed attempts. Returning to main menu.\n";
    return false;
}

int main() {
    if (!loadFromFile()) {
        createGraph();
        saveToFile();
    }

    while (true) {
        cout << "\n====================================\n";
        cout << "     BANGLADESH ROUTE PLANNER\n";
        cout << "====================================\n";
        cout << "1. Admin Login\n";
        cout << "2. User Login\n";
        cout << "0. Exit\n";
        cout << "====================================\n";

        int choice;
        if (!readInt("Enter choice: ", choice)) {
            cout << "[Error] Invalid input! Enter 0, 1, or 2.\n";
            continue;
        }

        if (choice == 1) {
            if (login("Admin", "admin", "1234")) {
                adminPanel();
            }
        } else if (choice == 2) {
            if (login("User", "user", "1234")) {
                userPanel();
            }
        } else if (choice == 0) {
            cout << "\nThank you for using Bangladesh Route Planner! Goodbye.\n";
            break;
        } else {
            cout << "[Error] Invalid choice! Enter 0, 1, or 2.\n";
        }
    }

    return 0;
}