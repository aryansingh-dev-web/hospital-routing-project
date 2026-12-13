#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <string>
#include <limits>
#include <algorithm>
#include <functional>
#include <iomanip>
using namespace std;

const int INF = numeric_limits<int>::max() / 4;

// ---------------------------- Data Models ---------------------------
struct Patient {
    int id{};
    string name;
    int criticality{};          // 1 (low) to 10 (critical)
    bool needsICU{};
    bool needsVentilator{};
    bool needsSpecialist{};
    int location{};
    int priority{};
    int arrivalOrder{};
};

struct Hospital {
    int id{};
    string name;
    int node{};
    bool icuAvailable{};
    bool ventilatorAvailable{};
    bool specialistAvailable{};
    int currentLoad{};
    int treatmentTime{};        // estimated minutes
};

// Highest priority first; for equal scores, earlier arrival first.
struct PatientCompare {
    bool operator()(const Patient& a, const Patient& b) const {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.arrivalOrder > b.arrivalOrder;
    }
};

// ---------------------------- Road Graph ---------------------------
class RoadGraph {
    vector<vector<pair<int, int>>> adj;
    vector<string> nodeNames;

public:
    explicit RoadGraph(int n = 0) : adj(n), nodeNames(n) {}

    int size() const { return static_cast<int>(adj.size()); }

    void setNodeName(int node, const string& name) {
        if (node >= 0 && node < size()) nodeNames[node] = name;
    }

    string getNodeName(int node) const {
        if (node < 0 || node >= size()) return "Unknown";
        if (nodeNames[node].empty()) return "Location " + to_string(node);
        return nodeNames[node];
    }

    void addRoad(int u, int v, int minutes) {
        if (u < 0 || v < 0 || u >= size() || v >= size() || minutes < 0) {
            cout << "Invalid road details. Nodes must be valid and time non-negative.\n";
            return;
        }
        adj[u].push_back({v, minutes});
        adj[v].push_back({u, minutes}); // two-way road
        cout << "Road added successfully.\n";
    }

    // Returns {minimum travel time, route as node IDs}.
    pair<int, vector<int>> shortestPath(int source, int destination) const {
        if (source < 0 || destination < 0 ||
            source >= size() || destination >= size())
            return {INF, {}};

        vector<int> dist(size(), INF), parent(size(), -1);
        priority_queue<pair<int, int>,
                       vector<pair<int, int>>,
                       greater<pair<int, int>>> pq;

        dist[source] = 0;
        pq.push({0, source});

        while (!pq.empty()) {
            auto [currentDistance, u] = pq.top();
            pq.pop();
            if (currentDistance != dist[u]) continue;
            if (u == destination) break;

            for (const auto& edge : adj[u]) {
                int v = edge.first;
                int weight = edge.second;
                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[destination] == INF) return {INF, {}};

        vector<int> route;
        for (int at = destination; at != -1; at = parent[at])
            route.push_back(at);
        reverse(route.begin(), route.end());
        return {dist[destination], route};
    }
};

// ------------------------- Patient Record BST ------------------------
class PatientBST {
    struct Node {
        Patient data;
        Node* left;
        Node* right;
        explicit Node(const Patient& p) : data(p), left(nullptr), right(nullptr) {}
    };

    Node* root = nullptr;

    Node* insertNode(Node* node, const Patient& p) {
        if (!node) return new Node(p);
        if (p.id < node->data.id)
            node->left = insertNode(node->left, p);
        else if (p.id > node->data.id)
            node->right = insertNode(node->right, p);
        else
            node->data = p; // update an existing patient ID
        return node;
    }

    const Patient* searchNode(Node* node, int id) const {
        if (!node) return nullptr;
        if (id == node->data.id) return &node->data;
        if (id < node->data.id) return searchNode(node->left, id);
        return searchNode(node->right, id);
    }

    void inorderNode(Node* node) const {
        if (!node) return;
        inorderNode(node->left);
        cout << "ID: " << node->data.id
             << " | Name: " << node->data.name
             << " | Priority: " << node->data.priority << '\n';
        inorderNode(node->right);
    }

    void destroy(Node* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~PatientBST() { destroy(root); }

    void insert(const Patient& p) { root = insertNode(root, p); }

    const Patient* search(int id) const { return searchNode(root, id); }

    void displaySorted() const {
        if (!root) cout << "No patient records available.\n";
        else inorderNode(root);
    }
};

// ------------------------- Main Application ------------------------
class HospitalEmergencySystem {
    RoadGraph graph;
    unordered_map<int, Hospital> hospitals; // hash table by hospital ID
    priority_queue<Patient, vector<Patient>, PatientCompare> emergencyQueue;
    queue<Patient> routineQueue;             // FIFO routine patients
    PatientBST patientRecords;
    int arrivalCounter = 0;

    int calculatePriority(const Patient& p) const {
        int score = p.criticality * 10;
        if (p.needsICU) score += 10;
        if (p.needsVentilator) score += 10;
        if (p.criticality >= 9) score += 5;
        if (p.needsSpecialist) score += 5;
        return score;
    }

    bool hospitalEligible(const Hospital& h, const Patient& p) const {
        if (p.needsICU && !h.icuAvailable) return false;
        if (p.needsVentilator && !h.ventilatorAvailable) return false;
        if (p.needsSpecialist && !h.specialistAvailable) return false;
        return true;
    }

    void printRoute(const vector<int>& route) const {
        for (size_t i = 0; i < route.size(); ++i) {
            cout << graph.getNodeName(route[i]);
            if (i + 1 < route.size()) cout << " -> ";
        }
        cout << '\n';
    }

public:
    explicit HospitalEmergencySystem(int nodes) : graph(nodes) {}

    void setLocationName(int node, const string& name) {
        graph.setNodeName(node, name);
    }

    void addPatient() {
        Patient p;
        cout << "Patient numeric ID: ";
        cin >> p.id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Patient name: ";
        getline(cin, p.name);
        cout << "Criticality (1-10): ";
        cin >> p.criticality;
        if (p.criticality < 1 || p.criticality > 10) {
            cout << "Criticality must be between 1 and 10.\n";
            return;
        }
        cout << "Needs ICU? (1=yes, 0=no): ";
        cin >> p.needsICU;
        cout << "Needs ventilator? (1=yes, 0=no): ";
        cin >> p.needsVentilator;
        cout << "Needs specialist? (1=yes, 0=no): ";
        cin >> p.needsSpecialist;
        cout << "Current location node (0 to " << graph.size() - 1 << "): ";
        cin >> p.location;
        if (p.location < 0 || p.location >= graph.size()) {
            cout << "Invalid location node.\n";
            return;
        }

        p.priority = calculatePriority(p);
        p.arrivalOrder = arrivalCounter++;
        patientRecords.insert(p);

        // Critical/emergency cases use the max-priority queue.
        // Routine cases use the normal FIFO queue.
        if (p.criticality >= 7 || p.needsICU || p.needsVentilator) {
            emergencyQueue.push(p);
            cout << "Patient added to emergency priority queue. Score: "
                 << p.priority << '\n';
        } else {
            routineQueue.push(p);
            cout << "Patient added to routine FIFO queue. Score: "
                 << p.priority << '\n';
        }
    }

    void addOrUpdateHospital() {
        Hospital h;
        cout << "Hospital numeric ID: ";
        cin >> h.id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Hospital name: ";
        getline(cin, h.name);
        cout << "Hospital location node (0 to " << graph.size() - 1 << "): ";
        cin >> h.node;
        if (h.node < 0 || h.node >= graph.size()) {
            cout << "Invalid node.\n";
            return;
        }
        cout << "ICU available? (1=yes, 0=no): ";
        cin >> h.icuAvailable;
        cout << "Ventilator available? (1=yes, 0=no): ";
        cin >> h.ventilatorAvailable;
        cout << "Specialist available? (1=yes, 0=no): ";
        cin >> h.specialistAvailable;
        cout << "Current patient load: ";
        cin >> h.currentLoad;
        cout << "Estimated treatment time (minutes): ";
        cin >> h.treatmentTime;

        hospitals[h.id] = h; // insert/update in hash table
        graph.setNodeName(h.node, h.name);
        cout << "Hospital stored successfully in hash table.\n";
    }

    void addRoad() {
        int u, v, minutes;
        cout << "From node: ";
        cin >> u;
        cout << "To node: ";
        cin >> v;
        cout << "Estimated travel time in minutes: ";
        cin >> minutes;
        graph.addRoad(u, v, minutes);
    }

    void showPriorityQueue() const {
        auto copy = emergencyQueue;
        if (copy.empty()) cout << "Emergency queue is empty.\n";
        while (!copy.empty()) {
            const Patient& p = copy.top();
            cout << "ID: " << p.id << " | " << p.name
                 << " | Priority: " << p.priority << '\n';
            copy.pop();
        }
        cout << "Routine patients waiting: " << routineQueue.size() << '\n';
    }

    void findBestHospital(const Patient& p) {
        int bestHospitalId = -1;
        int bestTravel = INF;
        int bestTreatment = INF;
        int bestLoad = INF;
        vector<int> bestRoute;

        for (const auto& entry : hospitals) {
            const Hospital& h = entry.second;
            if (!hospitalEligible(h, p)) continue;

            auto result = graph.shortestPath(p.location, h.node);
            int travel = result.first;
            if (travel == INF) continue;

            // Primary choice: shortest travel time.
            // Tie-breakers: treatment time, then current hospital load.
            if (travel < bestTravel ||
                (travel == bestTravel && h.treatmentTime < bestTreatment) ||
                (travel == bestTravel && h.treatmentTime == bestTreatment &&
                 h.currentLoad < bestLoad)) {
                bestHospitalId = h.id;
                bestTravel = travel;
                bestTreatment = h.treatmentTime;
                bestLoad = h.currentLoad;
                bestRoute = result.second;
            }
        }

        if (bestHospitalId == -1) {
            cout << "No reachable hospital satisfies the patient's requirements.\n";
            return;
        }

        Hospital& chosen = hospitals[bestHospitalId];
        cout << "\n========== EMERGENCY ROUTING RESULT ==========\n";
        cout << "Patient ID          : " << p.id << '\n';
        cout << "Patient Name        : " << p.name << '\n';
        cout << "Priority Score      : " << p.priority << '\n';
        cout << "Recommended Hospital: " << chosen.name
             << " (ID " << chosen.id << ")\n";
        cout << "Optimal Route       : ";
        printRoute(bestRoute);
        cout << "Estimated Travel    : " << bestTravel << " minutes\n";
        cout << "Treatment Estimate  : " << chosen.treatmentTime << " minutes\n";
        cout << "ICU                 : "
             << (chosen.icuAvailable ? "Available" : "Unavailable") << '\n';
        cout << "Ventilator          : "
             << (chosen.ventilatorAvailable ? "Available" : "Unavailable") << '\n';
        cout << "Specialist          : "
             << (chosen.specialistAvailable ? "Available" : "Unavailable") << '\n';
        cout << "==============================================\n";

        // Reserve resources in this simulation after assignment.
        if (p.needsICU) chosen.icuAvailable = false;
        if (p.needsVentilator) chosen.ventilatorAvailable = false;
        if (p.needsSpecialist) chosen.specialistAvailable = false;
        ++chosen.currentLoad;
    }

    void processNextPatient() {
        Patient p;
        if (!emergencyQueue.empty()) {
            p = emergencyQueue.top();
            emergencyQueue.pop();
        } else if (!routineQueue.empty()) {
            p = routineQueue.front();
            routineQueue.pop();
        } else {
            cout << "No patients are waiting.\n";
            return;
        }
        cout << "\nProcessing patient " << p.id << "...\n";
        findBestHospital(p);
    }

    void searchPatient() const {
        int id;
        cout << "Enter patient ID: ";
        cin >> id;
        const Patient* p = patientRecords.search(id);
        if (!p) {
            cout << "Patient record not found.\n";
            return;
        }
        cout << "ID: " << p->id << " | Name: " << p->name
             << " | Criticality: " << p->criticality
             << " | Priority: " << p->priority << '\n';
    }

    void displayHospitals() const {
        if (hospitals.empty()) {
            cout << "No hospitals registered.\n";
            return;
        }
        for (const auto& entry : hospitals) {
            const Hospital& h = entry.second;
            cout << "ID: " << h.id << " | " << h.name
                 << " | Node: " << h.node
                 << " | ICU: " << (h.icuAvailable ? "Yes" : "No")
                 << " | Ventilator: " << (h.ventilatorAvailable ? "Yes" : "No")
                 << " | Specialist: " << (h.specialistAvailable ? "Yes" : "No")
                 << " | Load: " << h.currentLoad << '\n';
        }
    }

    void displayPatientRecords() const {
        cout << "\nPatient records in ascending ID order (BST inorder):\n";
        patientRecords.displaySorted();
    }
};

int main() {
    int nodeCount;
    cout << "HOSPITAL EMERGENCY ROUTING SYSTEM\n";
    cout << "Enter number of road-network locations: ";
    cin >> nodeCount;
    if (nodeCount <= 0) {
        cout << "Number of locations must be positive.\n";
        return 0;
    }

    HospitalEmergencySystem system(nodeCount);
    for (int i = 0; i < nodeCount; ++i) {
        string name;
        cout << "Name for location node " << i << ": ";
        cin >> ws;
        getline(cin, name);
        system.setLocationName(i, name);
    }

    int choice;
    do {
        cout << "\n========== MAIN MENU ==========\n"
             << "1. Add Patient\n"
             << "2. Add / Update Hospital\n"
             << "3. Add Road\n"
             << "4. Show Patient Priority Queue\n"
             << "5. Process Next Patient / Find Best Hospital\n"
             << "6. Search Patient Record (BST)\n"
             << "7. Display All Patient Records (BST)\n"
             << "8. Display Hospital Information (Hash Table)\n"
             << "9. Exit\n"
             << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: system.addPatient(); break;
            case 2: system.addOrUpdateHospital(); break;
            case 3: system.addRoad(); break;
            case 4: system.showPriorityQueue(); break;
            case 5: system.processNextPatient(); break;
            case 6: system.searchPatient(); break;
            case 7: system.displayPatientRecords(); break;
            case 8: system.displayHospitals(); break;
            case 9: cout << "Exiting system. Thank you.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 9);

    return 0;
}

/*
Compilation:
    g++ -std=c++17 Hospital_Emergency_Routing_System.cpp -o hospital_system

Important academic note:
This is a console-based simulation using sample/manual inputs. It is not a
medical decision system and does not connect to live hospital or GPS data.
*/
