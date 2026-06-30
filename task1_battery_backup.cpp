#include <iostream>
#include <string>
#include <algorithm>

class BatteryBackup {
private:
    std::string battery_id;
    double capacity;
    double current_charge;
    double voltage;

public:
    BatteryBackup() : battery_id(""), capacity(0.0), current_charge(0.0), voltage(0.0) {}

    BatteryBackup(std::string id, double cap, double volt) : battery_id(id), capacity(cap), current_charge(cap), voltage(volt) {}

    BatteryBackup(const BatteryBackup& other) {
        battery_id = other.battery_id;
        capacity = other.capacity;
        current_charge = other.current_charge;
        voltage = other.voltage;
    }

    ~BatteryBackup() {
        std::cout << "Shutdown: Battery " << battery_id << " is offline." << std::endl;
    }

    void charge(double amount) {
        if (amount > 0) {
            current_charge = std::min(capacity, current_charge + amount);
        }
    }

    bool discharge(double amount) {
        if (amount > 0 && amount <= current_charge) {
            current_charge -= amount;
            return true;
        }
        return false;
    }

    double calculate_remaining_backup_time(double load_current) const {
        if (load_current <= 0) return 0.0;
        return current_charge / load_current;
    }

    void display_status() const {
        std::cout << "ID: " << battery_id << ", Capacity: " << capacity << " Ah, Charge: " << current_charge << " Ah, Voltage: " << voltage << " V" << std::endl;
    }
};

int main() {
    {
        BatteryBackup b1;
        b1.display_status();

        BatteryBackup b2("BAT-101", 150.0, 12.0);
        b2.display_status();

        b2.discharge(50.0);
        b2.display_status();
        std::cout << "Remaining time (10A load): " << b2.calculate_remaining_backup_time(10.0) << " hours" << std::endl;

        BatteryBackup b3(b2);
        b3.display_status();

        b3.charge(20.0);
        b3.display_status();
    }
    return 0;
}
