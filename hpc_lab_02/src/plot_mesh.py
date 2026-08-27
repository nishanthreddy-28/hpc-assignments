import matplotlib.pyplot as plt

injection_rate = [
    0.005, 0.010, 0.015, 0.020, 0.025,
    0.030, 0.035, 0.040, 0.045, 0.050
]

mesh_latency = [
    61.2175, 144.342, 179.012, 196.014, 188.281,
    187.077, 150.379, 145.327, 139.138, 138.905
]

plt.plot(injection_rate, mesh_latency, marker='o')

plt.xlabel(" Injection Rate")
plt.ylabel("Network Latency (cycles)")
plt.title("Latency vs Offered Load - 8×8 Mesh")
plt.grid(True)

plt.savefig("mesh_latency.png", dpi=300, bbox_inches="tight")
plt.show()