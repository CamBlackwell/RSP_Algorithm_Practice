#include <cstddef>
#include <iostream>
using namespace std;

struct LinkedList {
  int data;
  LinkedList *next;
};

int main() {
  LinkedList *head = new LinkedList{100, nullptr};
  head->next = new LinkedList{20, nullptr};
  head->next->next = new LinkedList{30, nullptr};

  LinkedList *iterator = head;

  while (iterator != nullptr) {
    cout << "Current node data: " << iterator->data << endl;
    iterator = iterator->next;
  }

  return 0;
}
