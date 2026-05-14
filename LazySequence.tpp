#ifndef LAZY_SEQUENCE_TPP
#define LAZY_SEQUENCE_TPP

#include "LazySequence.h"

// --- Generator Implementation ---
template <class T>
Generator<T>::Generator(std::function<T(int, Sequence<T>*)> r, Sequence<T>* src, bool finite, int len) 
    : rule(r), source(src), source_len(len), is_finite(finite), current_index(0) {
    cache = new ListSequence<T>();
}

template <class T>
Generator<T>::~Generator() {
    delete cache;
}

template <class T>
T Generator<T>::GetNext() {
    if (is_finite && current_index >= source_len) throw std::out_of_range("End of sequence");
    T val = Get(current_index);
    current_index++;
    return val;
}

template <class T>
Optional<T> Generator<T>::TryGetNext() {
    if (is_finite && current_index >= source_len) return Optional<T>();
    try { return Optional<T>(GetNext()); } 
    catch (...) { return Optional<T>(); }
}

template <class T>
T Generator<T>::Get(int index) {
    if (index < 0) throw std::out_of_range("Negative index");
    
    // Материализуем до нужного индекса, если еще не сделано
    while (cache->GetLength() <= index) {
        int idx = cache->GetLength();
        T val = rule(idx, source);
        cache->Append(val);
    }
    return cache->Get(index);
}

template <class T>
int Generator<T>::GetCurrentIndex() const { return current_index; }

// --- LazySequence Implementation ---
template <class T>
LazySequence<T>::LazySequence() 
    : gen(nullptr), source_data(new ArraySequence<T>()), is_finite(true), length(0) {
    rule = [](int, Sequence<T>*) -> T { throw std::runtime_error("Empty"); };
    gen = new Generator<T>(rule, source_data, is_finite, length);
}

template <class T>
LazySequence<T>::LazySequence(Sequence<T>* src) 
    : is_finite(true), length(src->GetLength()) {
    // Копируем входные данные в ArraySequence для хранения
    ArraySequence<T>* arr = new ArraySequence<T>();
    for (int i = 0; i < length; ++i) arr->Append(src->Get(i));
    source_data = arr;
    
    // Правило просто берет элемент из источника по индексу
    rule = [](int idx, Sequence<T>* src) -> T { return src->Get(idx); };
    gen = new Generator<T>(rule, source_data, is_finite, length);
}

template <class T>
LazySequence<T>::LazySequence(std::function<T(int, Sequence<T>*)> r, bool finite, int len) 
    : rule(r), source_data(new ArraySequence<T>()), is_finite(finite), length(len) {
    gen = new Generator<T>(rule, source_data, is_finite, length);
}

template <class T>
LazySequence<T>::~LazySequence() {
    delete gen;
    delete source_data;
}

template <class T>
T LazySequence<T>::GetFirst() const { return Get(0); }

template <class T>
T LazySequence<T>::GetLast() const { 
    if (is_finite) return Get(length - 1); 
    throw std::runtime_error("Infinite sequence has no last element"); 
}

template <class T>
T LazySequence<T>::Get(int index) const { 
    return gen->Get(index); 
}

template <class T>
int LazySequence<T>::GetLength() const { 
    if (!is_finite) throw std::runtime_error("Length of infinite sequence is undefined"); 
    return length; 
}

template <class T>
int LazySequence<T>::GetMaterializedCount() const { return gen->GetCurrentIndex(); }

template <class T> 
Sequence<T>* LazySequence<T>::GetSubsequence(int s, int e) const {
    auto oldRule = rule; auto src = source_data;
    return new LazySequence<T>([oldRule, src](int i, Sequence<T>*) -> T { return oldRule(s + i, src); }, 
                              true, e - s + 1);
}

template <class T> 
IEnumerator<T>* LazySequence<T>::GetEnumerator() const { 
    throw std::runtime_error("GetEnumerator not implemented for LazySequence in this lab"); 
}

template <class T> 
void LazySequence<T>::Append(T item) override { 
    throw std::runtime_error("Immutable concept: use Concat"); 
}

template <class T> 
void LazySequence<T>::Prepend(T item) override { 
    throw std::runtime_error("Immutable concept: use Concat"); 
}

template <class T> 
void LazySequence<T>::InsertAt(T item, int index) override { 
    throw std::runtime_error("Immutable concept"); 
}

template <class T> 
Sequence<T>* LazySequence<T>::Concat(Sequence<T>* list) override {
    auto oldRule = rule; auto src = source_data; int oldLen = length;
    auto newRule = [oldRule, src, list, oldLen](int i, Sequence<T>*) -> T {
        if (i < oldLen) return oldRule(i, src);
        return list->Get(i - oldLen);
    };
    int newLen = is_finite ? oldLen + list->GetLength() : 0;
    return new LazySequence<T>(newRule, is_finite && (list->GetLength() >= 0), newLen);
}

template <class T> 
Generator<T>* LazySequence<T>::CreateGenerator() const {
    return new Generator<T>(rule, source_data, is_finite, length);
}

template <class T> 
Sequence<T>* LazySequence<T>::CreateEmpty() const { 
    return new LazySequence<T>(); 
}

#endif