#ifndef IENUMERATOR_H
#define IENUMERATOR_H

template <class T>
class IEnumerator {
public:
    virtual bool MoveNext() = 0;
    virtual const T& GetCurrent() const = 0;

    virtual ~IEnumerator() {}
};

template <class T>
class IEnumerable {
public:
    virtual IEnumerator<T>* GetEnumerator() const = 0;

    virtual ~IEnumerable() {}
};

#endif