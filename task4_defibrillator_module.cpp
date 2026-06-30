#include <iostream>
#include <string>

class DefibrillatorModule {
private:
    std::string serial_number;
    double battery_charge;
    std::string last_maintenance_date;
    double energy_setting;

public:
    DefibrillatorModule() : serial_number(""), battery_charge(0.0), last_maintenance_date(""), energy_setting(200.0) {}

    DefibrillatorModule(std::string sn, double charge, std::string maint) : serial_number(sn), battery_charge(charge), last_maintenance_date(maint), energy_setting(200.0) {}

    DefibrillatorModule(const DefibrillatorModule& other) {
        serial_number = other.serial_number;
        battery_charge = other.battery_charge;
        last_maintenance_date = other.last_maintenance_date;
        energy_setting = other.energy_setting;
    }

    ~DefibrillatorModule() {
        std::cout << "Defibrillator " << serial_number << " deactivated." << std::endl;
    }

    void update_battery_charge(double charge_percentage) {
        if (charge_percentage >= 0.0 && charge_percentage <= 100.0) {
            battery_charge = charge_percentage;
        }
    }

    void set_energy_level(double energy_level) {
        if (energy_level >= 0.0) {
            energy_setting = energy_level;
        }
    }

    bool perform_self_test() const {
        if (battery_charge > 15.0 && energy_setting > 0.0) {
            std::cout << "Self-test PASSED for device " << serial_number << std::endl;
            return true;
        }
        std::cout << "Self-test FAILED for device " << serial_number << std::endl;
        return false;
    }

    int calculate_estimated_remaining_uses() const {
        if (energy_setting <= 0.0) return 0;
        double percent_per_shock = energy_setting * 0.05;
        if (percent_per_shock <= 0.0) return 0;
        return static_cast<int>(battery_charge / percent_per_shock);
    }
};

int main() {
    {
        DefibrillatorModule d1;
        d1.perform_self_test();

        DefibrillatorModule d2("DF-998", 90.0, "2026-05-15");
        d2.set_energy_level(200.0);
        d2.perform_self_test();
        std::cout << "Remaining uses: " << d2.calculate_estimated_remaining_uses() << std::endl;

        DefibrillatorModule d3(d2);
        d3.update_battery_charge(45.0);
        std::cout << "Remaining uses: " << d3.calculate_estimated_remaining_uses() << std::endl;
    }
    return 0;
}
