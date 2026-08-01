#include <iostream>
#include <vector>
#include <stdexcept>

template <typename T>
class HeapTree {
private:
    std::vector<T> m_data;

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
        int n = m_data.size();
        T tmp = m_data[index];

        while (left(index) < n) {
            int largest = left(index);

            // Comparar con el hijo derecho para encontrar cuál de los dos es el mayor
            if (right(index) < n && m_data[right(index)] > m_data[largest]) {
                largest = right(index);
            }

            // Si el elemento temporal ya es mayor o igual que el mayor de los hijos, termina
            if (tmp >= m_data[largest]) {
                break;
            }

            m_data[index] = m_data[largest];
            index = largest;
        }
        m_data[index] = tmp;
    }

public:
    HeapTree() = default;

    void insert(T v) {
        m_data.push_back(v);
        heapify_up(m_data.size() - 1);
    }

    T extract_max() {
        if (m_data.empty()) {
            throw std::out_of_range("El heap está vacío.");
        }

        T tmp = m_data[0];
        m_data[0] = m_data.back();
        m_data.pop_back();

        if (!m_data.empty()) {
            heapify_down(0);
        }

        return tmp;
    }

    bool empty() const {
        return m_data.empty();
    }

    void print() const {
        for (const auto& val : m_data) {
            std::cout << val << " ";
        }
        std::cout << "\n";
    }
};