#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <iostream>
#include <string>
#include <cmath>
#include "AVLTree.hpp"

// Hash functors
template <class T>
struct DefaultHash {
    unsigned int operator()(const T& key) const {
        return static_cast<unsigned int>(key);
    }
};

// String hash (djb2 or similar)
struct StringHash {
    unsigned int operator()(const std::string& str) const {
        unsigned int hash = 5381;
        for (char c : str) {
            hash = ((hash << 5) + hash) + static_cast<unsigned int>(c);
        }
        return hash;
    }
};

template <class T, class F, unsigned int m>
class HashTable {
private:
    AVLTree<T>* table;
    F hash;

public:
    HashTable() {
        table = new AVLTree<T>[m];
    }

    ~HashTable() {
        delete[] table;
    }

    void insert(const T& _d) {
        int idx = hash(_d.get_key()) % m; // Asumiendo que T tiene get_key() o hash funciona directamente
        table[idx].insert(_d);
    }

    // Sobrecarga para claves primitivas o directas
    template <typename K>
    void insert_with_key(const K& key, const T& _d) {
        int idx = hash(key) % m;
        table[idx].insert(_d);
    }

    void remove(const T& _d) {
        int idx = hash(_d.get_key()) % m;
        table[idx].remove(_d);
    }

    template <typename K>
    void remove_by_key(const K& key, const T& _d) {
        int idx = hash(key) % m;
        table[idx].remove(_d);
    }

    bool find(const T& _d) const {
        int idx = hash(_d.get_key()) % m;
        return table[idx].find(_d);
    }

    template <typename K>
    bool search(const K& key, T& out_val) const {
        int idx = hash(key) % m;
        // Búsqueda en el AVL de la cubeta
        // Creamos un objeto temporal con la clave si es necesario, o recorremos
        // Vamos a usar una función de búsqueda por clave en el AVL si es posible, o iterar
        AVLNode<T>* curr = table[idx].m_root;
        while (curr) {
            if (curr->m_data.get_key() == key) {
                out_val = curr->m_data;
                return true;
            }
            if (curr->m_data.get_key() < key) {
                curr = curr->m_child[1];
            } else {
                curr = curr->m_child[0];
            }
        }
        return false;
    }

    template <typename K>
    bool remove_key(const K& key) {
        int idx = hash(key) % m;
        AVLNode<T>* curr = table[idx].m_root;
        while (curr) {
            if (curr->m_data.get_key() == key) {
                T val = curr->m_data;
                return table[idx].remove(val);
            }
            if (curr->m_data.get_key() < key) {
                curr = curr->m_child[1];
            } else {
                curr = curr->m_child[0];
            }
        }
        return false;
    }

    void printTable() const {
        for (unsigned int i = 0; i < m; ++i) {
            std::cout << "[" << i << "]: ";
            table[i].printInOrder(table[i].m_root);
            std::cout << "\n";
        }
    }

    Vector<T> get_all_elements() const {
        Vector<T> all;
        for (unsigned int i = 0; i < m; ++i) {
            Vector<T> bucket_items = table[i].get_all();
            for (size_t j = 0; j < bucket_items.size(); ++j) {
                all.push_back(bucket_items[j]);
            }
        }
        return all;
    }
};

#endif // HASH_TABLE_HPP
