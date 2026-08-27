import matplotlib.pyplot as plt

injection_rate = [
    0.15, 0.20, 0.25, 0.30, 0.35,
    0.40, 0.45, 0.50, 0.55, 0.60
]

torus_latency = [
    33.6559, 36.16, 44.1392, 100.883, 137.649,
    141.244, 136.839, 128.164, 129.043, 129.017
]

plt.plot(injection_rate, torus_latency, marker='o')

plt.xlabel("Injection Rate")
plt.ylabel("Network Latency (cycles)")
plt.title("Latency vs Offered Load - 8×8 Torus")
plt.grid(True)

plt.savefig("torus_latency.png", dpi=300, bbox_inches="tight")
plt.show()