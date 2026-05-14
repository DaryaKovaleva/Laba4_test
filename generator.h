#ifndef GENERATOR_H
#define GENERATOR_H

#include <functional>
#include <optional>
#include <stdexcept>
#include <vector>

template <typename T>
class LazySequence;

template <typename T>
class Generator {
private:
    std::function<T(size_t)> generation_rule;
    std::vector<T> generated_values;
    size_t current_index;
    size_t max_generated;
    bool has_limit;
    
public:
    Generator();
    Generator(std::function<T(size_t)> rule);
    Generator(std::function<T(size_t)> rule, size_t max_elements);
    
    T GetNext();
    bool HasNext() const;
    std::optional<T> TryGetNext();
    void Reset();
    size_t GetGeneratedCount() const;
};

#include "generator.tpp"

#endif