
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
using namespace std;

// Max Heap
class MaxHeap {
    vector<int> heap;

public:
    void insert(int value) {
        heap.push_back(value);
        int i = heap.size() - 1;

        while (i > 0 && heap[(i - 1) / 2] < heap[i]) {
            swap(heap[i], heap[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    void display() {
        for (int i = 0; i < heap.size(); i++)
            cout << heap[i] << " ";
        cout << endl;
    }

    void deleteMax() {
        if (heap.empty())
            return;

        heap[0] = heap.back();
        heap.pop_back();

        int i = 0;
        while (2 * i + 1 < heap.size()) {
            int largest = 2 * i + 1;

            if (largest + 1 < heap.size() &&
                heap[largest + 1] > heap[largest])
                largest++;

            if (heap[i] >= heap[largest])
                break;

            swap(heap[i], heap[largest]);
            i = largest;
        }
    }
};

// Heap Sort
void heapSort(vector<int>& a) {
    make_heap(a.begin(), a.end());
    sort_heap(a.begin(), a.end());
}

// Find K largest elements
void findLargest(vector<int> a, int k) {
    priority_queue<int, vector<int>, greater<int> > pq;

    for (int i = 0; i < a.size(); i++) {
        pq.push(a[i]);

        if (pq.size() > k)
            pq.pop();
    }

    cout << "10 largest numbers: ";

    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }
    cout << endl;
}

int main() {
    // Part 1: Max Heap
    cout << "MAX HEAP\n";

    MaxHeap h;
    int values[] = {40, 20, 60, 10, 50, 30};

    for (int i = 0; i < 6; i++)
        h.insert(values[i]);

    cout << "Heap: ";
    h.display();

    h.deleteMax();
    cout << "After deleting maximum: ";
    h.display();

    // Part 2: Heap Sort
    cout << "\nHEAP SORT\n";

    vector<int> numbers;
    int arr[] = {45, 12, 78, 34, 9, 56, 23};

    for (int i = 0; i < 7; i++)
        numbers.push_back(arr[i]);

    heapSort(numbers);

    cout << "Sorted array: ";
    for (int i = 0; i < numbers.size(); i++)
        cout << numbers[i] << " ";

    cout << "\nSorted correctly: "
         << (is_sorted(numbers.begin(), numbers.end()) ? "Yes" : "No")
         << endl;

    // Part 3: Top 10 largest numbers
    cout << "\nTOP 10 LARGEST\n";

    vector<int> data;
    for (int i = 1; i <= 30; i++)
        data.push_back(i * 5);

    findLargest(data, 10);

    // Part 4: Task Scheduling
    cout << "\nTASK SCHEDULING\n";

    priority_queue<int, vector<int>, greater<int> > tasks;

    tasks.push(3);
    tasks.push(1);
    tasks.push(5);
    tasks.push(2);
    tasks.push(4);

    cout << "Task execution order: ";

    while (!tasks.empty()) {
        cout << tasks.top() << " ";
        tasks.pop();
    }

    cout << endl;

    return 0;
}

