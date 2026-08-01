#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <stdexcept>
#include <algorithm>

template <typename T>
class Vector {
private:
    T* data;
    size_t m_size;
    size_t m_capacity;

    void reallocate(size_t new_capacity) {
        if (new_capacity < m_size) new_capacity = m_size;
        if (new_capacity == 0) new_capacity = 1;
        T* new_data = new T[new_capacity];
        for (size_t i = 0; i < m_size; ++i) {
            new_data[i] = data[i];
        }
        delete[] data;
        data = new_data;
        m_capacity = new_capacity;
    }

public:
    Vector() : data(nullptr), m_size(0), m_capacity(0) {
        reallocate(4);
    }

    explicit Vector(size_t initial_capacity) : data(nullptr), m_size(0), m_capacity(0) {
        reallocate(initial_capacity > 0 ? initial_capacity : 4);
    }

    Vector(size_t count, const T& value) : data(nullptr), m_size(0), m_capacity(0) {
        reallocate(count > 0 ? count * 2 : 4);
        for (size_t i = 0; i < count; ++i) {
            data[i] = value;
        }
        m_size = count;
    }

    // Copy constructor
    Vector(const Vector& other) : data(nullptr), m_size(0), m_capacity(0) {
        reallocate(other.m_capacity > 0 ? other.m_capacity : 4);
        for (size_t i = 0; i < other.m_size; ++i) {
            data[i] = other.data[i];
        }
        m_size = other.m_size;
    }

    // Assignment operator
    Vector& operator=(const Vector& other) {
        if (this != &other) {
            delete[] data;
            m_capacity = other.m_capacity;
            m_size = other.m_size;
            data = new T[m_capacity];
            for (size_t i = 0; i < m_size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    // Move constructor
    Vector(Vector&& other) noexcept : data(other.data), m_size(other.m_size), m_capacity(other.m_capacity) {
        other.data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }

    // Move assignment
    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data;
            data = other.data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;
            other.data = nullptr;
            other.m_size = 0;
            other.m_capacity = 0;
        }
        return *this;
    }

    ~Vector() {
        delete[] data;
    }

    void push_back(const T& value) {
        if (m_size >= m_capacity) {
            reallocate(m_capacity * 2);
        }
        data[m_size++] = value;
    }

    void push_back(T&& value) {
        if (m_size >= m_capacity) {
            reallocate(m_capacity * 2);
        }
        data[m_size++] = std::move(value);
    }

    void pop_back() {
        if (m_size > 0) {
            m_size--;
        }
    }

    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }

    T& at(size_t index) {
        if (index >= m_size) {
            throw std::out_of_range("Vector index out of range");
        }
        return data[index];
    }

    const T& at(size_t index) const {
        if (index >= m_size) {
            throw std::out_of_range("Vector index out of range");
        }
        return data[index];
    }

    size_t size() const {
        return m_size;
    }

    size_t capacity() const {
        return m_capacity;
    }

    bool empty() const {
        return m_size == 0;
    }

    void clear() {
        m_size = 0;
    }

    void resize(size_t new_size) {
        if (new_size > m_capacity) {
            reallocate(new_size * 2);
        }
        m_size = new_size;
    }

    void reserve(size_t new_cap) {
        if (new_cap > m_capacity) {
            reallocate(new_cap);
        }
    }

    void erase(size_t index) {
        if (index >= m_size) return;
        for (size_t i = index; i < m_size - 1; ++i) {
            data[i] = data[i + 1];
        }
        m_size--;
    }

    T& back() {
        return data[m_size - 1];
    }

    const T& back() const {
        return data[m_size - 1];
    }

    T* begin() {
        return data;
    }

    const T* begin() const {
        return data;
    }

    T* end() {
        return data + m_size;
    }

    const T* end() const {
        return data + m_size;
    }
};

#endif // VECTOR_HPP
