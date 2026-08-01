#ifndef STACK_HPP
#define STACK_HPP

#include "Vector.hpp"

template <typename T>
class Stack {
private:
    Vector<T> m_vec;

public:
    Stack() = default;

    void push(const T& val) {
        m_vec.push_back(val);
    }

    void push(T&& val) {
        m_vec.push_back(std::move(val));
    }

    void pop() {
        m_vec.pop_back();
    }

    T& top() {
        return m_vec.back();
    }

    const T& top() const {
        return m_vec.back();
    }

    bool empty() const {
        return m_vec.empty();
    }

    size_t size() const {
        return m_vec.size();
    }

    void clear() {
        m_vec.clear();
    }
};

#endif // STACK_HPP
