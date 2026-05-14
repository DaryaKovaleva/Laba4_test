#ifndef STREAM_TPP
#define STREAM_TPP

#include "Stream.h"

template <class T>
ReadOnlyStream<T>::ReadOnlyStream(LazySequence<T>* seq) 
    : is_end(false), position(0) {
    gen = seq->CreateGenerator();
}

template <class T>
ReadOnlyStream<T>::~ReadOnlyStream() { delete gen; }

template <class T>
bool ReadOnlyStream<T>::IsEndOfStream() const { return is_end; }

template <class T>
T ReadOnlyStream<T>::Read() {
    if (is_end) throw std::runtime_error("EndOfStream");
    try {
        T val = gen->GetNext();
        position++;
        return val;
    } catch (...) {
        is_end = true;
        throw std::runtime_error("EndOfStream");
    }
}

template <class T>
int ReadOnlyStream<T>::GetPosition() const { return position; }
template <class T> bool ReadOnlyStream<T>::IsCanSeek() const { return false; }
template <class T> void ReadOnlyStream<T>::Seek(int) { throw std::runtime_error("Seek not supported for streams"); }
template <class T> bool ReadOnlyStream<T>::IsCanGoBack() const { return false; }
template <class T> void ReadOnlyStream<T>::GoBack() { throw std::runtime_error("GoBack not supported"); }
template <class T> void ReadOnlyStream<T>::Open() {}
template <class T> void ReadOnlyStream<T>::Close() {}

#endif