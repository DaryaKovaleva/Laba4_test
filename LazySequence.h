#ifndef LAZY_SEQUENCE_H
#define LAZY_SEQUENCE_H

#include "Sequence.h"
#include "ArraySequence.h"
#include "ListSequence.h"
#include <functional>
#include <stdexcept>

// Ручная реализация Optional (так как std::optional запрещен)
template <class T>
struct Optional {
    bool has_value;
    T value;
    Optional() : has_value(false) {}
    Optional(T val) : has_value(true), value(val) {}
};

// Единый класс Generator
template <class T>
class Generator {
private:
    std::function<T(int, Sequence<T>*)> rule;
    ListSequence<T>* cache;       // Кэш материализации (храним в ListSequence по ТЗ)
    Sequence<T>* source;          // Исходные данные (ArraySequence)
    int current_index;
    int source_len;
    bool is_finite;

public:
    Generator(std::function<T(int, Sequence<T>*)> r, Sequence<T>* src, bool finite, int len);
    ~Generator();
    
    T GetNext();
    Optional<T> TryGetNext();
    T Get(int index);
    int GetCurrentIndex() const;
};

// Ленивая последовательность
template <class T>
class LazySequence : public Sequence<T> {
private:
    Generator<T>* gen;
    std::function<T(int, Sequence<T>*)> rule;
    Sequence<T>* source_data;     // Хранится в ArraySequence
    bool is_finite;
    int length;

public:
    LazySequence();
    LazySequence(Sequence<T>* src);
    LazySequence(std::function<T(int, Sequence<T>*)> r, bool finite, int len);
    ~LazySequence();

    T GetFirst() const override;
    T GetLast() const override;
    T Get(int index) const override;
    Sequence<T>* GetSubsequence(int startIndex, int endIndex) const override;
    int GetLength() const override;
    IEnumerator<T>* GetEnumerator() const override;
    
    void Append(T item) override;
    void Prepend(T item) override;
    void InsertAt(T item, int index) override;
    Sequence<T>* Concat(Sequence<T>* list) override;

    int GetMaterializedCount() const;
    Generator<T>* CreateGenerator() const;

protected:
    Sequence<T>* CreateEmpty() const override;
};

#include "LazySequence.tpp"
#endif