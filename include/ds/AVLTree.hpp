#ifndef AVL_TREE_HPP
#define AVL_TREE_HPP

#include <iostream>
#include <algorithm>
#include "Stack.hpp"

template <class T>
struct Less {
    bool operator()(const T& a, const T& b) const {
        return a < b;
    }
};

template <class T>
class AVLNode {
public:
    T m_data;
    AVLNode<T>* m_child[2];
    int height;

    AVLNode(T data) : m_data(data), height(1) {
        m_child[0] = nullptr;
        m_child[1] = nullptr;
    }
};

template <class T, class c = Less<T>>
class AVLTree {
public:
    c m_cmp;
    AVLNode<T>* m_root;
    Stack<AVLNode<T>**> m_route; // Usando nuestra Stack propia

    AVLTree() : m_root(nullptr) {}

    ~AVLTree() {
        clear(m_root);
    }

    void clear(AVLNode<T>* node) {
        if (!node) return;
        clear(node->m_child[0]);
        clear(node->m_child[1]);
        delete node;
    }

    int geth(AVLNode<T>* n) {
        return n ? n->height : 0;
    }

    void update_height(AVLNode<T>* n) {
        if (n) {
            n->height = 1 + std::max(geth(n->m_child[0]), geth(n->m_child[1]));
        }
    }

    int get_balance(AVLNode<T>* n) {
        if (!n) return 0;
        return geth(n->m_child[1]) - geth(n->m_child[0]);
    }

    bool find_internal(T data, AVLNode<T>**& p) {
        while (!m_route.empty()) m_route.pop();
        p = &m_root;
        while (*p && (*p)->m_data != data) {
            m_route.push(p);
            p = &((*p)->m_child[m_cmp((*p)->m_data, data) ? 1 : 0]);
        }
        if (*p) {
            m_route.push(p);
        }
        return *p && !((*p)->m_data < data) && !(data < (*p)->m_data);
    }

    bool find(T data) {
        AVLNode<T>** p;
        return find_internal(data, p);
    }

    // Método para buscar y retornar el dato si existe (por referencia)
    bool search(T data, T& out_data) {
        AVLNode<T>* curr = m_root;
        while (curr) {
            if (!(curr->m_data < data) && !(data < curr->m_data)) {
                out_data = curr->m_data;
                return true;
            }
            if (m_cmp(curr->m_data, data)) {
                curr = curr->m_child[1];
            } else {
                curr = curr->m_child[0];
            }
        }
        return false;
    }

    // Buscar puntero a nodo o dato mutable
    AVLNode<T>* find_node(T data) {
        AVLNode<T>* curr = m_root;
        while (curr) {
            if (!(curr->m_data < data) && !(data < curr->m_data)) {
                return curr;
            }
            if (m_cmp(curr->m_data, data)) {
                curr = curr->m_child[1];
            } else {
                curr = curr->m_child[0];
            }
        }
        return nullptr;
    }

    void RotacionSimple(AVLNode<T>** p, bool dir) {
        int i = dir ? 1 : 0;
        AVLNode<T>* tmp = *p;
        *p = (*p)->m_child[i];
        tmp->m_child[i] = (*p)->m_child[1 - i];
        (*p)->m_child[1 - i] = tmp;
        update_height(tmp);
        update_height(*p);
    }

    void LL(AVLNode<T>** p) { RotacionSimple(p, 0); }
    void RR(AVLNode<T>** p) { RotacionSimple(p, 1); }

    void LR(AVLNode<T>** p) {
        RotacionSimple(&(*p)->m_child[0], 1);
        RotacionSimple(p, 0);
    }

    void RL(AVLNode<T>** p) {
        RotacionSimple(&(*p)->m_child[1], 0);
        RotacionSimple(p, 1);
    }

    void rebalancing() {
        int bal;
        AVLNode<T>** tmp;

        while (!m_route.empty()) {
            tmp = m_route.top();
            m_route.pop();

            if (!*tmp) continue;

            update_height(*tmp);
            bal = get_balance(*tmp);

            if (bal == -2) {
                if (get_balance((*tmp)->m_child[0]) == 1) {
                    LR(tmp);
                } else {
                    LL(tmp);
                }
            }
            else if (bal == 2) {
                if (get_balance((*tmp)->m_child[1]) == -1) {
                    RL(tmp);
                } else {
                    RR(tmp);
                }
            }
        }
    }

    bool insert(T data) {
        AVLNode<T>** p;
        if (find_internal(data, p)) {
            // Si ya existe, podemos actualizar el valor si es un objeto con clave
            (*p)->m_data = data;
            return false;
        }

        *p = new AVLNode<T>(data);
        rebalancing();
        return true;
    }

    bool findSucesor(AVLNode<T>** p, AVLNode<T>**& pred) {
        pred = &((*p)->m_child[0]);
        while (*pred && (*pred)->m_child[1]) {
            m_route.push(pred);
            pred = &((*pred)->m_child[1]);
        }
        if (*pred) m_route.push(pred);
        return *pred != nullptr;
    }

    bool remove(T data) {
        AVLNode<T>** p;
        if (!find_internal(data, p)) return false;

        if (!(*p)->m_child[0] || !(*p)->m_child[1]) {
            AVLNode<T>* temp = *p;
            *p = (*p)->m_child[(*p)->m_child[0] == nullptr ? 1 : 0];
            delete temp;
            if (!m_route.empty()) m_route.pop();
        }
        else {
            AVLNode<T>** pred;
            findSucesor(p, pred);
            (*p)->m_data = (*pred)->m_data;
            AVLNode<T>* temp = *pred;
            *pred = (*pred)->m_child[0];
            delete temp;
            if (!m_route.empty()) m_route.pop();
        }

        rebalancing();
        return true;
    }

    void printInOrder(AVLNode<T>* node) const {
        if (!node) return;
        printInOrder(node->m_child[0]);
        std::cout << node->m_data << " ";
        printInOrder(node->m_child[1]);
    }

    // Método para recolectar todos los elementos en un Vector
    void collect(AVLNode<T>* node, Vector<T>& vec) const {
        if (!node) return;
        collect(node->m_child[0], vec);
        vec.push_back(node->m_data);
        collect(node->m_child[1], vec);
    }

    Vector<T> get_all() const {
        Vector<T> vec;
        collect(m_root, vec);
        return vec;
    }
};

#endif // AVL_TREE_HPP
