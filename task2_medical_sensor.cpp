#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

class MedicalSensor {
private:
    std::string sensor_id;
    std::string type;
    double calibration_factor;
    std::vector<double> recent_readings;

public:
    MedicalSensor() : sensor_id(""), type(""), calibration_factor(1.0) {}

    MedicalSensor(std::string id, std::string t, double cal) : sensor_id(id), type(t), calibration_factor(cal) {}

    MedicalSensor(const MedicalSensor& other) {
        sensor_id = other.sensor_id;
        type = other.type;
        calibration_factor = other.calibration_factor;
        recent_readings = other.recent_readings;
    }

    ~MedicalSensor() {
        std::cout << "Sensor " << sensor_id << " of type " << type << " removed from monitoring system." << std::endl;
    }

    void record_new_reading(double reading) {
        recent_readings.push_back(reading);
    }

    double calculate_average() const {
        if (recent_readings.empty()) return 0.0;
        double sum = std::accumulate(recent_readings.begin(), recent_readings.end(), 0.0);
        return sum / recent_readings.size();
    }

    double calculate_peak() const {
        if (recent_readings.empty()) return 0.0;
        return *std::max_element(recent_readings.begin(), recent_readings.end());
    }

    void apply_calibration_adjustment() {
        for (double& val : recent_readings) {
            val *= calibration_factor;
        }
    }

    void generate_sensor_report() const {
        std::cout << "Sensor ID: " << sensor_id << "\nType: " << type << "\nCalibration Factor: " << calibration_factor << "\nReadings Count: " << recent_readings.size() << "\nAverage: " << calculate_average() << "\nPeak: " << calculate_peak() << std::endl;
    }
};

int main() {
    {
        MedicalSensor s1;
        s1.generate_sensor_report();

        MedicalSensor s2("SEN-202", "ECG", 1.05);
        s2.record_new_reading(72.0);
        s2.record_new_reading(75.0);
        s2.record_new_reading(80.0);
        s2.generate_sensor_report();

        s2.apply_calibration_adjustment();
        s2.generate_sensor_report();

        MedicalSensor s3(s2);
        s3.generate_sensor_report();
    }
    return 0;
}
