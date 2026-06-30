class HospitalCircuit:
    def __init__(self, circuit_id="", voltage_rating=0.0):
        self.circuit_id = circuit_id
        self.voltage_rating = voltage_rating
        self.current_load = 0.0
        self.connected_devices = []

    @classmethod
    def copy_construct(cls, other):
        obj = cls(other.circuit_id, other.voltage_rating)
        obj.current_load = other.current_load
        obj.connected_devices = [dict(device) for device in other.connected_devices]
        return obj

    def add_device(self, name, current_draw):
        self.connected_devices.append({"name": name, "current_draw": current_draw})
        self.current_load += current_draw

    def remove_device(self, name):
        for device in self.connected_devices:
            if device["name"] == name:
                self.current_load -= device["current_draw"]
                self.connected_devices.remove(device)
                break

    def calculate_total_power_consumption(self):
        return self.voltage_rating * self.current_load

    def check_overload_conditions(self, max_limit):
        return self.current_load > max_limit

    def display_circuit_info(self):
        print(f"Circuit ID: {self.circuit_id}")
        print(f"Voltage Rating: {self.voltage_rating} V")
        print(f"Current Load: {self.current_load} A")
        print(f"Devices count: {len(self.connected_devices)}")

    def __del__(self):
        print(f"Circuit {self.circuit_id} is taken offline.")

if __name__ == "__main__":
    c1 = HospitalCircuit()
    c1.display_circuit_info()

    c2 = HospitalCircuit("ICU-C1", 220.0)
    c2.add_device("Ventilator", 2.5)
    c2.add_device("Monitor", 1.2)
    c2.display_circuit_info()
    print(f"Power: {c2.calculate_total_power_consumption()} W")
    print(f"Overload (3.0A limit): {'YES' if c2.check_overload_conditions(3.0) else 'NO'}")

    c2.remove_device("Monitor")
    c2.display_circuit_info()

    c3 = HospitalCircuit.copy_construct(c2)
    c3.display_circuit_info()
