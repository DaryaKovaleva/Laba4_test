#ifndef STATISTICS_TPP
#define STATISTICS_TPP

#include "Statistics.h"

// --- ManualHeap Implementation ---
template <class T>
ManualHeap<T>::ManualHeap(bool min_heap) : is_min(min_heap), size(0) {
    data = new DynamicArray<T>(0);
}

template <class T>
ManualHeap<T>::~ManualHeap() { delete data; }

template <class T>
void ManualHeap<T>::SiftUp(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        bool swap = is_min ? (data->Get(i) < data->Get(p)) : (data->Get(i) > data->Get(p));
        if (swap) {
            T tmp = data->Get(i);
            data->Set(i, data->Get(p));
            data->Set(p, tmp);
            i = p;
        } else break;
    }
}

template <class T>
void ManualHeap<T>::SiftDown(int i) {
    int n = size;
    while (true) {
        int l = 2*i + 1, r = 2*i + 2, target = i;
        if (l < n && (is_min ? data->Get(l) < data->Get(target) : data->Get(l) > data->Get(target))) target = l;
        if (r < n && (is_min ? data->Get(r) < data->Get(target) : data->Get(r) > data->Get(target))) target = r;
        if (target != i) {
            T tmp = data->Get(target);
            data->Set(target, data->Get(i));
            data->Set(i, tmp);
            i = target;
        } else break;
    }
}

template <class T>
void ManualHeap<T>::Push(T val) {
    data->Resize(size + 1);
    data->Set(size, val);
    SiftUp(size);
    size++;
}

template <class T>
T ManualHeap<T>::Pop() {
    if (size == 0) throw std::runtime_error("Heap empty");
    T top = data->Get(0);
    size--;
    data->Set(0, data->Get(size));
    if (size > 0) SiftDown(0);
    data->Resize(size);
    return top;
}

template <class T>
T ManualHeap<T>::Top() const { if (size == 0) throw std::runtime_error("Heap empty"); return data->Get(0); }
template <class T>
int ManualHeap<T>::Size() const { return size; }
template <class T>
bool ManualHeap<T>::Empty() const { return size == 0; }

// --- OnlineStatistics Implementation ---
template <class T>
OnlineStatistics<T>::OnlineStatistics() 
    : max_heap(new ManualHeap<T>(false)), min_heap(new ManualHeap<T>(true)), 
      sum(0), count(0), initialized(false) {
    min_val = std::numeric_limits<T>::max();
    max_val = std::numeric_limits<T>::min();
}

template <class T>
OnlineStatistics<T>::~OnlineStatistics() {
    delete max_heap;
    delete min_heap;
}

template <class T>
void OnlineStatistics<T>::Rebalance() {
    if (max_heap->Size() > min_heap->Size() + 1) min_heap->Push(max_heap->Pop());
    else if (min_heap->Size() > max_heap->Size()) max_heap->Push(min_heap->Pop());
}

template <class T>
void OnlineStatistics<T>::AddElement(T val) {
    if (!initialized) { min_val = max_val = val; initialized = true; }
    else {
        if (val < min_val) min_val = val;
        if (val > max_val) max_val = val;
    }
    sum += (double)val;
    count++;

    if (max_heap->Empty() || val <= max_heap->Top()) max_heap->Push(val);
    else min_heap->Push(val);
    Rebalance();
}

template <class T>
void OnlineStatistics<T>::ProcessStream(ReadOnlyStream<T>& stream) {
    while (!stream.IsEndOfStream()) {
        try { AddElement(stream.Read()); } 
        catch (...) { break; }
    }
}

template <class T>
double OnlineStatistics<T>::GetMean() const {
    if (count == 0) throw std::runtime_error("No data");
    return sum / (double)count;
}

template <class T>
T OnlineStatistics<T>::GetMedian() const {
    if (count == 0) throw std::runtime_error("No data");
    if (max_heap->Size() == min_heap->Size()) 
        return (max_heap->Top() + min_heap->Top()) / 2;
    return max_heap->Top();
}

template <class T> T OnlineStatistics<T>::GetMin() const { return initialized ? min_val : throw std::runtime_error("No data"); }
template <class T> T OnlineStatistics<T>::GetMax() const { return initialized ? max_val : throw std::runtime_error("No data"); }
template <class T> int OnlineStatistics<T>::GetCount() const { return count; }

#endif