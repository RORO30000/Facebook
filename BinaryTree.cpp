#include <iostream>
using std::cout;

template <typename T>
struct Node {
  T data;
  Node* left;
  Node* right;
  Node(const T& val) : data(val), left(0), right(0) {}
};

template <typename T>
class BinaryTree {
public:
  BinaryTree() : root_(0) {}
  ~BinaryTree() { clear(root_); }

  void insert(const T& val){ root_ = insertBST(root_, val); }
  void inorder()const { inorder(root_);   cout << '\n'; }
  void preorder()const { preorder(root_);  cout << '\n'; }
  void postorder()const { postorder(root_); cout << '\n'; }

  bool search(const T& val) const {
    Node<T>* cur = root_;
    while (cur) {
      if(val == cur->data) return true;
      else if(val <  cur->data) cur = cur->left;
      else cur = cur->right;
    }
    return false;
  }

  void makeDegenerate() {
      Node<T>* tail = 0;
      flattenInorder(root_, root_, tail);
  }

  void display() const {
    if(!root_) { 
      cout << "(vacio)\n"; 
      return; 
    }
    int h = height(root_);
    for(int lvl = 0; lvl <= h; lvl++) {
      printLevel(root_, lvl, h, 0);
      cout << '\n';
    }
  }

  void displayDegenerate() const {
    if (!root_){ 
      cout << "(vacio)\n"; 
      return;
    }
    displayLinear(root_, 0);
  }

private:
  Node<T>* root_;

  // inorder y va encadenando nodos por ->right en el momento
  void flattenInorder(Node<T>* n, Node<T>*& newRoot, Node<T>*& tail) {
    if (!n) return;
    Node<T>* leftChild = n->left;
    Node<T>* rightChild = n->right;

    flattenInorder(leftChild, newRoot, tail);

    n->left = 0;
    if (!tail) 
      newRoot = n;   // primer nodo visitado = nueva raíz
    else 
      tail->right = n;
    tail = n;

    flattenInorder(rightChild, newRoot, tail);
  }

  Node<T>* insertBST(Node<T>* node, const T& val) {
    if(!node)             
      return new Node<T>(val);
    if(val < node->data)  
      node->left  = insertBST(node->left,  val);
    else if(val > node->data) 
      node->right = insertBST(node->right, val);
    return node;
}

  void inorder(Node<T>* n) const {
    if(!n) return;
    inorder(n->left); 
    cout << n->data << ' '; 
    inorder(n->right);
  }
  void preorder(Node<T>* n) const {
    if(!n) return;
    cout << n->data << ' '; 
    preorder(n->left); 
    preorder(n->right);
  }
  void postorder(Node<T>* n) const {
    if (!n) return;
    postorder(n->left); 
    postorder(n->right); 
    cout << n->data << ' ';
  }

  
  int height(Node<T>* n) const {
    if(!n) return -1;
    int l = height(n->left);
    int r = height(n->right);
    return 1 + (l > r ? l : r);
  }

  void printLevel(Node<T>* n, int target, int h, int depth) const {
    if(!n) return;
    if(depth == target) {
      int spaces = (1 << (h - depth)) - 1;
      for(int i = 0; i < spaces; i++) 
        cout << "  ";
      cout << n->data;
      for(int i = 0; i < spaces; i++) 
        cout << "  ";
      return;
    }
    printLevel(n->left,  target, h, depth + 1);
    printLevel(n->right, target, h, depth + 1);
  }
  


  void displayLinear(Node<T>* n, int depth) const {
    if(!n) return;
    for(int i = 0; i < depth; i++) 
      cout << "   ";
    if(depth > 0) 
      cout << ' ';
    cout << n->data << '\n';
    displayLinear(n->right, depth + 1);
  }

  void clear(Node<T>* n) {
    if (!n) return;
    clear(n->left); 
    clear(n->right); 
    delete n;
  }
};

int main() {
  BinaryTree<int> tree;
  int vals[] = {50, 30, 70, 20, 40, 60, 80};
  int n = sizeof(vals) / sizeof(vals[0]);
  for (int i = 0; i < n; i++) tree.insert(vals[i]);

  cout << "BST\n";
  cout << "Inorder: "; 
  tree.inorder();
  
  cout << "Preorder: "; 
  tree.preorder();
  
  cout << "Postorder: "; 
  tree.postorder();
  
  tree.display();
  
  cout << "\nBuscar 40 -> " << (tree.search(40) ? "encontrado" : "no encontrado") << '\n';
  cout << "Buscar 99 -> " << (tree.search(99) ? "encontrado" : "no encontrado") << '\n';

  cout << "\nDegenerate\n";
  tree.makeDegenerate();
  
  cout << "Inorder   : "; 
  tree.inorder();
  
  cout << "Preorder  : "; 
  tree.preorder();
  
  cout << "Postorder : "; 
  tree.postorder();

  tree.displayDegenerate();
}
