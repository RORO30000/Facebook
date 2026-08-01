#include <iostream>
#include <stack>
#include <algorithm>
#include <cmath>

// ==========================================
// 1. FUNCTORES Y COMPARADORES (TAL CUAL TU PROFE)
// ==========================================
template <class T>
struct Less {
    bool operator()(const T& a, const T& b) const {
        return a < b;
    }
};

template <class T>
struct Power {
    inline int operator()(T _d) {
        return _d * _d;
    }
};

template <class T>
struct Knuth {
    inline int operator()(T _d) {
        double A = (std::sqrt(5.0) - 1.0) / 2.0;
        double val = _d * A;
        double fractional = val - static_cast<long long>(val);
        return static_cast<int>(fractional * 1000000);
    }
};

// ==========================================
// 2. NODO Y ÁRBOL AVL (TU IMPLEMENTACIÓN INTEGRADA)
// ==========================================
template <class T>
class Node {
public:
    T m_data;
    Node<T>* m_child[2];
    int height;

    Node(T data) : m_data(data), height(1) {
        m_child[0] = nullptr;
        m_child[1] = nullptr;
    }
};

template <class T, class c = Less<T>>
class AVLTree {
public:
    c m_cmp;
    Node<T>* m_root;
    std::stack<Node<T>**> m_route;

    AVLTree() : m_root(nullptr) {}

    int geth(Node<T>* n) {
        return n ? n->height : 0;
    }

    void update_height(Node<T>* n) {
        if (n) {
            n->height = 1 + std::max(geth(n->m_child[0]), geth(n->m_child[1]));
        }
    }

    int get_balance(Node<T>* n) {
        if (!n) return 0;
        return geth(n->m_child[1]) - geth(n->m_child[0]);
    }

    // Método de búsqueda interno para manejar la pila y el puntero doble
    bool find_internal(T data, Node<T>**& p) {
        while (!m_route.empty()) m_route.pop();
        p = &m_root;
        while (*p && (*p)->m_data != data) {
            m_route.push(p);
            p = &((*p)->m_child[m_cmp((*p)->m_data, data)]);
        }
        if (*p) {
            m_route.push(p);
        }
        return *p && (*p)->m_data == data;
    }

    // --- INTERFAZ PÚBLICA QUE USA EL HASHTABLE ---
    bool find(T data) {
        Node<T>** p;
        return find_internal(data, p);
    }

    void RotacionSimple(Node<T>** p, bool dir) {
        int i = dir ? 1 : 0;
        Node<T>* tmp = *p;
        *p = (*p)->m_child[i];
        tmp->m_child[i] = (*p)->m_child[1 - i];
        (*p)->m_child[1 - i] = tmp;
        update_height(tmp);
        update_height(*p);
    }
    void LL(Node<T>** p) { RotacionSimple(p, 0); }
    void RR(Node<T>** p) { RotacionSimple(p, 1); }
    void LR(Node<T>** p) {
        RotacionSimple(&(*p)->m_child[0], 1);
        RotacionSimple(p, 0);
    }
    void RL(Node<T>** p) {
        RotacionSimple(&(*p)->m_child[1], 0);
        RotacionSimple(p, 1);
    }

    void rebalancing() {
        int bal;
        Node<T>** tmp;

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
        Node<T>** p;
        if (find_internal(data, p)) return false;

        *p = new Node<T>(data);
        rebalancing();
        return true;
    }

    bool findSucesor(Node<T>** p, Node<T>**& pred) {
        pred = &((*p)->m_child[0]);
        while (*pred && (*pred)->m_child[1]) {
            m_route.push(pred);
            pred = &((*pred)->m_child[1]);
        }
        if (*pred) m_route.push(pred);
        return *pred != nullptr;
    }

    bool remove(T data) {
        Node<T>** p;
        if (!find_internal(data, p)) return false;

        if (!(*p)->m_child[0] || !(*p)->m_child[1]) {
            Node<T>* temp = *p;
            *p = (*p)->m_child[(*p)->m_child[0] == nullptr ? 1 : 0];
            delete temp;
            if (!m_route.empty()) m_route.pop();
        }
        else {
            Node<T>** pred;
            findSucesor(p, pred);
            (*p)->m_data = (*pred)->m_data;
            Node<T>* temp = *pred;
            *pred = (*pred)->m_child[0];
            delete temp;
            if (!m_route.empty()) m_route.pop();
        }

        rebalancing();
        return true;
    }

    void printInOrder(Node<T>* node) const {
        if (!node) return;
        printInOrder(node->m_child[0]);
        std::cout << node->m_data << " ";
        printInOrder(node->m_child[1]);
    }
};

// ==========================================
// 3. TABLA HASH GENÉRICA (TAL CUAL TU PROFE)
// ==========================================
template <class T, class F, class S, unsigned int m>
class HashTable {
private:
    S* table;
    F hash;

public:
    HashTable() {
        table = new S[m];
    }

    ~HashTable() {
        delete[] table;
    }

    void insert(T _d) {
        int idx = hash(_d) % m;
        table[idx].insert(_d); // Ejecuta el insert() del AVLTree
    }

    void remove(T _d) {
        int idx = hash(_d) % m;
        table[idx].remove(_d); // Ejecuta el remove() del AVLTree
    }

    bool find(T _d) {
        int idx = hash(_d) % m;
        return table[idx].find(_d); // Ejecuta el find(T data) del AVLTree
    }

    void printTable() const {
        for (unsigned int i = 0; i < m; ++i) {
            std::cout << "[" << i << "]: ";
            table[i].printInOrder(table[i].m_root);
            std::cout << "\n";
        }
    }
};

// ==========================================
// 4. TYPEDEFS DEL PROFESOR
// ==========================================
typedef HashTable<int, Power<int>, AVLTree<int, Less<int>>, 11> HashT;

int main() {
    HashT* ht = new HashT();

    // 1. Inserciones (calcula hash(x) % 11 e inserta en el AVL de esa posición)
    ht->insert(5);  // Power(5) = 25  -> 25 % 11 = 3  (Va al AVL de table[3])
    ht->insert(16); // Power(16) = 256 -> 256 % 11 = 3 (Colisiona e inserta en el AVL de table[3])
    ht->insert(7);  // Power(7) = 49  -> 49 % 11 = 5  (Va al AVL de table[5])

    std::cout << "--- ESTADO DE LA TABLA HASH ---\n";
    ht->printTable();

    // 2. Búsqueda (pasa por HashTable -> calcula índice -> llama al find del AVL)
    std::cout << "\n¿Existe el 16?: " << (ht->find(16) ? "Sí" : "No") << "\n";
    std::cout << "¿Existe el 99?: " << (ht->find(99) ? "Sí" : "No") << "\n";

    // 3. Eliminación (pasa por HashTable -> calcula índice -> llama al remove del AVL)
    ht->remove(16);
    std::cout << "\n--- DESPUÉS DE ELIMINAR EL 16 ---\n";
    ht->printTable();

    delete ht;
    return 0;
}