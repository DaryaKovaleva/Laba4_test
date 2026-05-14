#include <iostream>
#include <cmath>
#include "ArraySequence.h"
#include "LazySequence.h"
#include "Stream.h"
#include "Statistics.h"

using namespace std;

void TestSeq() {
    cout << "Test LazySequence... ";
    int arr[] = {1, 2, 3, 4, 5};
    ArraySequence<int> a(arr, 5);
    LazySequence<int> ls(&a);
    if (ls.Get(2) != 3) throw runtime_error("Fail");
    cout << "OK\n";
}

void TestStream() {
    cout << "Test Stream... ";
    int arr[] = {10, 20, 30};
    ArraySequence<int> a(arr, 3);
    LazySequence<int> ls(&a);
    ReadOnlyStream<int> s(&ls);
    if (s.Read() != 10 || s.Read() != 20 || s.Read() != 30) throw runtime_error("Fail");
    try { s.Read(); throw runtime_error("Should throw"); } catch (...) { /* OK */ }
    cout << "OK\n";
}

void TestStats() {
    cout << "Test Stats Median/Mean... ";
    int arr[] = {1, 5, 3, 2, 4};
    ArraySequence<int> a(arr, 5);
    LazySequence<int> ls(&a);
    ReadOnlyStream<int> s(&ls);
    OnlineStatistics<int> st;
    st.ProcessStream(s);
    if (abs(st.GetMean() - 3.0) > 0.01 || st.GetMedian() != 3) throw runtime_error("Fail");
    cout << "OK\n";
}

void TestLarge() {
    cout << "Test Large (100k)... ";
    ArraySequence<int> a;
    for (int i = 0; i < 100000; ++i) a.Append(i);
    LazySequence<int> ls(&a);
    ReadOnlyStream<int> s(&ls);
    OnlineStatistics<int> st;
    st.ProcessStream(s);
    if (st.GetCount() != 100000 || st.GetMin() != 0 || st.GetMax() != 99999) throw runtime_error("Fail");
    cout << "OK\n";
}

void RunTests() {
    cout << "\n=== Running Tests ===\n";
    try {
        TestSeq(); TestStream(); TestStats(); TestLarge();
        cout << "All Passed!\n";
    } catch (const exception& e) {
        cerr << "FAILED: " << e.what() << "\n";
    }
}