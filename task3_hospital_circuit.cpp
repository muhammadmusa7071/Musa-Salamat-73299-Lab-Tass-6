#include <iostream>
#include <string>
#include <vector>

struct Device {
    std::string name;
    double current_draw;
};

class HospitalCircuit {
private:
    std::string circuit_id;
    double voltage_rating;
    double current_load;
    std::vector<Device> connected_devices;

public:
    HospitalCircuit() : circuit_id(""), voltage_rating(0.0), current_load(0.0) {}

    HospitalCircuit(std::string id, double voltage) : circuit_id(id), voltage_rating(voltage), current_load(0.0) {}

    HospitalCircuit(const HospitalCircuit& other) {
        circuit_id = other.circuit_id;
        voltage_rating = other.voltage_rating;
        current_load = other.current_load;
        connected_devices = other.connected_devices;
    }

    ~HospitalCircuit() {
        std::cout << "Circuit " << circuit_id << " is taken offline." << std::endl;
    }

    void add_device(std::string name, double current_draw) {
        connected_devices.push_back({name, current_draw});
        current_load += current_draw;
    }

    void remove_device(std::string name) {
        for (auto it = connected_devices.begin(); it != connected_devices.end(); ++it) {
            if (it->name == name) {
                current_load -= it->current_draw;
                connected_devices.erase(it);
                break;
            }
        }
    }

    double calculate_total_power_consumption() const {
        return voltage_rating * current_load;
    }

    bool check_overload_conditions(double max_limit) const {
        return current_load > max_limit;
    }

    void display_circuit_info() const {
        std::cout << "Circuit ID: " << circuit_id << "\nVoltage Rating: " << voltage_rating << " V\nCurrent Load: " << current_load << " A\nDevices count: " << connected_devices.size() << std::endl;
    }
};

int main() {
    {
        HospitalCircuit c1;
        c1.display_circuit_info();

        HospitalCircuit c2("ICU-C1", 220.0);
        c2.add_device("Ventilator", 2.5);
        c2.add_device("Monitor", 1.2);
        c2.display_circuit_info();
        std::cout << "Power: " << c2.calculate_total_power_consumption() << " W" << std::endl;
        std::cout << "Overload (3.0A limit): " << (c2.check_overload_conditions(3.0) ? "YES" : "NO") << std::endl;

        c2.remove_device("Monitor");
        c2.display_circuit_info();

        HospitalCircuit c3(c2);
        c3.display_circuit_info();
    }
    return 0;
}
