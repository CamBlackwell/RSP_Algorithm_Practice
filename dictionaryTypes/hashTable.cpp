#include <iostream>
#include <string>

using namespace std;

#define CAPACITY 50000 // Size of hash table

typedef struct HashItem {
  char *key;
  char *value;
} HashItem;

typedef struct HashMap {
  // array of pointers to an item
  HashItem **items;
  int size;
  int count;
} HashMap;

HashMap *create_table(int size) {
  HashMap *table = (HashMap *)malloc(sizeof(HashMap));
  table->size = size;
  table->count = 0;
  table->items = (HashItem **)malloc(sizeof(HashItem) * size);
}

void delete_table(HashMap *table) {
  free(table->items);
  free(table);
}

unsigned long hash_function(string str) {
  unsigned long i = 0;

  for (int j = 0; str[j]; j++) {
    i += str[j];
  }

  return i % CAPACITY;
}

void storeString(string inp) {
  unsigned long addition = hash_function(inp);
  cout << "adding: " << inp << " to hashmap as: " << addition << endl;
}

int main() {
  storeString("cat");
  storeString("Cat");

  return 0;
}
