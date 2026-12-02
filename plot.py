'''фулл вайбкод,объяснить не смогу'''
import csv
import matplotlib.pyplot as plt

sizes = []
bubble = []
heap = []
heap_array = []

with open("benchmark.csv", "r", encoding="utf-8") as file:
    reader = csv.DictReader(file)

    for row in reader:
        sizes.append(int(row["Size"]))
        bubble.append(float(row["BubbleSort"]))
        heap.append(float(row["HeapSort"]))
        heap_array.append(float(row["HeapSortArray"]))

plt.figure(figsize=(10, 6))

plt.plot(sizes, bubble, marker="o", label="Bubble Sort (deque)")
plt.plot(sizes, heap, marker="o", label="Heap Sort (deque)")
plt.plot(sizes, heap_array, marker="o", label="Heap Sort (array)")

plt.yscale("log")

plt.xlabel("Number of elements")
plt.ylabel("Sorting time, ms (log scale)")
plt.title("Sorting algorithms performance comparison")

plt.xticks(sizes)
plt.grid(True, which="both", linestyle="--")
plt.legend()
plt.tight_layout()

plt.savefig("sorting_benchmark.png", dpi=300)
plt.show()
