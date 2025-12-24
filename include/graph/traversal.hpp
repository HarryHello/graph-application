// traversal.hpp

#pragma once

#include <stack>
#include <queue>
#include "my-stack.hpp"

namespace graph
{
    template <typename T>
    using stack = my_stl::Stack<T>;

    template <typename T>
    using queue = std::queue<T>;
} // namespace graph

namespace graph::traversal
{
    template <typename T, typename Container = std::stack<T>>
    class TraversalContainer;
} // namespace graph::traversal

template <typename T, typename Container>
class graph::traversal::TraversalContainer
{
private:
    Container data_;

public:
    TraversalContainer() = default;

    void push(const T &val) { data_.push(val); }

    void push(T &&val) { data_.push(val); }

    T &top() { return data_.top(); }

    T const &top() const { return data_.top(); }

    void pop() { data_.pop(); }

    size_t size() const { return data_.size(); }

    bool empty() const { return data_.empty(); }
};

template <typename T>
class graph::traversal::TraversalContainer<T, std::queue<T>>
{
public:
    using Container = std::queue<T>;

private:
    Container data_;

public:
    TraversalContainer() = default;

    void push(const T &val) { data_.push(val); }

    void push(T &&val) { data_.push(val); }

    T &top() { return data_.front(); }

    T const &top() const { return data_.front(); }

    void pop() { data_.pop(); }

    size_t size() const { return data_.size(); }

    bool empty() const { return data_.empty(); }
};