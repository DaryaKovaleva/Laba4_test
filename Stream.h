#ifndef STREAM_H
#define STREAM_H

#include "LazySequence.h"

template <class T>
class ReadOnlyStream {
private:
    Generator<T>* gen;
    bool is_end;
    int position;

public:
    ReadOnlyStream(LazySequence<T>* seq);
    ~ReadOnlyStream();
    
    bool IsEndOfStream() const;
    T Read();
    int GetPosition() const;
    bool IsCanSeek() const;
    void Seek(int index);
    bool IsCanGoBack() const;
    void GoBack();
    void Open();
    void Close();
};

#include "Stream.tpp"
#endif