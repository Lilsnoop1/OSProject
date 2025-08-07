import matplotlib.pyplot as plt

# Data
N_values = [10, 50, 100, 200, 300]
times = [0.001110, 0.003289, 0.006508, 0.010305, 0.015828]

# Plotting
plt.plot(N_values, times, marker='o')
plt.title('Execution Time vs Input Size (N)')
plt.xlabel('Input Size (N)')
plt.ylabel('Time (seconds)')
plt.grid(True)
plt.tight_layout()
plt.show()
