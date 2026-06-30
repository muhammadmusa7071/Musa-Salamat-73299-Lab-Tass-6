class DefibrillatorModule:
    def __init__(self, serial_number="", battery_charge=0.0, last_maintenance_date=""):
        self.serial_number = serial_number
        self.battery_charge = battery_charge
        self.last_maintenance_date = last_maintenance_date
        self.energy_setting = 200.0

    @classmethod
    def copy_construct(cls, other):
        obj = cls(other.serial_number, other.battery_charge, other.last_maintenance_date)
        obj.energy_setting = other.energy_setting
        return obj

    def update_battery_charge(self, charge_percentage):
        if 0.0 <= charge_percentage <= 100.0:
            self.battery_charge = charge_percentage

    def set_energy_level(self, energy_level):
        if energy_level >= 0.0:
            self.energy_setting = energy_level

    def perform_self_test(self):
        if self.battery_charge > 15.0 and self.energy_setting > 0.0:
            print(f"Self-test PASSED for device {self.serial_number}")
            return True
        print(f"Self-test FAILED for device {self.serial_number}")
        return False

    def calculate_estimated_remaining_uses(self):
        if self.energy_setting <= 0.0:
            return 0
        percent_per_shock = self.energy_setting * 0.05
        if percent_per_shock <= 0.0:
            return 0
        return int(self.battery_charge / percent_per_shock)

    def __del__(self):
        print(f"Defibrillator {self.serial_number} deactivated.")

if __name__ == "__main__":
    d1 = DefibrillatorModule()
    d1.perform_self_test()

    d2 = DefibrillatorModule("DF-998", 90.0, "2026-05-15")
    d2.set_energy_level(200.0)
    d2.perform_self_test()
    print(f"Remaining uses: {d2.calculate_estimated_remaining_uses()}")

    d3 = DefibrillatorModule.copy_construct(d2)
    d3.update_battery_charge(45.0)
    print(f"Remaining uses: {d3.calculate_estimated_remaining_uses()}")
