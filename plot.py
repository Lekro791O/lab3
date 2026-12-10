import csv
import matplotlib.pyplot as plt

sizes = []
bubble = []
heap = []
heap_array = []

with open("benchmark.csv", "r", encoding="utf-8") as file:
    for row in csv.DictReader(file):
        sizes.append(int(row["Size"]))
        bubble.append(float(row["BubbleSort"]))
        heap.append(float(row["HeapSort"]))
        heap_array.append(float(row["HeapSortArray"]))

plt.figure(figsize=(10, 6))
plt.plot(sizes, bubble, label="Bubble Sort (deque)")
plt.plot(sizes, heap, label="Heap Sort (deque)")
plt.plot(sizes, heap_array, label="Heap Sort (array)")

plt.yscale("log")
plt.xlabel("Number of elements")
plt.ylabel("Sorting time, ms (log scale)")
plt.title("Sorting algorithms comparison")
plt.grid(axis="y", alpha=0.25)
plt.legend()
plt.tight_layout()

plt.savefig("sorting_benchmark.png", dpi=200)
plt.show()
