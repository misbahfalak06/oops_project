#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ----------------------------
// Custom Exception
// ----------------------------
class DeviceOverloadException {
    string message;
public:
    DeviceOverloadException(string msg) : message(msg) {}
    string getMessage() { return message; }
};

// ----------------------------
// Base Class: Device
// ----------------------------
class Device {
protected:
    string name;
    int power; // power in %
public:
    Device(string n, int p = 0) : name(n), power(p) {}

    // Virtual Function → Runtime Polymorphism
    virtual void displayStatus() {
        cout << name << " Power: " << power << "%\n";
    }

    // Operator Overloading: Increase Power
    void operator+(int val) {
        if (power + val > 100)
            throw DeviceOverloadException("Power overload! Maximum limit is 100%");
        power += val;
    }

    // Operator Overloading: Decrease Power
    void operator-(int val) {
        power -= val;
        if (power < 0) power = 0;
    }

    // Save Device State
    virtual void saveToFile() {
        ofstream fout("device_status.txt", ios::app);
        fout << name << " Power: " << power << "%\n";
        fout.close();
    }
};

// ----------------------------
// Derived Classes
// ----------------------------

// SMART LIGHT
class SmartLight : public Device {
public:
    SmartLight() : Device("Smart Light") {}
    void displayStatus() override {
        cout << "[LIGHT] Brightness: " << power << "%\n";
    }
};

// SMART FAN
class SmartFan : public Device {
public:
    SmartFan() : Device("Smart Fan") {}
    void displayStatus() override {
        cout << "[FAN] Speed: " << power << "%\n";
    }
};

// SMART AC
class SmartAC : public Device {
public:
    SmartAC() : Device("Smart AC") {}
    void displayStatus() override {
        cout << "[AC] Cooling Level: " << power << "%\n";
    }
};

// ----------------------------
// Main Program
// ----------------------------
int main() {
    Device* devices[3];
    devices[0] = new SmartLight();
    devices[1] = new SmartFan();
    devices[2] = new SmartAC();

    int choice, amount;

    while (true) {
        cout << "\n---- SMART HOME CONTROLLER ----\n";
        cout << "1. Increase Power\n2. Decrease Power\n3. Display Status\n4. Save to File\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 5) break;

        cout << "Select device: 1.Light  2.Fan  3.AC : ";
        int dev; 
        cin >> dev;
        dev--;

        try {
            switch (choice) {
                case 1:
                    cout << "Enter amount to increase: ";
                    cin >> amount;
                    *devices[dev] + amount;   // operator +
                    break;

                case 2:
                    cout << "Enter amount to decrease: ";
                    cin >> amount;
                    *devices[dev] - amount;   // operator -
                    break;

                case 3:
                    devices[dev]->displayStatus();
                    break;

                case 4:
                    devices[dev]->saveToFile();
                    cout << "Device status saved.\n";
                    break;

                default:
                    cout << "Invalid option.\n";
            }
        } 
        catch (DeviceOverloadException &e) {
            cout << "Error: " << e.getMessage() << endl;
        }
    }

    cout << "\nThank you for using Smart Home Controller.\n";
    return 0;
}
