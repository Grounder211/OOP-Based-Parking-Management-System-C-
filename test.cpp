#include <iostream>
#include <vector>
#include <fstream>
#include <exception>
#include <memory>
using namespace std;

class SlotFullException : public exception {
public:
    const char* what() const noexcept override {
        return "No parking slots available!";
    }
};

class Vehicle {
protected:
    string number;
public:
    Vehicle(string num) : number(num) {}
    virtual void showInfo() = 0;
    virtual int calculateFee() = 0;
    string getNumber() { return number; }
    virtual ~Vehicle() {}
};

class Car : public Vehicle {
public:
    Car(string n) : Vehicle(n) {}
    void showInfo() override {
        cout << "Car Number: " << number << endl;
    }
    int calculateFee() override {
        return 50;
    }
};

class Bike : public Vehicle {
public:
    Bike(string n) : Vehicle(n) {}
    void showInfo() override {
        cout << "Bike Number: " << number << endl;
    }
    int calculateFee() override {
        return 20;
    }
};

class Truck : public Vehicle {
public:
    Truck(string n) : Vehicle(n) {}
    void showInfo() override {
        cout << "Truck Number: " << number << endl;
    }
    int calculateFee() override {
        return 80;
    }
};

class ParkingSlot {
    std::unique_ptr<Vehicle> vehicle;
    bool isFree;
public:
    ParkingSlot() : vehicle(nullptr), isFree(true) {}

    void parkVehicle(std::unique_ptr<Vehicle> v) {
        if (!isFree) throw SlotFullException();
        vehicle = std::move(v);
        isFree = false;
    }

    void removeVehicle() {
        vehicle.reset();
        isFree = true;
    }

    bool free() const { return isFree; }

    Vehicle* getVehicle() {
        return vehicle.get();
    }
};

class ParkingLot {
    vector<ParkingSlot> slots;
public:
    ParkingLot(int size) {
        slots.resize(size);
    }

    void park(std::unique_ptr<Vehicle> v) {
        for (auto& slot : slots) {
            if (slot.free()) {
                slot.parkVehicle(std::move(v));

                ofstream log("parking_log.txt", ios::app);
                log << "Vehicle " << slot.getVehicle()->getNumber()
                    << " parked. Fee: " << slot.getVehicle()->calculateFee() << endl;

                cout << "Vehicle parked successfully!\n";
                return;
            }
        }
        throw SlotFullException();
    }

    bool removeByNumber(const string& num) {
        for (auto& slot : slots) {
            if (!slot.free() && slot.getVehicle()->getNumber() == num) {
                ofstream log("parking_log.txt", ios::app);
                log << "Vehicle " << num << " removed.\n";
                slot.removeVehicle();
                return true;
            }
        }
        return false;
    }

    void display() {
        cout << "\nParking Status:\n";
        for (auto& slot : slots) {
            if (!slot.free()) {
                slot.getVehicle()->showInfo();
                cout << "Fee: " << slot.getVehicle()->calculateFee() << endl;
            }
        }
    }
};

// TICKET PRINTING USING OPERATOR OVERLOADING
ostream& operator<<(ostream& out, Vehicle& v) {
    out << "TICKET\nVehicle Number: " << v.getNumber()
        << "\nParking Fee: " << v.calculateFee() << endl;
    return out;
}

int main() {
    ParkingLot lot(3);

    while (true) {
        cout << "\n1. Park Car\n2. Park Bike\n3. Park Truck\n4. Show All\n5. Remove Vehicle\n6. Exit\n";
        int choice;
        if (!(cin >> choice)) break;

        try {
            if (choice == 1) {
                string n;
                cout << "Enter Car number: ";
                cin >> n;
                auto v = std::make_unique<Car>(n);
                cout << *v;
                lot.park(std::move(v));
            } else if (choice == 2) {
                string n;
                cout << "Enter Bike number: ";
                cin >> n;
                auto v = std::make_unique<Bike>(n);
                cout << *v;
                lot.park(std::move(v));
            } else if (choice == 3) {
                string n;
                cout << "Enter Truck number: ";
                cin >> n;
                auto v = std::make_unique<Truck>(n);
                cout << *v;
                lot.park(std::move(v));
            } else if (choice == 4) {
                lot.display();
            } else if (choice == 5) {
                string n;
                cout << "Enter vehicle number to remove: ";
                cin >> n;
                if (lot.removeByNumber(n)) {
                    cout << "Vehicle removed.\n";
                } else {
                    cout << "Vehicle not found.\n";
                }
            } else {
                break;
            }
        }
        catch (SlotFullException& e) {
            cout << e.what() << endl;
        }
    }
    return 0;
}
