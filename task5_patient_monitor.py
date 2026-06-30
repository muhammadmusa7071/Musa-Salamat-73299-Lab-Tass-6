import copy

class PatientMonitor:
    def __init__(self, monitor_id="", patient_id=""):
        self.monitor_id = monitor_id
        self.patient_id = patient_id
        self.heart_rates = []
        self.voltages = []

    @classmethod
    def deep_copy(cls, other):
        obj = cls(other.monitor_id, other.patient_id)
        obj.heart_rates = copy.deepcopy(other.heart_rates)
        obj.voltages = copy.deepcopy(other.voltages)
        return obj

    def add_heart_rate(self, val):
        self.heart_rates.append(val)

    def add_voltage(self, val):
        self.voltages.append(val)

    def compute_average_heart_rate(self):
        if not self.heart_rates:
            return 0.0
        return sum(self.heart_rates) / len(self.heart_rates)

    def compute_average_voltage(self):
        if not self.voltages:
            return 0.0
        return sum(self.voltages) / len(self.voltages)

    def detect_abnormal_readings(self):
        for val in self.heart_rates:
            if val < 60.0 or val > 100.0:
                return True
        for val in self.voltages:
            if val < 0.5 or val > 2.0:
                return True
        return False

    def produce_summary_report(self):
        print(f"Monitor ID: {self.monitor_id}")
        print(f"Patient ID: {self.patient_id}")
        print(f"Average Heart Rate: {self.compute_average_heart_rate()}")
        print(f"Average Voltage: {self.compute_average_voltage()}")
        print(f"Abnormalities Detected: {'YES' if self.detect_abnormal_readings() else 'NO'}")

    def __del__(self):
        print(f"PatientMonitor {self.monitor_id} for patient {self.patient_id} shutdown.")

if __name__ == "__main__":
    pm1 = PatientMonitor()
    pm1.produce_summary_report()

    pm2 = PatientMonitor("PM-303", "PT-404")
    pm2.add_heart_rate(72.0)
    pm2.add_heart_rate(105.0)
    pm2.add_voltage(1.2)
    pm2.add_voltage(0.4)
    pm2.produce_summary_report()

    pm3 = PatientMonitor.deep_copy(pm2)
    pm3.produce_summary_report()
