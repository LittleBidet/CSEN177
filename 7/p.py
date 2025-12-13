import matplotlib.pyplot as plt

# Data from your test.sh output
cache_sizes = [10, 50, 100, 250, 500]
requests = 10000

# Fault counts
fifo_faults = [9916, 9515, 9018, 7534, 5130]
lru_faults = [9915, 9510, 9029, 7532, 5206]
sc_faults = [9915, 9510, 9022, 7526, 5178]

# Calculate Hit Rates = (Total Requests - Faults) / Total Requests
fifo_hits = [(requests - f) / requests for f in fifo_faults]
lru_hits = [(requests - f) / requests for f in lru_faults]
sc_hits = [(requests - f) / requests for f in sc_faults]

# Plotting
plt.figure(figsize=(10, 6))

plt.plot(cache_sizes, fifo_hits, marker='o', label='FIFO', linestyle='-', color='blue')
plt.plot(cache_sizes, lru_hits, marker='s', label='LRU', linestyle='--', color='red')
plt.plot(cache_sizes, sc_hits, marker='^', label='Second Chance', linestyle=':', color='green')

plt.title('Hit Rate vs. Cache Size (10k Requests)')
plt.xlabel('Cache Size (Number of Frames)')
plt.ylabel('Hit Rate (0.0 - 1.0)')
plt.grid(True)
plt.legend()
plt.xticks(cache_sizes)

# Save the plot
plt.savefig('hit_rate_graph.png')
plt.show()