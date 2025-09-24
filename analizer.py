import csv
import statistics
from collections import defaultdict

def analyze_philosophers_times(filename):
    philosopher_times = defaultdict(list)
    all_times = []

    with open(filename, newline='') as csvfile:
        reader = csv.reader(csvfile)
        for row in reader:
            if len(row) != 2:
                continue
            philosopher_id, time_ns = row
            time_ns = int(time_ns)
            philosopher_times[philosopher_id].append(time_ns)
            all_times.append(time_ns)

    def compute_stats(times):
        return {
            "min": min(times),
            "max": max(times),
            "avg": sum(times) / len(times),
            "median": statistics.median(times),
            "sum": sum(times)
        }

    global_stats = compute_stats(all_times)

    per_philosopher_stats = {
        pid: compute_stats(times) for pid, times in philosopher_times.items()
    }

    return global_stats, per_philosopher_stats

if __name__ == "__main__":
    filename = "data"
    global_stats, per_philosopher_stats = analyze_philosophers_times(filename)

    print("=== Global Stats ===")
    for k, v in global_stats.items():
        print(f"{k}: {v}")

    print("\n=== Per Philosopher Stats ===")
    for pid in sorted(per_philosopher_stats, key=lambda x: int(x)):
        stats = per_philosopher_stats[pid]
        print(f"Philosopher {pid}:")
        for k, v in stats.items():
            print(f"  {k}: {v}")

