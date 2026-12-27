#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

class ServiceSpec {
private:
    string serviceName;
    double laborCost;
    double partsCost;

public:
    ServiceSpec() : serviceName("General Check"), laborCost(0.0), partsCost(0.0) {}

    ServiceSpec(const string& name, double labor, double parts)
        : serviceName(name), laborCost(labor), partsCost(parts) {}

    string getServiceName() const { return serviceName; }
    double getTotalCost() const { return laborCost + partsCost; }
};

class Person {
protected:
    int id;
    string name;
    string phone;

public:
    Person() : id(0), name("Unknown"), phone("N/A") {}
    Person(int personId, const string& personName, const string& personPhone)
        : id(personId), name(personName), phone(personPhone) {}
    virtual ~Person() {}

    int getId() const { return id; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
};

class Customer : public Person {
public:
    Customer() : Person() {}
    Customer(int cId, const string& cName, const string& cPhone)
        : Person(cId, cName, cPhone) {}
};

class Mechanic : public Person {
private:
    string specialty;

public:
    Mechanic() : Person(), specialty("General") {}
    Mechanic(int mId, const string& mName, const string& mPhone, const string& spec)
        : Person(mId, mName, mPhone), specialty(spec) {}

    string getSpecialty() const { return specialty; }
};

class Vehicle {
protected:
    int vehicleId;
    string plateNumber;
    string model;
    bool inService;

public:
    static int totalVehicles;

    Vehicle() : vehicleId(0), plateNumber("N/A"), model("Unknown"), inService(false) {
        totalVehicles++;
    }

    Vehicle(int id, const string& plate, const string& modelName)
        : vehicleId(id), plateNumber(plate), model(modelName), inService(false) {
        totalVehicles++;
    }

    virtual ~Vehicle() {
        totalVehicles--;
    }

    int getId() const { return vehicleId; }
    string getPlate() const { return plateNumber; }
    string getModel() const { return model; }
    bool isInService() const { return inService; }
    void setInService(bool status) { inService = status; }

    virtual string getType() const = 0;
    virtual double calculateServiceCharge(double baseAmount) const = 0;
    virtual string serialize() const = 0;

    virtual void display() const {
        cout << "VID: " << vehicleId
             << " | Type: " << getType()
             << " | Plate: " << plateNumber
             << " | Model: " << model
             << " | Status: " << (inService ? "In Service" : "Available") << endl;
    }
};

int Vehicle::totalVehicles = 0;

class Car : public Vehicle {
private:
    int doors;

public:
    Car(int id, const string& plate, const string& modelName, int doorCount)
        : Vehicle(id, plate, modelName), doors(doorCount) {}

    string getType() const override { return "Car"; }

    double calculateServiceCharge(double baseAmount) const override {
        return baseAmount * 1.15; // Car bay & diagnostic surcharge
    }

    string serialize() const override {
        return "CAR|" + to_string(vehicleId) + "|" + plateNumber + "|" + model + "|" +
               to_string(inService ? 1 : 0) + "|" + to_string(doors);
    }
};

class Motorcycle : public Vehicle {
private:
    int engineCc;

public:
    Motorcycle(int id, const string& plate, const string& modelName, int cc)
        : Vehicle(id, plate, modelName), engineCc(cc) {}

    string getType() const override { return "Motorcycle"; }

    double calculateServiceCharge(double baseAmount) const override {
        return baseAmount * 0.85; // Lighter parts/bay rate
    }

    string serialize() const override {
        return "BIKE|" + to_string(vehicleId) + "|" + plateNumber + "|" + model + "|" +
               to_string(inService ? 1 : 0) + "|" + to_string(engineCc);
    }
};

class RepairRecord {
private:
    int recordId;
    ServiceSpec spec;        // Composition: owned by RepairRecord
    Customer* customer;      // Aggregation
    Mechanic* mechanic;      // Aggregation
    Vehicle* vehicle;        // Aggregation
    double finalBill;
    bool completed;

public:
    static int totalRecords;

    RepairRecord()
        : recordId(0), customer(nullptr), mechanic(nullptr),
          vehicle(nullptr), finalBill(0.0), completed(false) {
        totalRecords++;
    }

    RepairRecord(int id, const ServiceSpec& s, Customer* c, Mechanic* m, Vehicle* v)
        : recordId(id), spec(s), customer(c), mechanic(m), vehicle(v), completed(false) {
        totalRecords++;
        finalBill = (vehicle != nullptr) ? vehicle->calculateServiceCharge(spec.getTotalCost())
                                         : spec.getTotalCost();
        if (vehicle != nullptr) {
            vehicle->setInService(true);
        }
    }

    ~RepairRecord() {
        totalRecords--;
    }

    int getId() const { return recordId; }
    double getBill() const { return finalBill; }
    bool isCompleted() const { return completed; }

    void markCompleted() {
        completed = true;
        if (vehicle != nullptr) {
            vehicle->setInService(false);
        }
    }

    void display() const {
        cout << "Job #" << recordId
             << " | Service: " << spec.getServiceName()
             << " | Vehicle: " << (vehicle ? vehicle->getPlate() : "N/A")
             << " | Customer: " << (customer ? customer->getName() : "N/A")
             << " | Mechanic: " << (mechanic ? mechanic->getName() : "N/A")
             << " | Bill: " << fixed << setprecision(2) << finalBill
             << " | State: " << (completed ? "Completed" : "Open") << endl;
    }
};

int RepairRecord::totalRecords = 0;

class Workshop {
private:
    static const int MAX_PEOPLE = 50;
    static const int MAX_VEHICLES = 50;
    static const int MAX_RECORDS = 100;

    Customer customers[MAX_PEOPLE];
    int customerCount;

    Mechanic mechanics[MAX_PEOPLE];
    int mechanicCount;

    Vehicle* vehicles[MAX_VEHICLES];
    int vehicleCount;

    RepairRecord records[MAX_RECORDS];
    int recordCount;

    int findVehicleIndex(int id) const {
        for (int i = 0; i < vehicleCount; i++) {
            if (vehicles[i] != nullptr && vehicles[i]->getId() == id) {
                return i;
            }
        }
        return -1;
    }

    Customer* findCustomer(int id) {
        for (int i = 0; i < customerCount; i++) {
            if (customers[i].getId() == id) return &customers[i];
        }
        return nullptr;
    }

    Mechanic* findMechanic(int id) {
        for (int i = 0; i < mechanicCount; i++) {
            if (mechanics[i].getId() == id) return &mechanics[i];
        }
        return nullptr;
    }

    int readInt(const string& prompt) const {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid integer.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    double readDouble(const string& prompt) const {
        double val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                cin.ignore(10000, '\n');
                return val;
            }
            cout << "Invalid number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

public:
    Workshop() : customerCount(0), mechanicCount(0), vehicleCount(0), recordCount(0) {
        customers[customerCount++] = Customer(101, "Bilal Ahmed", "0300-1112233");
        customers[customerCount++] = Customer(102, "Sana Tariq", "0321-4455667");
        mechanics[mechanicCount++] = Mechanic(201, "Ustad Tariq", "0333-7788990", "Engine & EFI");
        mechanics[mechanicCount++] = Mechanic(202, "Kamran Ali", "0301-9988776", "Brakes & Suspension");
    }

    ~Workshop() {
        for (int i = 0; i < vehicleCount; i++) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }
    }

    void registerVehicle() {
        if (vehicleCount >= MAX_VEHICLES) {
            cout << "Vehicle capacity reached.\n";
            return;
        }
        int id = readInt("Vehicle ID: ");
        if (id <= 0 || findVehicleIndex(id) != -1) {
            cout << "Invalid or duplicate Vehicle ID.\n";
            return;
        }

        string plate, model;
        cout << "Plate Number: ";
        getline(cin, plate);
        cout << "Model: ";
        getline(cin, model);

        cout << "1. Car  2. Motorcycle\n";
        int type = readInt("Choice: ");
        if (type == 1) {
            int doors = readInt("Doors: ");
            if (doors <= 0) {
                cout << "Doors must be positive.\n";
                return;
            }
            vehicles[vehicleCount++] = new Car(id, plate, model, doors);
        } else if (type == 2) {
            int cc = readInt("Engine CC: ");
            if (cc <= 0) {
                cout << "CC must be positive.\n";
                return;
            }
            vehicles[vehicleCount++] = new Motorcycle(id, plate, model, cc);
        } else {
            cout << "Invalid vehicle type.\n";
            return;
        }
        cout << "Vehicle registered.\n";
    }

    void listVehicles() const {
        if (vehicleCount == 0) {
            cout << "No vehicles registered.\n";
            return;
        }
        for (int i = 0; i < vehicleCount; i++) {
            vehicles[i]->display();
        }
    }

    void createRepairJob() {
        if (recordCount >= MAX_RECORDS) {
            cout << "Repair log full.\n";
            return;
        }
        int jobId = readInt("Job ID: ");
        int vid = readInt("Vehicle ID: ");
        int cid = readInt("Customer ID: ");
        int mid = readInt("Mechanic ID: ");

        int vIdx = findVehicleIndex(vid);
        Customer* cust = findCustomer(cid);
        Mechanic* mech = findMechanic(mid);

        if (vIdx == -1 || cust == nullptr || mech == nullptr) {
            cout << "Invalid vehicle, customer, or mechanic ID.\n";
            return;
        }

        string sName;
        cout << "Service Name: ";
        getline(cin, sName);
        double labor = readDouble("Labor Cost: ");
        double parts = readDouble("Parts Cost: ");
        if (labor < 0 || parts < 0) {
            cout << "Costs cannot be negative.\n";
            return;
        }

        ServiceSpec spec(sName, labor, parts);
        records[recordCount++] = RepairRecord(jobId, spec, cust, mech, vehicles[vIdx]);
        cout << "Repair job created.\n";
    }

    void completeRepairJob() {
        int jobId = readInt("Enter Job ID to complete: ");
        for (int i = 0; i < recordCount; i++) {
            if (records[i].getId() == jobId) {
                records[i].markCompleted();
                cout << "Job marked completed.\n";
                return;
            }
        }
        cout << "Job not found.\n";
    }

    void listJobs() const {
        if (recordCount == 0) {
            cout << "No repair jobs found.\n";
            return;
        }
        for (int i = 0; i < recordCount; i++) {
            records[i].display();
        }
    }

    void saveVehicles(const string& fileName = "workshop_vehicles.txt") const {
        ofstream out(fileName.c_str());
        if (!out) {
            cout << "Could not open file for saving.\n";
            return;
        }
        out << vehicleCount << "\n";
        for (int i = 0; i < vehicleCount; i++) {
            out << vehicles[i]->serialize() << "\n";
        }
        out.close();
        cout << "Saved vehicles to " << fileName << ".\n";
    }

    void loadVehicles(const string& fileName = "workshop_vehicles.txt") {
        ifstream in(fileName.c_str());
        if (!in) return;

        for (int i = 0; i < vehicleCount; i++) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }
        vehicleCount = 0;

        int count = 0;
        if (!(in >> count)) return;
        in.ignore(10000, '\n');

        for (int i = 0; i < count && vehicleCount < MAX_VEHICLES; i++) {
            string line;
            if (!getline(in, line)) break;

            string parts[6];
            int idx = 0;
            string cur = "";
            for (size_t c = 0; c < line.size(); c++) {
                if (line[c] == '|') {
                    if (idx < 6) parts[idx++] = cur;
                    cur = "";
                } else {
                    cur += line[c];
                }
            }
            if (idx < 6) parts[idx] = cur;

            string type = parts[0];
            int id = stoi(parts[1]);
            string plate = parts[2];
            string model = parts[3];
            bool status = (stoi(parts[4]) == 1);
            int extra = stoi(parts[5]);

            Vehicle* v = nullptr;
            if (type == "CAR") v = new Car(id, plate, model, extra);
            else if (type == "BIKE") v = new Motorcycle(id, plate, model, extra);

            if (v != nullptr) {
                v->setInService(status);
                vehicles[vehicleCount++] = v;
            }
        }
        in.close();
    }

    void run() {
        loadVehicles();
        while (true) {
            cout << "\n1. Register Vehicle\n"
                 << "2. List Vehicles\n"
                 << "3. Create Repair Job\n"
                 << "4. Complete Repair Job\n"
                 << "5. List Repair Jobs\n"
                 << "6. Save Vehicles\n"
                 << "0. Exit\n";
            int choice = readInt("Choice: ");

            if (choice == 1) registerVehicle();
            else if (choice == 2) listVehicles();
            else if (choice == 3) createRepairJob();
            else if (choice == 4) completeRepairJob();
            else if (choice == 5) listJobs();
            else if (choice == 6) saveVehicles();
            else if (choice == 0) {
                saveVehicles();
                break;
            } else {
                cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    Workshop shop;
    shop.run();
    return 0;
}
