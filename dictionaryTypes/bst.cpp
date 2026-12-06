#include <bitset>
#include <cstddef>
#include <iostream>
#include <queue>

using namespace std;

struct Node {
  int data; // Data item
  Node *left;
  Node *right;
  Node *parent;

  // Constructor for root node (parent is a nullptr)
  Node(int val) : data(val), left(nullptr), right(nullptr), parent(nullptr) {}
  // Constructor for the Child nodes``
  Node(int val, Node *p)
      : data(val), left(nullptr), right(nullptr), parent(p) {}
};

// GLOBAL VARIABLES
int DEBUG = 0;
Node *root;

// The * is so that the function returns a pointer, not a new instance

Node *search_tree(Node *node, int value) {
  if (node == NULL) {
    return NULL;
  }
  if (node->data == value) {
    return node;
  }
  if (value < node->data) {
    return (search_tree(node->left, value));
  }
  if (value > node->data) {
    return (search_tree(node->right, value));
  }
  return NULL;
}

Node *find_minimum(Node *node) {
  if (node->left == nullptr) {
    return node;
  }
  return (find_minimum(node->left));
}

Node *find_maximum(Node *node) {
  if (node->right == nullptr) {
    return node;
  }
  return (find_maximum(node->right));
}
//
// Node *traverse_value_order(){}
//
// Node *travers_left_to_right(){}
//
// Node *traverse_right_to_left(){}
//
//

void insert_node(Node *node, int value) {
  if (root == nullptr) {
    root = new Node(value);
    return;
  }
  if (node->data >= value) {
    if (node->left == nullptr) {
      Node *new_node = new Node(value, node);
      node->left = new_node;
    } else {
      insert_node(node->left, value);
    }
  } else {
    if (node->right == nullptr) {
      Node *new_node = new Node(value, node);
      node->right = new_node;
    } else {
      insert_node(node->right, value);
    }
  }
}

void set_parent_to_child(Node *node, Node *destination) {
  if (DEBUG) {
    cout << "connecting" << node->parent->data << "to" << destination->data
         << endl;
  }
  if (node->parent->left == node) {
    node->parent->left = destination;
    return;
  } else {
    node->parent->right = destination;
    return;
  }
}

Node *swap_for_deletion(Node *doomed) {
  Node *replacementValue = find_minimum(doomed->right);
  if (replacementValue == nullptr) {
    replacementValue = find_maximum(doomed->left);
  }
  if (replacementValue == nullptr) {
    return nullptr;
  }
  doomed->data = replacementValue->data;
  return replacementValue;
}

void null_to_parent(Node *doomed) {
  if (doomed->parent->left == doomed) {
    doomed->parent->left = NULL;
  } else {
    doomed->parent->right = NULL;
  }
}

void delete_node(Node *doomed) {
  if (doomed != NULL) {
    if (doomed == root) {
      Node *check = swap_for_deletion(doomed);
      if (check == nullptr) {
        delete root;
        return;
      } else {
        delete_node(check);
        return;
      }
    }
    int leafFlag = 0;
    if (doomed->left != nullptr)
      leafFlag += 2; // [1,0]
    if (doomed->right != nullptr)
      leafFlag += 1; // [x,1]

    switch (leafFlag) {
    case 0: // all empty
      null_to_parent(doomed);
      delete doomed;
      break;
    case 1: // just right
      set_parent_to_child(doomed, doomed->right);
      delete doomed;
      break;
    case 2: // just left
      set_parent_to_child(doomed, doomed->left);
      delete doomed;
      break;
    case 3: // both leaves
      delete_node(swap_for_deletion(doomed));
      break;
    }
  } else {
    cout << "Node does not exist" << endl;
  }
}

void print_tree_default(Node *node) {
  cout << node->data << " - ";
  if (node->left != nullptr) {
    print_tree_default(node->left);
  }
  if (node->right != nullptr) {
    print_tree_default(node->right);
  }
}

void print_via_traversal(Node *node) {
  if (node != NULL) {
    print_via_traversal(node->left);
    if (node == root) {
      cout << " ROOT :";
    }
    cout << " " << node->data << " ";
    print_via_traversal(node->right);
  }
}

void print_tree_by_row() {
  cout << " ROOT :" << endl;
  Node *front;
  std::queue<Node *> oldQueue;
  std::queue<Node *> newQueue;
  oldQueue.push(root);

  while (!oldQueue.empty()) {
    for (; !oldQueue.empty(); oldQueue.pop()) {
      front = oldQueue.front();
      if (front == NULL) {
        cout << " | ";
        cout << " X ";
      } else {
        cout << " | ";
        cout << " " << front->data << " ";
        newQueue.push(front->left);
        newQueue.push(front->right);
      }
    }
    cout << " | ";
    cout << endl;
    swap(oldQueue, newQueue);
  }
}

void show_tree(Node *node) {
  // print_tree_default(node);
  // print_via_traversal(node);
  print_tree_by_row();
}

void delete_tree(Node *node) {
  if (node == nullptr)
    return;
  delete_tree(node->left);
  delete_tree(node->right);
  delete node;
}

int main() {
  insert_node(root, 5);
  insert_node(root, 2);
  insert_node(root, 11);
  insert_node(root, 51);
  insert_node(root, 1);
  insert_node(root, 3);
  insert_node(root, 1);
  insert_node(root, 14);
  Node *sonnyJim = find_minimum(root);
  Node *bigJim = find_maximum(root);
  // cout << "little sonnyJim = " << sonnyJim->data << endl;
  // cout << "bigJim = " << bigJim->data << endl;
  show_tree(root);
  delete_node(search_tree(root, 2));
  show_tree(root);
  delete_node(search_tree(root, 5));
  show_tree(root);

  delete_tree(root);
  return 0;
}
