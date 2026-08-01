#ifndef MAX_HEAP_HPP
#define MAX_HEAP_HPP

#include <stdexcept>
#include "Vector.hpp"

template <typename T>
class MaxHeap {
private:
    Vector<T> m_data;

    int left(int index) const {
        return 2 * index + 1;
    }

    int right(int index) const {
        return 2 * index + 2;
    }

    int parent(int index) const {
        return (index - 1) / 2;
    }

    void heapify_up(int index) {
        T tmp = m_data[index];
        while (index > 0 && tmp > m_data[parent(index)]) {
            m_data[index] = m_data[parent(index)];
            index = parent(index);
        }
        m_data[index] = tmp;
    }

    void heapify_down(int index) {
        int n = static_cast<int>(m_data.size());
        T tmp = m_data[index];

        while (left(index) < n) {
            int largest = left(index);

            if (right(index) < n && m_data[right(index)] > m_data[largest]) {
                largest = right(index);
            }

            if (tmp >= m_data[largest]) {
                break;
            }

            m_data[index] = m_data[largest];
            index = largest;
        }
        m_data[index] = tmp;
    }

public:
    MaxHeap() = default;

    void insert(const T& v) {
        m_data.push_back(v);
        heapify_up(static_cast<int>(m_data.size()) - 1);
    }

    T extract_max() {
        if (m_data.empty()) {
            throw std::out_of_range("Heap is empty.");
        }

        T tmp = m_data[0];
        m_data[0] = m_data.back();
        m_data.pop_back();

        if (!m_data.empty()) {
            heapify_down(0);
        }

        return tmp;
    }

    const T& peek() const {
        if (m_data.empty()) {
            throw std::out_of_range("Heap is empty.");
        }
        return m_data[0];
    }

    bool empty() const {
        return m_data.empty();
    }

    size_t size() const {
        return m_data.size();
    }

    void clear() {
        m_data.clear();
    }

    void print() const {
        for (size_t i = 0; i < m_data.size(); ++i) {
            std::cout << m_data[i] << " ";
        }
        std::cout << "\n";
    }

    Vector<T> get_elements() const {
        return m_data;
    }
};

#endif // MAX_HEAP_HPP
