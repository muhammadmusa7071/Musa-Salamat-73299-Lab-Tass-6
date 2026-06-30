import sys

class BatteryBackup:
    def __init__(self, battery_id="", capacity=0.0, voltage=0.0):
        self.battery_id = battery_id
        self.capacity = capacity
        self.voltage = voltage
        self.current_charge = capacity

    @classmethod
    def copy_construct(cls, other):
        obj = cls(other.battery_id, other.capacity, other.voltage)
        obj.current_charge = other.current_charge
        return obj

    def charge(self, amount):
        if amount > 0:
            self.current_charge = min(self.capacity, self.current_charge + amount)

    def discharge(self, amount):
        if amount > 0 and amount <= self.current_charge:
            self.current_charge -= amount
            return True
        return False

    def calculate_remaining_backup_time(self, load_current):
        if load_current <= 0:
            return 0.0
        return self.current_charge / load_current

    def display_status(self):
        print(f"ID: {self.battery_id}, Capacity: {self.capacity} Ah, Charge: {self.current_charge} Ah, Voltage: {self.voltage} V")

    def __del__(self):
        print(f"Shutdown: Battery {self.battery_id} is offline.")

if __name__ == "__main__":
    b1 = BatteryBackup()
    b1.display_status()

    b2 = BatteryBackup("BAT-101", 150.0, 12.0)
    b2.display_status()

    b2.discharge(50.0)
    b2.display_status()
    print(f"Remaining time (10A load): {b2.calculate_remaining_backup_time(10.0)} hours")

    b3 = BatteryBackup.copy_construct(b2)
    b3.display_status()

    b3.charge(20.0)
    b3.display_status()
