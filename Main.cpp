#include <iostream>
#include <string>
#include <cstdlib>
#include "ArraySequence.h"
#include "LazySequence.h"
#include "Stream.h"
#include "Statistics.h"

using namespace std;

void RunRandomStream() {
    cout << "Generating 1,000,000 random integers...\n";
    int* raw = new int[1000000];
    for (int i = 0; i < 1000000; ++i) raw[i] = rand() % 1000 + 1;
    
    ArraySequence<int> arr(raw, 1000000);
    delete[] raw;
    
    LazySequence<int> lazy(&arr);
    ReadOnlyStream<int> stream(&lazy);
    
    OnlineStatistics<int> stats;
    stats.ProcessStream(stream);
    
    cout << "\n=== Results ===\n";
    cout << "Count: " << stats.GetCount() << "\n";
    cout << "Mean: " << stats.GetMean() << "\n";
    cout << "Median: " << stats.GetMedian() << "\n";
    cout << "Min: " << stats.GetMin() << " | Max: " << stats.GetMax() << "\n";
}

void RunManualInput() {
    cout << "Enter integers (end with non-number):\n";
    ArraySequence<int> arr;
    int val;
    while (cin >> val) arr.Append(val);
    cin.clear(); cin.ignore(10000, '\n');
    
    LazySequence<int> lazy(&arr);
    ReadOnlyStream<int> stream(&lazy);
    
    OnlineStatistics<int> stats;
    stats.ProcessStream(stream);
    
    cout << "\n=== Results ===\n";
    cout << "Count: " << stats.GetCount() << "\n";
    cout << "Mean: " << stats.GetMean() << "\n";
    cout << "Median: " << stats.GetMedian() << "\n";
}

void ShowMenu() {
    cout << "\n=== Lab 4: Variant 4 (Online Stream Stats) ===\n";
    cout << "1. Random Stream (1M elements)\n";
    cout << "2. Manual Input\n";
    cout << "3. Run Tests\n";
    cout << "0. Exit\n>>> ";
}

extern void RunTests();

int main() {
    int choice;
    do {
        ShowMenu();
        if (!(cin >> choice)) { cin.clear(); cin.ignore(10000, '\n'); continue; }
        switch (choice) {
            case 1: RunRandomStream(); break;
            case 2: RunManualInput(); break;
            case 3: RunTests(); break;
            case 0: cout << "Exit.\n"; break;
            default: cout << "Invalid.\n";
        }
    } while (choice != 0);
    return 0;
}