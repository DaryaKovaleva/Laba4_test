#ifndef GENERATOR_TPP
#define GENERATOR_TPP

#include "generator.h"

template <typename T>
Generator<T>::Generator() 
    : current_index(0)
    , max_generated(0)
    , has_limit(false) {}

template <typename T>
Generator<T>::Generator(std::function<T(size_t)> rule)
    : generation_rule(rule)
    , current_index(0)
    , max_generated(0)
    , has_limit(false) {}

template <typename T>
Generator<T>::Generator(std::function<T(size_t)> rule, size_t max_elements)
    : generation_rule(rule)
    , current_index(0)
    , max_generated(max_elements)
    , has_limit(true) {}

template <typename T>
T Generator<T>::GetNext() {
    if (!HasNext()) {
        throw std::out_of_range("No more elements");
    }
    
    if (current_index < generated_values.size()) {
        return generated_values[current_index++];
    }
    
    T value = generation_rule(current_index);
    generated_values.push_back(value);
    current_index++;
    return value;
}

template <typename T>
bool Generator<T>::HasNext() const {
    if (has_limit) {
        return current_index < max_generated;
    }
    return true;
}

template <typename T>
std::optional<T> Generator<T>::TryGetNext() {
    if (!HasNext()) {
        return std::nullopt;
    }
    return GetNext();
}

template <typename T>
void Generator<T>::Reset() {
    current_index = 0;
}

template <typename T>
size_t Generator<T>::GetGeneratedCount() const {
    return generated_values.size();
}

#endif