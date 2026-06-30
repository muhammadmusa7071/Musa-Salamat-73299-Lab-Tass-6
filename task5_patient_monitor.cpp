#include <iostream>
#include <string>

class PatientMonitor {
private:
    std::string monitor_id;
    std::string patient_id;
    double* heart_rates;
    int hr_size;
    int hr_capacity;
    double* voltages;
    int volt_size;
    int volt_capacity;

public:
    PatientMonitor() : monitor_id(""), patient_id(""), heart_rates(nullptr), hr_size(0), hr_capacity(0), voltages(nullptr), volt_size(0), volt_capacity(0) {}

    PatientMonitor(std::string m_id, std::string p_id) : monitor_id(m_id), patient_id(p_id), heart_rates(nullptr), hr_size(0), hr_capacity(0), voltages(nullptr), volt_size(0), volt_capacity(0) {}

    PatientMonitor(const PatientMonitor& other) {
        monitor_id = other.monitor_id;
        patient_id = other.patient_id;
        hr_size = other.hr_size;
        hr_capacity = other.hr_capacity;
        if (other.heart_rates != nullptr) {
            heart_rates = new double[hr_capacity];
            for (int i = 0; i < hr_size; ++i) {
                heart_rates[i] = other.heart_rates[i];
            }
        } else {
            heart_rates = nullptr;
        }

        volt_size = other.volt_size;
        volt_capacity = other.volt_capacity;
        if (other.voltages != nullptr) {
            voltages = new double[volt_capacity];
            for (int i = 0; i < volt_size; ++i) {
                voltages[i] = other.voltages[i];
            }
        } else {
            voltages = nullptr;
        }
    }

    ~PatientMonitor() {
        delete[] heart_rates;
        delete[] voltages;
        std::cout << "PatientMonitor " << monitor_id << " for patient " << patient_id << " shutdown." << std::endl;
    }

    void add_heart_rate(double val) {
        if (hr_size >= hr_capacity) {
            hr_capacity = hr_capacity == 0 ? 4 : hr_capacity * 2;
            double* temp = new double[hr_capacity];
            for (int i = 0; i < hr_size; ++i) {
                temp[i] = heart_rates[i];
            }
            delete[] heart_rates;
            heart_rates = temp;
        }
        heart_rates[hr_size++] = val;
    }

    void add_voltage(double val) {
        if (volt_size >= volt_capacity) {
            volt_capacity = volt_capacity == 0 ? 4 : volt_capacity * 2;
            double* temp = new double[volt_capacity];
            for (int i = 0; i < volt_size; ++i) {
                temp[i] = voltages[i];
            }
            delete[] voltages;
            voltages = temp;
        }
        voltages[volt_size++] = val;
    }

    double compute_average_heart_rate() const {
        if (hr_size == 0) return 0.0;
        double sum = 0.0;
        for (int i = 0; i < hr_size; ++i) sum += heart_rates[i];
        return sum / hr_size;
    }

    double compute_average_voltage() const {
        if (volt_size == 0) return 0.0;
        double sum = 0.0;
        for (int i = 0; i < volt_size; ++i) sum += voltages[i];
        return sum / volt_size;
    }

    bool detect_abnormal_readings() const {
        for (int i = 0; i < hr_size; ++i) {
            if (heart_rates[i] < 60.0 || heart_rates[i] > 100.0) return true;
        }
        for (int i = 0; i < volt_size; ++i) {
            if (voltages[i] < 0.5 || voltages[i] > 2.0) return true;
        }
        return false;
    }

    void produce_summary_report() const {
        std::cout << "Monitor ID: " << monitor_id << "\nPatient ID: " << patient_id 
                  << "\nAverage Heart Rate: " << compute_average_heart_rate() 
                  << "\nAverage Voltage: " << compute_average_voltage() 
                  << "\nAbnormalities Detected: " << (detect_abnormal_readings() ? "YES" : "NO") << std::endl;
    }
};

int main() {
    {
        PatientMonitor pm1;
        pm1.produce_summary_report();

        PatientMonitor pm2("PM-303", "PT-404");
        pm2.add_heart_rate(72.0);
        pm2.add_heart_rate(105.0);
        pm2.add_voltage(1.2);
        pm2.add_voltage(0.4);
        pm2.produce_summary_report();

        PatientMonitor pm3(pm2);
        pm3.produce_summary_report();
    }
    return 0;
}
