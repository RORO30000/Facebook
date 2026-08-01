#include <iostream>

#include <stack>

#include <algorithm>



template <class T>

struct Less {

bool operator()(const T& a, const T& b) const {

return a < b;

}

};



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

std::stack<Node<T>**> m_route; // Pila para guardar el camino de búsqueda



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



// Tu find guardando cada nivel en m_route

bool find(T data, Node<T>**& p) {

while (!m_route.empty()) m_route.pop(); // Limpiar la pila previa

p = &m_root;


while (*p && (*p)->m_data != data) {

m_route.push(p); // Apilamos la dirección del puntero doble

p = &((*p)->m_child[m_cmp((*p)->m_data, data)]);

}


if (*p) {

m_route.push(p);

}

return *p && (*p)->m_data == data;

}



// Rotación Simple parametrizada (0: Izquierda / LL, 1: Derecha / RR)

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



// Rebalanceo iterativo subiendo por m_route exactamente con la lógica solicitada

void rebalancing() {

int bal;

Node<T>** tmp;



while (!m_route.empty()) {

tmp = m_route.top();

m_route.pop();



if (!*tmp) continue;



update_height(*tmp);r

bal = get_balance(*tmp);



// Desbalanceo por la Izquierda (-2)

if (bal == -2) {

if (get_balance((*tmp)->m_child[0]) == 1) {

LR(tmp); // Desbalanceo con signo opuesto -> Doble LR

} else {

LL(tmp); // Mismo signo o cero -> Simple LL

}

}

// Desbalanceo por la Derecha (+2)

else if (bal == 2) {

if (get_balance((*tmp)->m_child[1]) == -1) {

RL(tmp); // Desbalanceo con signo opuesto -> Doble RL

} else {

RR(tmp); // Mismo signo o cero -> Simple RR

}

}

}

}



bool insert(T data) {

Node<T>** p;

if (find(data, p)) return false; // Ya existe en el árbol



*p = new Node<T>(data);

rebalancing(); // Sube por la pila reconstruyendo la altura y balanceando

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

if (!find(data, p)) return false; // No se encuentra



// Caso 1 o 2: 0 o 1 hijo

if (!(*p)->m_child[0] || !(*p)->m_child[1]) {

Node<T>* temp = *p;

*p = (*p)->m_child[(*p)->m_child[0] == nullptr ? 1 : 0];

delete temp;

if (!m_route.empty()) m_route.pop(); // Quitar el puntero recién eliminado

}

// Caso 3: 2 hijos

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



void printInOrder(Node<T>* node) {

if (!node) return;

printInOrder(node->m_child[0]);

std::cout << node->m_data << " (h:" << node->height << ") ";

printInOrder(node->m_child[1]);

}

};



int main() {

AVLTree<int> tree;



tree.insert(10);

tree.insert(20);

tree.insert(30);

tree.insert(40);

tree.insert(50);

tree.insert(25);



std::cout << "In-Order tras inserciones:\n";

tree.printInOrder(tree.m_root);

std::cout << "\n\n";



tree.remove(30);

std::cout << "In-Order tras eliminar 30:\n";

tree.printInOrder(tree.m_root);

std::cout << "\n";



return 0;

}
