class MedicalSensor:
    def __init__(self, sensor_id="", type="", calibration_factor=1.0):
        self.sensor_id = sensor_id
        self.type = type
        self.calibration_factor = calibration_factor
        self.recent_readings = []

    @classmethod
    def copy_construct(cls, other):
        obj = cls(other.sensor_id, other.type, other.calibration_factor)
        obj.recent_readings = list(other.recent_readings)
        return obj

    def record_new_reading(self, reading):
        self.recent_readings.append(reading)

    def calculate_average(self):
        if not self.recent_readings:
            return 0.0
        return sum(self.recent_readings) / len(self.recent_readings)

    def calculate_peak(self):
        if not self.recent_readings:
            return 0.0
        return max(self.recent_readings)

    def apply_calibration_adjustment(self):
        self.recent_readings = [val * self.calibration_factor for val in self.recent_readings]

    def generate_sensor_report(self):
        print(f"Sensor ID: {self.sensor_id}")
        print(f"Type: {self.type}")
        print(f"Calibration Factor: {self.calibration_factor}")
        print(f"Readings Count: {len(self.recent_readings)}")
        print(f"Average: {self.calculate_average()}")
        print(f"Peak: {self.calculate_peak()}")

    def __del__(self):
        print(f"Sensor {self.sensor_id} of type {self.type} removed from monitoring system.")

if __name__ == "__main__":
    s1 = MedicalSensor()
    s1.generate_sensor_report()

    s2 = MedicalSensor("SEN-202", "ECG", 1.05)
    s2.record_new_reading(72.0)
    s2.record_new_reading(75.0)
    s2.record_new_reading(80.0)
    s2.generate_sensor_report()

    s2.apply_calibration_adjustment()
    s2.generate_sensor_report()

    s3 = MedicalSensor.copy_construct(s2)
    s3.generate_sensor_report()
