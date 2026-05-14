#ifndef STATISTICS_H
#define STATISTICS_H

#include "DynamicArray.h"
#include "Stream.h"
#include <limits>
#include <stdexcept>

// Ручная реализация кучи на DynamicArray
template <class T>
class ManualHeap {
private:
    DynamicArray<T>* data;
    bool is_min;
    int size;

    void SiftUp(int i);
    void SiftDown(int i);

public:
    ManualHeap(bool min_heap);
    ~ManualHeap();
    void Push(T val);
    T Pop();
    T Top() const;
    int Size() const;
    bool Empty() const;
};

// Онлайн-статистика (Вариант 4)
template <class T>
class OnlineStatistics {
private:
    ManualHeap<T>* max_heap; // Нижняя половина
    ManualHeap<T>* min_heap; // Верхняя половина
    double sum;
    int count;
    T min_val;
    T max_val;
    bool initialized;

    void Rebalance();

public:
    OnlineStatistics();
    ~OnlineStatistics();
    
    void ProcessStream(ReadOnlyStream<T>& stream);
    void AddElement(T val);
    
    double GetMean() const;
    T GetMedian() const;
    T GetMin() const;
    T GetMax() const;
    int GetCount() const;
};

#include "Statistics.tpp"
#endif